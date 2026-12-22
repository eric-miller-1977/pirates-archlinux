// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not
// be copied or disclosed except in accordance with the terms of that
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

// Precompiled Headers
#include "MayaPluginPCH.h"



#define NI_BONES_PER_PARTITION_KEY "NiBonesPerPartition"

//---------------------------------------------------------------------------
MyiMaterial::MyiMaterial( int iMaterialID)
{
    m_iMaterialID = iMaterialID;

    // Grab Associated TextureID
    int iTextureID;
    DtTextureGetID( iMaterialID, &iTextureID );

    // Allocate a Ni Material Property
    m_spMaterial = new NiMaterialProperty;
    if (m_spMaterial == NULL)
        return;

    float fColor[3];
    NiColor color;

    char* pszMaterialName;
    DtMtlGetNameByID( iMaterialID, &pszMaterialName );

    m_spMaterial->SetName(pszMaterialName);

    DtMtlGetEmissiveClr( pszMaterialName, NULL, &fColor[0], &fColor[1], &fColor[2] );
    m_spMaterial->SetEmittance(NiColor(fColor[0], fColor[1], fColor[2]));


    // Get the shader node so we can get the shader type
    MObject kShader;
    DtExt_MtlGetShader(iMaterialID, kShader);

    MStatus kStatus;
    MFnDependencyNode kDNode(kShader, &kStatus);
    assert(kStatus == MS::kSuccess);

    // If there is a texture Set the Diffus Color component to be the intinsity
    // of the Diffuse Coefficient. This way with a texture you can keep the diffuse
    // values for the material and the texture will not appear black. With the 
    // the NiMultiShader we can still read the material color because is seperate
    // from the "color"
    if ((iTextureID != -1) && (MString("NiMultiShader") != kDNode.typeName()))
    {
        // SET THE MATERIAL DIFFUSE COLOR TO BE THE DIFFUSE COEFFICIENT
        DtMtlGetDiffuseCoeff( pszMaterialName, NULL, &fColor[0] );
        fColor[2] = fColor[1] = fColor[0];
    }
    else
        DtMtlGetDiffuseClr( pszMaterialName, NULL, &fColor[0], &fColor[1], &fColor[2] );
    m_spMaterial->SetDiffuseColor(NiColor(fColor[0], fColor[1], fColor[2]));

    DtMtlGetAmbientClr( pszMaterialName, NULL, &fColor[0], &fColor[1], &fColor[2] );

        // CHECK FOR AMBIENT TEXTURE OPTION
    if( gExport.m_bDefaultAmbientInTextureMaterial &&
        (iTextureID != -1) &&
        (fColor[0] == 0.0f) &&
        (fColor[1] == 0.0f) &&
        (fColor[2] == 0.0f) )
    {
        // SET THE MATERIAL AMBIENT COLOR TO BE THE DIFFUSE COEFFICIENT
        DtMtlGetDiffuseCoeff( pszMaterialName, NULL, &fColor[0] );
        fColor[2] = fColor[1] = fColor[0];
    }


    m_spMaterial->SetAmbientColor(NiColor(fColor[0], fColor[1], fColor[2]));

    DtMtlGetSpecularClr( pszMaterialName, NULL, &fColor[0], &fColor[1], &fColor[2]);
    m_spMaterial->SetSpecularColor(NiColor(fColor[0], fColor[1], fColor[2]));
            
    float fShininess;
    DtMtlGetShininess( pszMaterialName, NULL, &fShininess );
    m_spMaterial->SetShineness (fShininess);

    float fTransparency;
    DtMtlGetTransparency( pszMaterialName, NULL, &fTransparency);
    m_spMaterial->SetAlpha(1.0f - fTransparency);
           
    pszMaterialName = NULL;

    // Create any animated material colors
    CreateAnimatedMaterialColors();

    m_bFail = false;
}
//---------------------------------------------------------------------------
void MyiMaterial::CreateAnimatedMaterialColors()
{
    CreateAnimatedDiffuseColor();
    CreateAnimatedSpecularColor();
    CreateAnimatedAmbientColor();
    CreateAnimatedEmittanceColor();
    CreateAnimatedAlpha();
}
//---------------------------------------------------------------------------
void MyiMaterial::CreateAnimatedDiffuseColor()
{
    // Get the shader node so we can get the shader type
    MObject kShader;
    DtExt_MtlGetShader(m_iMaterialID, kShader);

    MStatus kStatus;
    MFnDependencyNode kShaderNode(kShader, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kPlugColorR;
    MPlug kPlugColorG;
    MPlug kPlugColorB;

    // Check for the NiMultiShader
    if(MString("NiMultiShader") == kShaderNode.typeName())
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("MaterialDiffuseR", &kStatus);
        assert(kStatus == MS::kSuccess);

        kPlugColorG = kShaderNode.findPlug("MaterialDiffuseG", &kStatus);
        assert(kStatus == MS::kSuccess);

        kPlugColorB = kShaderNode.findPlug("MaterialDiffuseB", &kStatus);
        assert(kStatus == MS::kSuccess);
    }
    else
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("colorR", &kStatus);
        assert(kStatus == MS::kSuccess);

        kPlugColorG = kShaderNode.findPlug("colorG", &kStatus);
        assert(kStatus == MS::kSuccess);

        kPlugColorB = kShaderNode.findPlug("colorB", &kStatus);
        assert(kStatus == MS::kSuccess);
    }

    if (!kPlugColorR.isConnected() && 
        !kPlugColorG.isConnected() && 
        !kPlugColorB.isConnected() )
    {
        return;
    }


    unsigned int uiNumKeys;
    NiPosKey* pkKeys;
    NiAnimationKey::KeyType eType;
    if( ConvertPosAnim(kPlugColorR, kPlugColorG, kPlugColorB, uiNumKeys, 
        pkKeys, eType) == MS::kFailure)
    {
        return;
    }

    // Create the Data
    NiPosData* pkData = new NiPosData;
    pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    // Create the Interpolator
    NiPoint3Interpolator* pkInterp = new NiPoint3Interpolator(pkData);
    pkInterp->Collapse();

    // Create the controller
    NiMaterialColorControllerPtr spController = new NiMaterialColorController;
    spController->SetInterpolator(pkInterp);
    spController->ResetTimeExtrema();

    spController->SetType(NiMaterialColorController::DIFF);
    spController->SetTarget(m_spMaterial);
    spController->SetCycleType(NiTimeController::LOOP);

}
//---------------------------------------------------------------------------
void MyiMaterial::CreateAnimatedSpecularColor()
{
    // Get the shader node so we can get the shader type
    MObject kShader;
    DtExt_MtlGetShader(m_iMaterialID, kShader);

    MStatus kStatus;
    MFnDependencyNode kShaderNode(kShader, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kPlugColorR;
    MPlug kPlugColorG;
    MPlug kPlugColorB;

    // Check for the NiMultiShader
    if(MString("NiMultiShader") == kShaderNode.typeName())
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("MaterialSpecularR", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorG = kShaderNode.findPlug("MaterialSpecularG", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorB = kShaderNode.findPlug("MaterialSpecularB", &kStatus);
        if(kStatus != MS::kSuccess) return;
    }
    else
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("specularColorR", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorG = kShaderNode.findPlug("specularColorG", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorB = kShaderNode.findPlug("specularColorB", &kStatus);
        if(kStatus != MS::kSuccess) return;
    }

    if (!kPlugColorR.isConnected() && 
        !kPlugColorG.isConnected() && 
        !kPlugColorB.isConnected() )
    {
        return;
    }


    unsigned int uiNumKeys;
    NiPosKey* pkKeys;
    NiAnimationKey::KeyType eType;
    if( ConvertPosAnim(kPlugColorR, kPlugColorG, kPlugColorB, uiNumKeys, 
        pkKeys, eType) == MS::kFailure)
    {
        return;
    }

    // Create the Data
    NiPosData* pkData = new NiPosData;
    pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    // Create the Interpolator
    NiPoint3Interpolator* pkInterp = new NiPoint3Interpolator(pkData);
    pkInterp->Collapse();

    // Create the controller
    NiMaterialColorControllerPtr spController = new NiMaterialColorController;
    spController->SetInterpolator(pkInterp);
    spController->ResetTimeExtrema();

    spController->SetType(NiMaterialColorController::SPEC);
    spController->SetTarget(m_spMaterial);
    spController->SetCycleType(NiTimeController::LOOP);
}
//---------------------------------------------------------------------------
void MyiMaterial::CreateAnimatedAmbientColor()
{
    // Get the shader node so we can get the shader type
    MObject kShader;
    DtExt_MtlGetShader(m_iMaterialID, kShader);

    MStatus kStatus;
    MFnDependencyNode kShaderNode(kShader, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kPlugColorR;
    MPlug kPlugColorG;
    MPlug kPlugColorB;

    // Check for the NiMultiShader
    if(MString("NiMultiShader") == kShaderNode.typeName())
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("MaterialAmbientR", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorG = kShaderNode.findPlug("MaterialAmbientG", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorB = kShaderNode.findPlug("MaterialAmbientB", &kStatus);
        if(kStatus != MS::kSuccess) return;
    }
    else
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("ambientColorR", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorG = kShaderNode.findPlug("ambientColorG", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorB = kShaderNode.findPlug("ambientColorB", &kStatus);
        if(kStatus != MS::kSuccess) return;
    }

    if (!kPlugColorR.isConnected() && 
        !kPlugColorG.isConnected() && 
        !kPlugColorB.isConnected() )
    {
        return;
    }


    unsigned int uiNumKeys;
    NiPosKey* pkKeys;
    NiAnimationKey::KeyType eType;
    if( ConvertPosAnim(kPlugColorR, kPlugColorG, kPlugColorB, uiNumKeys, 
        pkKeys, eType) == MS::kFailure)
    {
        return;
    }

    // Create the Data
    NiPosData* pkData = new NiPosData;
    pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    // Create the Interpolator
    NiPoint3Interpolator* pkInterp = new NiPoint3Interpolator(pkData);
    pkInterp->Collapse();

    // Create the controller
    NiMaterialColorControllerPtr spController = new NiMaterialColorController;
    spController->SetInterpolator(pkInterp);
    spController->ResetTimeExtrema();

    spController->SetType(NiMaterialColorController::AMB);
    spController->SetTarget(m_spMaterial);
    spController->SetCycleType(NiTimeController::LOOP);
}
//---------------------------------------------------------------------------
void MyiMaterial::CreateAnimatedEmittanceColor()
{
    // Get the shader node so we can get the shader type
    MObject kShader;
    DtExt_MtlGetShader(m_iMaterialID, kShader);

    MStatus kStatus;
    MFnDependencyNode kShaderNode(kShader, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kPlugColorR;
    MPlug kPlugColorG;
    MPlug kPlugColorB;

    // Check for the NiMultiShader
    if(MString("NiMultiShader") == kShaderNode.typeName())
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("MaterialEmittanceR", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorG = kShaderNode.findPlug("MaterialEmittanceG", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorB = kShaderNode.findPlug("MaterialEmittanceB", &kStatus);
        if(kStatus != MS::kSuccess) return;
    }
    else
    {
        // examine animatable parameters to see if they're animated
        kPlugColorR = kShaderNode.findPlug("incandescenceR", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorG = kShaderNode.findPlug("incandescenceG", &kStatus);
        if(kStatus != MS::kSuccess) return;

        kPlugColorB = kShaderNode.findPlug("incandescenceB", &kStatus);
        if(kStatus != MS::kSuccess) return;
    }

    if (!kPlugColorR.isConnected() && 
        !kPlugColorG.isConnected() && 
        !kPlugColorB.isConnected() )
    {
        return;
    }


    unsigned int uiNumKeys;
    NiPosKey* pkKeys;
    NiAnimationKey::KeyType eType;
    if( ConvertPosAnim(kPlugColorR, kPlugColorG, kPlugColorB, uiNumKeys, 
        pkKeys, eType) == MS::kFailure)
    {
        return;
    }

    // Create the Data
    NiPosData* pkData = new NiPosData;
    pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    // Create the Interpolator
    NiPoint3Interpolator* pkInterp = new NiPoint3Interpolator(pkData);
    pkInterp->Collapse();

    // Create the controller
    NiMaterialColorControllerPtr spController = new NiMaterialColorController;
    spController->SetInterpolator(pkInterp);
    spController->ResetTimeExtrema();

    spController->SetType(NiMaterialColorController::SELF_ILLUM);
    spController->SetTarget(m_spMaterial);
    spController->SetCycleType(NiTimeController::LOOP);
}
//---------------------------------------------------------------------------
void MyiMaterial::CreateAnimatedAlpha()
{
    // Get the shader node so we can get the shader type
    MObject kShader;
    DtExt_MtlGetShader(m_iMaterialID, kShader);

    MStatus kStatus;
    MFnDependencyNode kShaderNode(kShader, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kPlugColorR = kShaderNode.findPlug("transparencyR", &kStatus);
    if(kStatus != MS::kSuccess) return;

    if (!kPlugColorR.isConnected())
    {
        return;
    }


    // Create the keys but Invert the keys because we need to convert
    // between Maya Transparency to Gamebryo Alpha
    unsigned int uiNumKeys;
    NiFloatKey* pkKeys;
    NiAnimationKey::KeyType eType;
    if( ConvertFloatAnim(kPlugColorR, uiNumKeys, pkKeys, eType, true) == MS::kFailure)
    {
        return;
    }
    
    // Add 1.0 to the keys to get them back to 1.0 - 0.0
    unsigned int uiLoop;

    switch(eType)
    {
    case NiAnimationKey::LINKEY:
        for(uiLoop = 0; uiLoop < uiNumKeys; uiLoop++)
        {
            ((NiLinFloatKey*)pkKeys)[uiLoop].SetValue(((NiLinFloatKey*)pkKeys)[uiLoop].GetValue() + 1.0f);
        }
        break;
    case NiAnimationKey::BEZKEY:
        for(uiLoop = 0; uiLoop < uiNumKeys; uiLoop++)
        {
            ((NiBezFloatKey*)pkKeys)[uiLoop].SetValue(((NiBezFloatKey*)pkKeys)[uiLoop].GetValue() + 1.0f);
        }
        break;
    default:
        assert(0);
    }

    // Create the Data
    NiFloatData* pkData = new NiFloatData;
    pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    // Create the Interpolator
    NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkData);
    pkInterp->Collapse();

    // Create the controller
    NiAlphaControllerPtr spController = new NiAlphaController;
    spController->SetInterpolator(pkInterp);
    spController->ResetTimeExtrema();

    spController->SetTarget(m_spMaterial);
    spController->SetCycleType(NiTimeController::LOOP);
}
//---------------------------------------------------------------------------
MyiPixelShader* MyiMaterial::CreatePixelShader()
{
    MObject kMaterial;
    DtExt_MtlGetShader(m_iMaterialID, kMaterial);

    MStatus kStatus;
    MFnDependencyNode kMaterialNode(kMaterial, &kStatus);
    assert(kStatus == MS::kSuccess);

    // Get the PixelShaderName
    MPlug kShaderName = kMaterialNode.findPlug("PixelShaderName", &kStatus);

    if(kStatus != MS::kSuccess)
        return NULL;




    // Get the Viewer Implementation
    MPlug kImplementation = kMaterialNode.findPlug("PixelShaderImplementation", &kStatus);

    if(kStatus != MS::kSuccess)
        return NULL;

    // Get the Export Implementation
    MPlug kExportImplementation = kMaterialNode.findPlug("PixelShaderExportImplementation", &kStatus);

    if(kStatus != MS::kSuccess)
        return NULL;





    MString kMSShaderName;
    kStatus = kShaderName.getValue(kMSShaderName);

    if((kStatus != MS::kSuccess) || (kMSShaderName == ""))
        return NULL;

    NiShaderDesc* pkShaderDesc = NiShaderToolkit::GetToolkit()->GetShaderDesc(kMSShaderName.asChar());

    // Check to see if there is no shader by that name
    if(pkShaderDesc == NULL)
        return NULL;

    MyiPixelShader* pkShader = new MyiPixelShader;

    pkShader->m_spShader = new NiShader;

    // Set the Normal Map Flags
    pkShader->m_eNBTMethod = (NiGeometryData::DataFlags)pkShaderDesc->GetBinormalTangentMethod();


    char pcShaderName[256];
    strcpy(pcShaderName, kMSShaderName.asChar());
    pkShader->m_spShader->SetName(pcShaderName);



    // Get the Implementation
    int iImp = 0;

    // Determine if we are viewing
    char *pcSceneName;
    DtSceneGetName(&pcSceneName);

    // Set the Options
    if(strcmp(pcSceneName,"NifViewerMode")==0)
    {
        // Get the Viewer Implementation
        kStatus = kImplementation.getValue(iImp);

        if(kStatus != MS::kSuccess)
        {
            delete pkShader;
            return NULL;
        }
    }
    else
    {
        // Get the Export Implementation
        kStatus = kExportImplementation.getValue(iImp);

        if(kStatus != MS::kSuccess)
        {
            delete pkShader;
            return NULL;
        }
    }

    // the Shaders are 1 based in the interface but zero based in code
    unsigned int uiImp;
    if (iImp == 0)
    {
        uiImp = NiShader::DEFAULT_IMPLEMENTATION;
    }
    else
    {
        uiImp = iImp - 1;
    }

    pkShader->m_spShader->SetImplementation(uiImp);



    // Create a node to hold our extra data and controllers
    pkShader->m_spAttributeNode = new NiNode();


    // Add the Bones per Partition to the TriShape
    unsigned int uiBonesPerPartition = pkShaderDesc->GetBonesPerPartition();
    NiIntegerExtraData* pkBonesPerPart = 
        new NiIntegerExtraData(uiBonesPerPartition);
    pkBonesPerPart->SetName(NI_BONES_PER_PARTITION_KEY);
    pkShader->m_spAttributeNode->AddExtraData(pkBonesPerPart);

    // Create the Attributes
    for(unsigned int uiALoop = 0; 
        uiALoop < pkShaderDesc->GetNumberOfAttributes(); uiALoop++)
    {
        const NiShaderAttributeDesc* pkDesc;

        if(uiALoop == 0)
            pkDesc = pkShaderDesc->GetFirstAttribute();
        else
            pkDesc = pkShaderDesc->GetNextAttribute();
        
        // Create Attributes
        if(!CreatePixelShaderAttribute(pkShader->m_spAttributeNode,
            pkShader->m_spShader->GetName(), pkDesc, kMaterialNode))
        {
            delete pkShader;
            return NULL;
        }
    }

    return pkShader;
}
//---------------------------------------------------------------------------
bool MyiMaterial::CreatePixelShaderAttribute(NiNodePtr spNode, 
        const char* pcShaderName, const NiShaderAttributeDesc* pkDesc,
        MFnDependencyNode& kNode)
{
    // Skip Hidden Attributes
    if (pkDesc->IsHidden())
        return true;


    // Create the Base Attribute Name
    char pcBaseName[256];
    CreateAttributeName(pcShaderName, pkDesc, pcBaseName);

    MPlug kMPlug;
    MStatus kStatus;
    MString MBaseName(pcBaseName);


    switch(pkDesc->GetType())
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
        {
            // Read the Plug
            kMPlug = kNode.findPlug(MBaseName, &kStatus);

            if(kStatus != MS::kSuccess) return false;

            bool bVal;
            if (kMPlug.getValue(bVal) != MS::kSuccess)
                return false;

            // Create the Extra Data
            NiBooleanExtraData* pkData = new NiBooleanExtraData(bVal);
            spNode->AddExtraData( pkDesc->GetName(), pkData );
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
        {
            // Read the Plug
            kMPlug = kNode.findPlug(MBaseName, &kStatus);

            if(kStatus != MS::kSuccess) return false;

            MString kMString;
            if (kMPlug.getValue(kMString) != MS::kSuccess)
                return false;

            NiStringExtraData* pkData = new NiStringExtraData(kMString.asChar());
            spNode->AddExtraData(pkDesc->GetName(), pkData);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            // Read the Plug
            kMPlug = kNode.findPlug(pcBaseName, &kStatus);

            if(kStatus != MS::kSuccess) return false;

            int iVal;
            if (kMPlug.getValue(iVal) != MS::kSuccess)
                return false;

            NiIntegerExtraData* pkData = new NiIntegerExtraData(iVal);
            spNode->AddExtraData(pkDesc->GetName(), pkData);

            // Create any animation
            if(kMPlug.isConnected())
            {
                char pcBuffer[512];
                sprintf(pcBuffer, "Warning:: Animation not supported on unsigned int attribute.  Shader: %s    Attribute: %s. \n",pcShaderName, pkDesc->GetName());
        
                DtExt_Err(pcBuffer);
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            // Read the Plug
            kMPlug = kNode.findPlug(pcBaseName, &kStatus);

            if(kStatus != MS::kSuccess) return false;

            float fVal;
            if (kMPlug.getValue(fVal) != MS::kSuccess)
                return false;

            NiFloatExtraData* pkData = new NiFloatExtraData(fVal);
            spNode->AddExtraData(pkDesc->GetName(), pkData);

            // Create any animation
            if(kMPlug.isConnected())
            {
                unsigned int uiNumKeys;
                NiFloatKey* pkKeys;
                NiAnimationKey::KeyType eType;
                if(ConvertFloatAnim(kMPlug, uiNumKeys, pkKeys, eType) == MS::kSuccess)
                {
                    // Create the controller data
                    NiFloatData* pkAnimData = new NiFloatData;
                    pkAnimData->ReplaceAnim(pkKeys, uiNumKeys, eType);

                    // Create the Interpolator
                    NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkAnimData);

                    // Create the controller
                    NiFloatExtraDataController* pkController = 
                        new NiFloatExtraDataController(pkData->GetName());

                    pkController->SetInterpolator(pkInterp);
                    pkController->ResetTimeExtrema();

                    // Attach the Controller
                    pkController->SetTarget(spNode);
                }
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            // Read the Plugs
            MPlug Plug1 = kNode.findPlug(MBaseName + MString("_1"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug2 = kNode.findPlug(MBaseName + MString("_2"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            float* pfVal = new float[2];

            if (Plug1.getValue(pfVal[0]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug2.getValue(pfVal[1]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            NiFloatsExtraData* pkData = new NiFloatsExtraData(2, pfVal);
            spNode->AddExtraData(pkDesc->GetName(), pkData);

            // Create the Animations
            CreateFloatsAnimation(Plug1, pkData, 0, spNode );
            CreateFloatsAnimation(Plug2, pkData, 1, spNode );
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            // Read the Plugs
            MPlug Plug1 = kNode.findPlug(MBaseName + MString("_1"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug2 = kNode.findPlug(MBaseName + MString("_2"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug3 = kNode.findPlug(MBaseName + MString("_3"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            float* pfVal = new float[3];

            if (Plug1.getValue(pfVal[0]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug2.getValue(pfVal[1]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug3.getValue(pfVal[2]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            NiFloatsExtraData* pkData = new NiFloatsExtraData(3, pfVal);
            spNode->AddExtraData(pkDesc->GetName(), pkData);

            // Create the Animations
            CreateFloatsAnimation(Plug1, pkData, 0, spNode );
            CreateFloatsAnimation(Plug2, pkData, 1, spNode );
            CreateFloatsAnimation(Plug3, pkData, 2, spNode );
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            // Read the Plugs
            MPlug Plug1 = kNode.findPlug(MBaseName + MString("_1"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug2 = kNode.findPlug(MBaseName + MString("_2"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug3 = kNode.findPlug(MBaseName + MString("_3"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug4 = kNode.findPlug(MBaseName + MString("_4"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            float* pfVal = new float[4];

            if (Plug1.getValue(pfVal[0]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug2.getValue(pfVal[1]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug3.getValue(pfVal[2]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug4.getValue(pfVal[3]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            NiFloatsExtraData* pkData = new NiFloatsExtraData(4, pfVal);
            spNode->AddExtraData(pkDesc->GetName(), pkData);

            // Create the Animations
            CreateFloatsAnimation(Plug1, pkData, 0, spNode );
            CreateFloatsAnimation(Plug2, pkData, 1, spNode );
            CreateFloatsAnimation(Plug3, pkData, 2, spNode );
            CreateFloatsAnimation(Plug4, pkData, 3, spNode );
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            // Read the Plugs
            MPlug Plug00 = kNode.findPlug(MBaseName + MString("_00"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug01 = kNode.findPlug(MBaseName + MString("_01"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug02 = kNode.findPlug(MBaseName + MString("_02"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug10 = kNode.findPlug(MBaseName + MString("_10"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug11 = kNode.findPlug(MBaseName + MString("_11"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug12 = kNode.findPlug(MBaseName + MString("_12"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug20 = kNode.findPlug(MBaseName + MString("_20"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug21 = kNode.findPlug(MBaseName + MString("_21"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug22 = kNode.findPlug(MBaseName + MString("_22"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            float* pfVal = new float[9];

            if (Plug00.getValue(pfVal[0]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug01.getValue(pfVal[1]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug02.getValue(pfVal[2]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug10.getValue(pfVal[3]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug11.getValue(pfVal[4]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug12.getValue(pfVal[5]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug20.getValue(pfVal[6]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug21.getValue(pfVal[7]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug22.getValue(pfVal[8]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }


            NiFloatsExtraData* pkData = new NiFloatsExtraData(9, pfVal);
            spNode->AddExtraData(pkDesc->GetName(), pkData);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            // Read the Plugs
            MPlug Plug00 = kNode.findPlug(MBaseName + MString("_00"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug01 = kNode.findPlug(MBaseName + MString("_01"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug02 = kNode.findPlug(MBaseName + MString("_02"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug03 = kNode.findPlug(MBaseName + MString("_03"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug10 = kNode.findPlug(MBaseName + MString("_10"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug11 = kNode.findPlug(MBaseName + MString("_11"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug12 = kNode.findPlug(MBaseName + MString("_12"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug13 = kNode.findPlug(MBaseName + MString("_13"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug20 = kNode.findPlug(MBaseName + MString("_20"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug21 = kNode.findPlug(MBaseName + MString("_21"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug22 = kNode.findPlug(MBaseName + MString("_22"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug23 = kNode.findPlug(MBaseName + MString("_23"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug30 = kNode.findPlug(MBaseName + MString("_30"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug31 = kNode.findPlug(MBaseName + MString("_31"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug32 = kNode.findPlug(MBaseName + MString("_32"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug33 = kNode.findPlug(MBaseName + MString("_33"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            float* pfVal = new float[16];

            if (Plug00.getValue(pfVal[0]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug01.getValue(pfVal[1]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug02.getValue(pfVal[2]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug03.getValue(pfVal[3]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug10.getValue(pfVal[4]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug11.getValue(pfVal[5]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug12.getValue(pfVal[6]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug13.getValue(pfVal[7]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug20.getValue(pfVal[8]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug21.getValue(pfVal[9]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug22.getValue(pfVal[10]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug23.getValue(pfVal[11]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug30.getValue(pfVal[12]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug31.getValue(pfVal[13]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug32.getValue(pfVal[14]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug33.getValue(pfVal[15]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }


            NiFloatsExtraData* pkData = new NiFloatsExtraData(16, pfVal);
            spNode->AddExtraData(pkDesc->GetName(), pkData);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            // Read the Plugs
            MPlug Plug1 = kNode.findPlug(MBaseName + MString("Red"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug2 = kNode.findPlug(MBaseName + MString("Green"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug3 = kNode.findPlug(MBaseName + MString("Blue"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            MPlug Plug4 = kNode.findPlug(MBaseName + MString("_Alpha"), &kStatus);
            if(kStatus != MS::kSuccess) return false;

            float* pfVal = new float[4];

            if (Plug1.getValue(pfVal[0]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug2.getValue(pfVal[1]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug3.getValue(pfVal[2]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            if (Plug4.getValue(pfVal[3]) != MS::kSuccess)
            {
                delete[] pfVal;
                return false;
            }

            NiColorA kColor(pfVal[0], pfVal[1], pfVal[2], pfVal[3]);
            NiColorExtraData* pkData = new NiColorExtraData(kColor);

            spNode->AddExtraData(pkDesc->GetName(), pkData);

            
            if (Plug1.isConnected() || Plug2.isConnected() || 
                Plug3.isConnected() || Plug3.isConnected())
            {
                unsigned int uiNumKeys;
                NiColorKey* pkKeys;
                NiAnimationKey::KeyType eType;
                
                if (ConvertColorAlphaAnim(Plug1, Plug2, Plug3, Plug3, uiNumKeys, pkKeys, eType) == MS::kSuccess)
                {
                    // Create the Data
                    NiColorData* pkAnimData = new NiColorData;
                    pkAnimData->ReplaceAnim(pkKeys, uiNumKeys, eType);

                    // Create the Interpolator
                    NiColorInterpolator* pkInterp = new NiColorInterpolator(pkAnimData);

                    // Create the Controller
                    NiColorExtraDataController* pkController = new NiColorExtraDataController(
                        pkData->GetName());

                    pkController->SetInterpolator(pkInterp);
                    pkController->ResetTimeExtrema();
                    
                    pkController->SetCycleType(NiTimeController::LOOP);
                    pkController->SetAnimType(NiTimeController::APP_INIT);
                    pkController->SetActive(true);

                    
                    // Attach to the object
                    pkController->SetTarget(spNode);
                }
            }

        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        {
            // Read the Plug
            kMPlug = kNode.findPlug(MBaseName + MString("_Map"), &kStatus);

            if(kStatus != MS::kSuccess) return false;

            int iVal;
            if (kMPlug.getValue(iVal) != MS::kSuccess)
                return false;

            // Create the Extra Data
            NiIntegerExtraData* pkData = new NiIntegerExtraData(iVal);
            spNode->AddExtraData( pkDesc->GetName(), pkData );
        }
        break;
    default:
        break;
    }

    return true;
}
//---------------------------------------------------------------------------
void MyiMaterial::CreateAttributeName(const char* pcShaderName, 
    const NiShaderAttributeDesc* pkDesc, char* pcBuffer)
{
    sprintf(pcBuffer, "Ni_PixelShaderAttribute_%s_%s", pcShaderName,
        pkDesc->GetName());
}
//---------------------------------------------------------------------------
void MyiMaterial::CreateFloatsAnimation(MPlug kMPlug, 
    NiFloatsExtraData* pkData, int iIndex, NiNodePtr spNode )
{
    // Create any animation
    if(kMPlug.isConnected())
    {
        unsigned int uiNumKeys;
        NiFloatKey* pkKeys;
        NiAnimationKey::KeyType eType;
        if(ConvertFloatAnim(kMPlug, uiNumKeys, pkKeys, eType) == MS::kSuccess)
        {
            // Create the controller data
            NiFloatData* pkAnimData = new NiFloatData;
            pkAnimData->ReplaceAnim(pkKeys, uiNumKeys, eType);
            
            // Create the Interpolator
            NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkAnimData);

            // Create the controller
            NiFloatsExtraDataController* pkController = 
                new NiFloatsExtraDataController(pkData->GetName(), iIndex);

            pkController->SetInterpolator(pkInterp);
            pkController->ResetTimeExtrema();
            
            // Attach the Controller
            pkController->SetTarget(spNode);
        }
    }
}
//---------------------------------------------------------------------------

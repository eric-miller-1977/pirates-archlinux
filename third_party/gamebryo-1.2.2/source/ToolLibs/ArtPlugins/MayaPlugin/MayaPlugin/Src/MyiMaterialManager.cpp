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



//---------------------------------------------------------------------------
MyiMaterialManager::MyiMaterialManager(void)
{
    m_uiMaterials           = 0;
    m_sppMaterials          = NULL;
    m_ppPixelShaders        = NULL;
    
    m_spVertexProperty      = NULL;
    
    int iMaterialCnt;

    DtMtlGetSceneCount( &iMaterialCnt );
    if (iMaterialCnt > 0)
    {
        if (!SpecularInit())
            return;

        // The Info we need is not available from the material.
        // So the following two lines are commented out.
        //  if (!VertexColorInit())
        //      return;

        m_sppMaterials = new NiMaterialPropertyPtr[iMaterialCnt];
        m_ppPixelShaders = new MyiPixelShader*[iMaterialCnt];

        for (int i = 0; i < iMaterialCnt; i++)
        {
            MyiMaterial kMyiMaterial( i );
            
            if (kMyiMaterial.Fail())
                return;

            m_sppMaterials[i] = kMyiMaterial.GetMaterial();
            m_ppPixelShaders[i] = kMyiMaterial.CreatePixelShader();

            // progressively increment m_uiMaterials so that, if there is a
            // failure before all materials are initialized, the destructot
            // will delete the right number of user data elements.
            m_uiMaterials++;
        }
    }
    m_bFail = false;
}
//---------------------------------------------------------------------------
MyiMaterialManager::~MyiMaterialManager()
{
    // Delete the materials
    if (m_sppMaterials)
        delete [] m_sppMaterials;
    m_sppMaterials = NULL;

    // Delete the PixelShaders
    for(unsigned int uiLoop = 0; uiLoop < m_uiMaterials; uiLoop++)
    {
        if(m_ppPixelShaders[uiLoop] != NULL)
            delete m_ppPixelShaders[uiLoop];

        m_ppPixelShaders[uiLoop] = NULL;
    }

    if (m_ppPixelShaders)
        delete [] m_ppPixelShaders;
    m_ppPixelShaders = NULL;

    // Free the Specular Values
    m_spSpecularOn = NULL;
    m_spSpecularOff = NULL;
}
//---------------------------------------------------------------------------
void MyiMaterialManager::GetMaterial(int iMaterialID, 
    NiMaterialProperty *&pMaterial,
    NiSpecularProperty *&pSpecular, 
    NiVertexColorProperty *&pVertexColor,
    NiAlphaProperty *&pAlphaProperty)
{
    // return the NiMaterialProperty corresponding to Material. If needed,
    // also return a specular property and a vertex color property. If a specular 
    // property is not needed, set pSpecular to NULL. Likewise for vertex color 
    // properties and pVertexColor.

    pAlphaProperty  = NULL;
    pVertexColor    = NULL;
    pSpecular       = NULL;

    pMaterial = m_sppMaterials[iMaterialID];
    
    // Determine if we have should add an alpha property.
    if ((pMaterial->GetAlpha() < 1.0f) ||
        (pMaterial->GetController(&NiAlphaController::m_RTTI) != NULL))
    {
        NiAlphaProperty* pAlpha = new NiAlphaProperty;
        pAlpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA);
        pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
        pAlpha->SetAlphaBlending(true);
        pAlphaProperty = pAlpha;
    }

    // Turn on or off the specular Since there are just two possibilities
    // All object share simular properties
    if (IsSpecular(iMaterialID))
    {
        pSpecular = m_spSpecularOn;
    }
    else
    {
        pSpecular = m_spSpecularOff;
    }


    if (HasVertexColors(iMaterialID)) 
    {
        pVertexColor = m_spVertexProperty;
    }
}
//---------------------------------------------------------------------------
bool MyiMaterialManager::SpecularInit()
{
    // Create the Specular values
    m_spSpecularOn = new NiSpecularProperty;
    if (m_spSpecularOn == NULL)
        return false;
    m_spSpecularOn->SetSpecular(true);

    // Create the Specular values
    m_spSpecularOff = new NiSpecularProperty;
    if (m_spSpecularOff == NULL)
        return false;
    m_spSpecularOff->SetSpecular(false);

    return true;
}
//---------------------------------------------------------------------------
bool MyiMaterialManager::VertexColorInit()
{
    m_spVertexProperty      = new NiVertexColorProperty;
    if (m_spVertexProperty == NULL)
        return false;

    //m_spVertexProperty->SetColorMode((NiVertexColorProperty::ColorMode)COLOR_LIT_X_VERTEX);
    m_spVertexProperty->SetSourceMode(NiVertexColorProperty::SourceVertexMode::SOURCE_AMB_DIFF);
    m_spVertexProperty->SetLightingMode(NiVertexColorProperty::LightingMode::LIGHTING_E_A_D);

    return true;
}
//---------------------------------------------------------------------------
bool MyiMaterialManager::IsSpecular(unsigned int i) const
{

    assert(i < m_uiMaterials);
    if(m_sppMaterials[i]->GetSpecularColor() != NiColor::BLACK)
        return true;

    // Check to see if the Specular Color is animated
    NiTimeController* pkTController = m_sppMaterials[i]->GetControllers();

    // Scan each controller looking for an NiMaterialColor Controller
    while(pkTController != NULL)
    {
        NiMaterialColorController* pkColorController = 
            NiDynamicCast(NiMaterialColorController, pkTController);

        if((pkColorController != NULL) &&
           (pkColorController->GetType() == NiMaterialColorController::SPEC))
           return true;

        pkTController = pkTController->GetNext();
    }

    return false;

}
//---------------------------------------------------------------------------
bool MyiMaterialManager::HasVertexColors(unsigned int iMaterialID) const
{
    // Doesn't appear that this information can be queryed
    // from the material manager... instead, we probably
    // have to get this from the shape itself.
    return true;
}
//---------------------------------------------------------------------------
void MyiMaterialManager::AddPixelShaderAndAttributes(unsigned int iMaterialID,
        NiGeometry* pkGeometry)
{
    // Fill in data
    if( m_ppPixelShaders[ iMaterialID ] == NULL)
        return;

    // Set the Shader
    pkGeometry->SetShader( m_ppPixelShaders[ iMaterialID ]->m_spShader );

    NiNodePtr spNode = m_ppPixelShaders[ iMaterialID ]->m_spAttributeNode;

    // Copy over any Extra Data Attributes
    for(unsigned int uiLoop = 0; uiLoop < spNode->GetExtraDataSize(); uiLoop++)
    {
        NiExtraData* pkData = spNode->GetExtraDataAt(uiLoop);

        NiExtraData* pkClone = (NiExtraData* )pkData->Clone();

        pkGeometry->AddExtraData(pkClone->GetName(), pkClone);

        // Check for Skinning shader being applied to a nonskined object
        if ((strcmp(pkClone->GetName(), "NiBonesPerPartition") == 0) &&
            (((NiIntegerExtraData*)pkClone)->GetValue() > 0) &&
            (pkGeometry->GetSkinInstance() == NULL))
        {
             DtExt_Err(
                "Error:: Geometry %s is not skinned but the shader %s "
                "IS a skinning shader.\n", pkGeometry->GetName(), 
                m_ppPixelShaders[ iMaterialID ]->m_spShader->GetName());
        }

        // Check for NON Skinning shader being applied to a skined object
        if ((strcmp(pkClone->GetName(), "NiBonesPerPartition") == 0) &&
            (((NiIntegerExtraData*)pkClone)->GetValue() == 0) &&
            (pkGeometry->GetSkinInstance() != NULL))
        {
             DtExt_Err(
                "Error:: Geometry %s is skinned but the shader %s "
                "is NOT a skinning shader.\n", pkGeometry->GetName(), 
                m_ppPixelShaders[ iMaterialID ]->m_spShader->GetName());
        }
    }

    // Copy over any Controllers to the TriShape
    NiExtraDataController* pkCtrl = (NiExtraDataController*)spNode->GetControllers();

    while(pkCtrl != NULL)
    {
        NiExtraDataController* pkClone = (NiExtraDataController*)pkCtrl->Clone();

        const char* pcName = pkCtrl->GetExtraDataName();

        pkClone->SetTarget( (NiObjectNET*)pkGeometry);

        pkCtrl = (NiExtraDataController*)pkCtrl->GetNext();
    }

    // Create the BiNormal Tangent Data
    if ((gExport.m_eExportForPlatform == RENDER_DX8) || 
         (gExport.m_eExportForPlatform == RENDER_XBOX))
    {
        NiGeometryData* pkGeomData = pkGeometry->GetModelData();
        
        if (pkGeomData)
        {
            pkGeomData->StoreNormalBinormalTangent(m_ppPixelShaders[ iMaterialID ]->m_eNBTMethod);
            NiNBTCalculation::SetupBinormalTangentData(pkGeometry);
        }
    }

}
//---------------------------------------------------------------------------

   
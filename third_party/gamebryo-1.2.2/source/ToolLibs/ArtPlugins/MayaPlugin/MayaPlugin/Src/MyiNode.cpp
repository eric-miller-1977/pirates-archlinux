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
#include "maya/MFnTransform.h"
#include "maya/MFnAttribute.h"


//  After exparamentation this is the order which transforms seem to happen
//
//      Pivot -> Joint Orientation -> Rotate Axis -> Rotation
//
//  SO to create this in the scene graph
//
//      m_spNode -> m_spRotateAxis -> m_spPivot -> m_spOrientation
//      
//

//---------------------------------------------------------------------------
MyiNode::~MyiNode(void)
{
    ;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleLight(int iComponentNum, 
                          NiTList<NiAVObject*>& pkSelectedObjects,
                          NiLightPtr* sppLights)
{
    assert(m_pkTransformController == NULL);

    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    int iLightNum = gMDtObjectGetTypeIndex(iComponentNum);

    // Determine if Light is animated...
    CheckForAnimations(iComponentNum);

    m_spNode = CreateNiNode(iComponentNum, ETypeLight);

    if (m_spNode == NULL)
        return false;

#ifdef SHOW_OBJECT_TYPE_IN_NAME
    if (m_bAnimated)
        sprintf(szName,"AnimNode for Light %d: ",iLightNum);
    else
        sprintf(szName,"NiNode for Light %d: ",iLightNum);
#endif

    AddABVNamingConvention(szName, iComponentNum, ETypeLight);

    // SET THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    // Set the transforms.
    if(!CreateTransformsAndAnimation(iComponentNum))
        return false;


    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);
    CreateMorphTagExtraData(iComponentNum);
    CreateTextKeyExtraData(iComponentNum);

    if (!MakeChildren( iComponentNum, m_spNode, pkSelectedObjects, sppLights ))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleParticleSystemEmitter(int iComponentNum, 
                                          NiTList<NiAVObject*>& pkSelectedObjects,
                                          NiLightPtr* sppLights )
{
    assert(m_pkTransformController == NULL);

    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    int iParticleSystemEmitterNum = gMDtObjectGetTypeIndex(iComponentNum);

    // Determine if Light is animated...
    CheckForAnimations(iComponentNum);

    m_spNode = CreateNiNode(iComponentNum, ETypeEmitter);

    if (m_spNode == NULL)
        return false;

#ifdef SHOW_OBJECT_TYPE_IN_NAME
    if (m_bAnimated)
        sprintf(szName,"AnimNode for Particle System %d: ",iParticleSystemEmitterNum);
    else
        sprintf(szName,"NiNode for Particle System %d: ",iParticleSystemEmitterNum);
#endif

    AddABVNamingConvention(szName, iComponentNum, ETypeEmitter);

    // SET THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    // Set the transforms.
    if(!CreateTransformsAndAnimation(iComponentNum))
        return false;


    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);
    CreateMorphTagExtraData(iComponentNum);
    CreateTextKeyExtraData(iComponentNum);

    if (!MakeChildren( iComponentNum, m_spNode, pkSelectedObjects, sppLights ))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleParticleSystemParticles(int iComponentNum, 
                                            NiTList<NiAVObject*>& pkSelectedObjects,
                                            NiLightPtr* sppLights)
{
    assert(m_pkTransformController == NULL);

    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    int iParticleSystemParticlesNum = gMDtObjectGetTypeIndex(iComponentNum);

    // Determine if Light is animated...
    CheckForAnimations(iComponentNum);

    m_spNode = CreateNiNode(iComponentNum, ETypeParticles);

    if (m_spNode == NULL)
        return false;

#ifdef SHOW_OBJECT_TYPE_IN_NAME
    if (m_bAnimated)
        sprintf(szName,"AnimNode for Particle System %d: ",iParticleSystemParticlesNum);
    else
        sprintf(szName,"NiNode for Particle System %d: ",iParticleSystemParticlesNum);
#endif

    AddABVNamingConvention(szName, iComponentNum, ETypeParticles);

    // SET THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    // Set the transforms.
    if(!CreateTransformsAndAnimation(iComponentNum))
        return false;

    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);
    CreateMorphTagExtraData(iComponentNum);
    CreateTextKeyExtraData(iComponentNum);

    if (!MakeChildren( iComponentNum, m_spNode, pkSelectedObjects, sppLights ))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleLevelOfDetail(int iComponentNum, 
                                  NiTList<NiAVObject*>& pkSelectedObjects,
                                  NiLightPtr* sppLights)
{
    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    int iLevelOfDetail = gMDtObjectGetTypeIndex(iComponentNum);

    // Determine if Light is animated...
    CheckForAnimations(iComponentNum);

    NiLODNode* pkLODNode = new NiLODNode;
    m_spNode = (NiNode*)pkLODNode;

    if (m_spNode == NULL)
        return false;

#ifdef SHOW_OBJECT_TYPE_IN_NAME
    if (m_bAnimated)
        sprintf(szName,"AnimNode for LOD %d: ",iParticleSystemNum);
    else
        sprintf(szName,"NiNode for LOD %d: ",iParticleSystemNum);
#endif

    AddABVNamingConvention(szName, iComponentNum, ETypeLevelOfDetail);

    // SET THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    // Set the transforms.
    if(!CreateTransformsAndAnimation(iComponentNum))
        return false;

    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);
    CreateMorphTagExtraData(iComponentNum);
    CreateTextKeyExtraData(iComponentNum);

    if (!MakeChildren( iComponentNum, m_spNode, pkSelectedObjects, sppLights ))
        return false;

    kMDtLevelOfDetail* pLOD = gLevelOfDetailManager.GetLevelOfDetail(iLevelOfDetail);

    // Because of the way LOD manager gets it's data the data is ALWAYS in the current
    // units if we want it or not.

    float fScaleForCurrentUnits = 1.0f;
    if(!gExport.m_bUseCurrentWorkingUnits)
        fScaleForCurrentUnits = 1.0f / (float)gMDtGetLinearUnitMultiplier();


    if (pLOD->m_bUseScreenLOD)
    {
        NiScreenLODData* pkScreenData = new NiScreenLODData;
        pkScreenData->SetNumProportions(pLOD->m_iNumScreenThresholds);
        
        for( int iLoop = 0; iLoop < pLOD->m_iNumScreenThresholds; iLoop++)
        {
            pkScreenData->SetProportion(iLoop, pLOD->m_afScreenThresholds[iLoop]);
        }
        
        pkLODNode->SetLODData(pkScreenData);
    }
    else
    {
        
        // Now the Children are Created Create the Ranges for Each 
        NiRangeLODData* pkRangeData = new NiRangeLODData;
        pkRangeData->SetNumRanges(pLOD->m_iNumThresholds + 1);

        pkRangeData->SetRange(0, 0.0f, pLOD->m_pfThresholds[0] * fScaleForCurrentUnits);
       
        for( int iLoop = 1; iLoop < pLOD->m_iNumThresholds; iLoop++)
        {
            pkRangeData->SetRange(iLoop, 
                pLOD->m_pfThresholds[iLoop-1] * fScaleForCurrentUnits, 
                pLOD->m_pfThresholds[iLoop] * fScaleForCurrentUnits);
        }
        
        pkRangeData->SetRange(pLOD->m_iNumThresholds, 
            pLOD->m_pfThresholds[pLOD->m_iNumThresholds-1] * fScaleForCurrentUnits, 
            NiSqrt(NI_INFINITY));
        
        pkLODNode->SetLODData(pkRangeData);
    }

    return true;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleCamera(int iComponentNum, 
                           NiTList<NiAVObject*>& pkSelectedObjects,
                           NiLightPtr* sppLights)
{
    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    int iCameraNum;

    // FIND AND CREATE THE CAMERA
    int iCameraCount;
    DtCameraGetCount( &iCameraCount );

    // COMPARE EACH CAMERA TO THE CURRENT COMPONENT TO FIND THE MATCH
    for( int iLoop = 0; iLoop < iCameraCount; iLoop++ )
    {
        MObject CameraTransformObject;
        MObject ComponentTransformObject;

        DtExt_CameraGetTransform( iLoop, CameraTransformObject );
        gMDtObjectGetTransform( iComponentNum, ComponentTransformObject );

        if(CameraTransformObject == ComponentTransformObject)
        {
            iCameraNum = iLoop;         
            break;
        }
    }


    // CHECK FOR DEFAULT CAMERAS
    if( !gExport.m_bExportDefaultMayaCameras &&
        ( ( strcmp( gMDtObjectGetName( iComponentNum ), "persp") == 0 ) ||
          ( strcmp( gMDtObjectGetName( iComponentNum ), "top") == 0 ) ||
          ( strcmp( gMDtObjectGetName( iComponentNum ), "front") == 0 ) ||
          ( strcmp( gMDtObjectGetName( iComponentNum ), "side") == 0 ) ) )
    {
        return false;
    }


    CheckForAnimations(iComponentNum);

    // CREATE A NEW NODE FOR THE CAMERA
    m_spNode = CreateNiNode(iComponentNum, ETypeCamera);

    if (m_spNode == NULL)
        return false;


#ifdef SHOW_OBJECT_TYPE_IN_NAME
    sprintf(szName,"Camera Node %d: ",iCameraNum);
#endif

    AddABVNamingConvention(szName, iComponentNum, ETypeCamera);

        // SET THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    // Set the transforms.
    if(!CreateTransformsAndAnimation(iComponentNum))
        return false;


    // CREATE THE NEW CAMERA AND ADD IT TO THE CAMERA NODE
    MyiCamera kNewCamera( iCameraNum );

    m_spNode->AttachChild((NiAVObject*)kNewCamera.GetCamera());

    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);
    CreateMorphTagExtraData(iComponentNum);
    CreateTextKeyExtraData(iComponentNum);

    if (!MakeChildren( iComponentNum, m_spNode, pkSelectedObjects, sppLights ))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleJointBone(int iComponentNum, 
                              NiTList<NiAVObject*>& pkSelectedObjects,
                              NiLightPtr* sppLights)
{
    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    int iJointNum = gMDtObjectGetTypeIndex(iComponentNum);

    CheckForAnimations(iComponentNum);

    m_spNode = CreateNiNode(iComponentNum, ETypeJoint);

    if (m_spNode == NULL)
        return false;

#ifdef SHOW_OBJECT_TYPE_IN_NAME
    if (m_bAnimated)
        sprintf(szName,"AnimNode for Joint %d: ",iJointNum);
    else
        sprintf(szName,"NiNode for Joint %d: ",iJointNum);
#endif

    AddABVNamingConvention(szName, iComponentNum, ETypeJoint);

    // SET THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    // Check for a Negative Scale on the Joint
    float fS[3];
    gMDtObjectGetScale( iComponentNum, &fS[0], &fS[1], &fS[2] );
    
    // Check for negative Scale
    if ((fS[0] < 0.0f) || (fS[1] < 0.0f) || (fS[2] < 0.0f))
    {
        char szBuffer[1024];
        sprintf(szBuffer, 
            "Error:: Gamebryo does not support export of negative scale on"
            "Joints. Joint::%s\n", m_spNode->GetName());

        DtExt_Err(szBuffer);
    }


    // Set the transforms.
    if(!CreateTransformsAndAnimation(iComponentNum))
        return false;

    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);
    CreateMorphTagExtraData(iComponentNum);
    CreateTextKeyExtraData(iComponentNum);

    if (!MakeChildren( iComponentNum, GetLastNode(), pkSelectedObjects, sppLights))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void MyiNode::AttachUserDefinedAttributeDataToNode(int iComponentNum, EType eType)
{
    // The node that is being created is for a shape, a light, or a
    // joint-bone, or something... We want to see if there is any
    // user data assigned to the component, and we'll attach it
    // to the components *** node ***.
    MObject mObj = MObject::kNullObj;
    NiObjectNET *pObject;
    MFnDagNode dgNode;

    int iNum = gMDtObjectGetTypeIndex(iComponentNum);
    
        // Apply any user data on the Shape
    switch(eType)
    {
        case ETypeShape: DtExt_ShapeGetShapeNode(iNum, mObj); break;
        case ETypeLight: DtExt_LightGetShapeNode(iNum, mObj); break;
        case ETypeCamera:DtExt_CameraGetShapeNode(iNum, mObj); break;
        case ETypeJoint: mObj = gJointGetJointNode(iNum); break;
        case ETypeEmitter: DtExt_EmitterGetShapeNode(iNum, mObj); break;
        case ETypeParticles: DtExt_ParticlesGetShapeNode(iNum, mObj); break;
        case ETypeLevelOfDetail:
        default:
            break;
    }

    // Only attach attributes if the mObj is valid
    if(mObj != MObject::kNullObj)
    {
        dgNode.setObject( mObj );
        pObject = (NiObjectNET*)m_spNode;
        AttachUserDefinedAttributes( dgNode, pObject );

        // Clear the mObj for the next Object
        mObj = MObject::kNullObj;
    }


        // Apply any user data on the Transform node as well
    switch(eType)
    {
        case ETypeShape: 
            DtExt_ShapeGetTransform(iNum, mObj); 
            break;
        case ETypeLight: DtExt_LightGetTransform(iNum, mObj); break;
        case ETypeCamera:DtExt_CameraGetTransform(iNum, mObj); break;
        case ETypeParticles: DtExt_ParticlesGetTransform(iNum, mObj); break;
        case ETypeLevelOfDetail: DtExt_LevelOfDetailGetTransform(iNum, mObj); break;
        case ETypeEmitter:      
        default:
            break;;
    }

    // Only attach attributes if the mObj is valid
    if(mObj != MObject::kNullObj)
    {
        dgNode.setObject( mObj );
        pObject = (NiObjectNET*)m_spNode;
        AttachUserDefinedAttributes( dgNode, pObject );
    }

}
//---------------------------------------------------------------------------
NiNodePtr MyiNode::CreateNiNode(int iComponentNum, EType eType)
{
    // Look at the DagNode to determine if there are the correct 
    // Extra User Data fields to control what type of NiNode we create
    MObject mObj;
    MFnDagNode dgNode;

    int iNum = gMDtObjectGetTypeIndex(iComponentNum);
    NiNodePtr spNewNode = NULL;
    
    switch(eType)
    {
        case ETypeShape: DtExt_ShapeGetTransform( iNum, mObj ); break;
        case ETypeLight: DtExt_LightGetTransform( iNum, mObj ); break;
        case ETypeCamera:DtExt_CameraGetTransform(iNum, mObj ); break;
        default:

            // Can't get the MObject so don't check for special user data
            return new NiNode;
    }

    dgNode.setObject( mObj );

    // Determine the correct type of Node to create
    if(!CreateBillboardNode(spNewNode, dgNode))
    {
        if(!CreateSwitchNode(spNewNode, dgNode))
        {
        }
    }

        // Check to see if none of the specialty nodes were created
    if( spNewNode == NULL)
    {
        spNewNode = new NiNode;
    }

    AddZBufferProperties(spNewNode, dgNode);
    AddSgoProperties(spNewNode, dgNode);
    AddWireFrameProperties(spNewNode, dgNode);
    AddShaderProperties(spNewNode, dgNode);
    AddStencilProperties(spNewNode, dgNode);
    AddNoStripifyAttributes(spNewNode, dgNode);

    return spNewNode;
}
//---------------------------------------------------------------------------
bool MyiNode::CreateBillboardNode(NiNodePtr &spNewNode, MFnDagNode& dgNode)
{

    int iBillboardType;
    if(GetExtraAttribute(dgNode, "Ni_BillboardNode", true, iBillboardType))
    {
        NiBillboardNodePtr pTemp = new NiBillboardNode();
        
        switch(iBillboardType)
        {
        case 0:
            pTemp->SetMode(NiBillboardNode::ALWAYS_FACE_CAMERA);
            break;
        case 1:
            pTemp->SetMode(NiBillboardNode::ROTATE_ABOUT_UP);
            break;
        case 2:
            pTemp->SetMode(NiBillboardNode::RIGID_FACE_CAMERA);
            break;
        case 3:
            pTemp->SetMode(NiBillboardNode::ALWAYS_FACE_CENTER);
            break;
        case 4:
            pTemp->SetMode(NiBillboardNode::RIGID_FACE_CENTER);
            break;
        }
        spNewNode = pTemp;
        return true;
    }

    
// *****************************************************************
// OLD METHOD MAINTAINED FOR BACKWARD COMPATABILITY
// *****************************************************************

        // Check for a billboard nodes
    if(CheckForExtraAttribute(dgNode,"Billboard",true) ||
        CheckForExtraAttribute(dgNode,"Ni_Billboard",true))
    {
        NiBillboardNodePtr pTemp = new NiBillboardNode();
        pTemp->SetMode(NiBillboardNode::ALWAYS_FACE_CAMERA);
        spNewNode = pTemp;
        return true;
    }

    if(CheckForExtraAttribute(dgNode,"BillboardUp",true) ||
            CheckForExtraAttribute(dgNode,"Ni_BillboardUp",true))
    {
        NiBillboardNodePtr pTemp = new NiBillboardNode();
        pTemp->SetMode(NiBillboardNode::ROTATE_ABOUT_UP);
        spNewNode = pTemp;
        return true;
    }

    if(CheckForExtraAttribute(dgNode,"BillboardRigid",true) ||
            CheckForExtraAttribute(dgNode,"Ni_BillboardRigid",true))
    {
        NiBillboardNodePtr pTemp = new NiBillboardNode();
        pTemp->SetMode(NiBillboardNode::RIGID_FACE_CAMERA);
        spNewNode = pTemp;
        return true;
    }

// *****************************************************************
// OLD METHOD MAINTAINED FOR BACKWARD COMPATABILITY
// *****************************************************************

    return false;
}
//---------------------------------------------------------------------------
bool MyiNode::CreateSwitchNode(NiNodePtr &spNewNode, MFnDagNode& dgNode)
{
    if(CheckForExtraAttribute(dgNode,"Ni_SwitchNode",true))
    {
        NiSwitchNodePtr pTemp = new NiSwitchNode();

        bool bUpdateAll = false;
        
        GetExtraAttribute(dgNode, "Ni_SwitchUpdateAll", true, bUpdateAll);
        pTemp->UpdateOnlyActiveChild(!bUpdateAll);


        spNewNode = pTemp;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
void MyiNode::AddSwitchNodeProperties(NiNode* pNewNode, int iComponentNum)
{

    // Look at the DagNode to determine if there are the correct 
    // Extra User Data fields to control what type of NiNode we create
    MObject mObj;
    MFnDagNode dgNode;

    int iNum = gMDtObjectGetTypeIndex(iComponentNum);
    
    DtExt_ShapeGetTransform( iNum, mObj );
    dgNode.setObject( mObj );

    // Check for both Switch Nodes and Flt Animation nodes
    if(CheckForExtraAttribute(dgNode,"Ni_SwitchNode", true))
    {

        // Only set the Index if we have children
        int iNumChildren = pNewNode->GetChildCount();
        
        // Only set the Index if we have children
        if( iNumChildren > 0)
        {
            
            // Initialize to the First Child
            ((NiSwitchNode*)pNewNode)->SetIndex(0);

            int iIndex;
            
            // Find out what child does it want to show.
            if(GetExtraAttribute(dgNode, "Ni_SwitchChildIndex", true, iIndex))
            {               
                // Only set in the range of children
                if((iIndex > 0) && (iIndex <= iNumChildren))
                {
                    // The Artist number is 1 based
                    ((NiSwitchNode*)pNewNode)->SetIndex(iIndex-1);
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
void MyiNode::AddZBufferProperties(NiAVObject* pkObject, MFnDagNode& dgNode)
{
            // ***** Check for a Z Buffer Property *****
    int iZBuffer = -1;
    
    GetExtraAttribute(dgNode, "Ni_ZBufferProperty", true, iZBuffer);

    if((iZBuffer == 3) ||
        CheckForExtraAttribute(dgNode,"zMode00",true) ||
       CheckForExtraAttribute(dgNode,"ZBufferTestOffWriteOff",true) ||
       CheckForExtraAttribute(dgNode,"Ni_ZBufferTestOffWriteOff",true))
    {
        // Create a ZBuffer Property for this Node
        NiZBufferPropertyPtr pZBufferProperty = new NiZBufferProperty();

        pZBufferProperty->SetZBufferTest(false);
        pZBufferProperty->SetZBufferWrite(false);
     
        pkObject->AttachProperty(pZBufferProperty);
    }

    if((iZBuffer == 1) ||
        CheckForExtraAttribute(dgNode,"zMode10",true) ||
       CheckForExtraAttribute(dgNode,"ZBufferTestOnWriteOff",true) ||
       CheckForExtraAttribute(dgNode,"Ni_ZBufferTestOnWriteOff",true))
    {
        // Create a ZBuffer Property for this Node
        NiZBufferPropertyPtr pZBufferProperty = new NiZBufferProperty();

        pZBufferProperty->SetZBufferTest(true);
        pZBufferProperty->SetZBufferWrite(false);
     
        pkObject->AttachProperty(pZBufferProperty);
    }

    if((iZBuffer == 2) ||
        CheckForExtraAttribute(dgNode,"zMode01",true) ||
       CheckForExtraAttribute(dgNode,"ZBufferTestOffWriteOn",true) ||
       CheckForExtraAttribute(dgNode,"Ni_ZBufferTestOffWriteOn",true))
    {
        // Create a ZBuffer Property for this Node
        NiZBufferPropertyPtr pZBufferProperty = new NiZBufferProperty();

        pZBufferProperty->SetZBufferTest(false);
        pZBufferProperty->SetZBufferWrite(true);
     
        pkObject->AttachProperty(pZBufferProperty);
    }

    if((iZBuffer == 0) ||
        CheckForExtraAttribute(dgNode,"zMode11",true) ||
       CheckForExtraAttribute(dgNode,"ZBufferTestOnWriteOn",true) ||
       CheckForExtraAttribute(dgNode,"Ni_ZBufferTestOnWriteOn",true))
    {
        // Create a ZBuffer Property for this Node
        NiZBufferPropertyPtr pZBufferProperty = new NiZBufferProperty();

        pZBufferProperty->SetZBufferTest(true);
        pZBufferProperty->SetZBufferWrite(true);
     
        pkObject->AttachProperty(pZBufferProperty);
    }

}
//---------------------------------------------------------------------------
void MyiNode::AddSgoProperties(NiNode* pNewNode, MFnDagNode& dgNode)
{
    // Check for an Attribute for keeping the node from being
    // removed by SgoOptimize
    if(CheckForExtraAttribute(dgNode,"Ni_SgoKeepNode",true) &&
        (pNewNode->GetExtraData("sgoKeep") == NULL))
    {
        NiStringExtraData* pDontCull = new NiStringExtraData("sgoKeep");

        pNewNode->AddExtraData("sgoKeep", pDontCull);
    }
}
//---------------------------------------------------------------------------
void MyiNode::AddWireFrameProperties(NiNode* pNewNode, MFnDagNode& dgNode)
{
    // Check for an Attribute to add a wire frame property
    if(CheckForExtraAttribute(dgNode,"Ni_WireFrame",true))
    {

        bool bValue;
        if(GetExtraAttribute(dgNode, "Ni_WireFrame", true, bValue))
        {

            NiWireframePropertyPtr pWireframeProperty = new NiWireframeProperty();

            pWireframeProperty->SetWireframe(bValue);

            pNewNode->AttachProperty(pWireframeProperty);
        }
        else
        {
                        // Echo to the Output Window
            char szBuffer[512];

            sprintf(szBuffer,"Error Reading the Ni_WireFrame extra attribute on %s      Is it a Boolean?\n", dgNode.fullPathName().asChar());
            DtExt_Err(szBuffer);

        }
    }
}
//---------------------------------------------------------------------------
void MyiNode::AddShaderProperties(NiNode* pNewNode, MFnDagNode& dgNode)
{
    // Check for an Attribute to add a Shading property
    if(CheckForExtraAttribute(dgNode,"Ni_GouraudShading",true) ||
        CheckForExtraAttribute(dgNode,"Ni_FlatShading",true))
    {
        // APPLY THE SHADE PROPERTY
        NiShadePropertyPtr spShadeProperty = new NiShadeProperty;
        if (spShadeProperty == NULL) 
            return;
        
        spShadeProperty->SetSmooth(CheckForExtraAttribute(dgNode,"Ni_GouraudShading",true));

        pNewNode->AttachProperty(spShadeProperty);
    }
}
//---------------------------------------------------------------------------
void MyiNode::AddStencilProperties(NiNode* pkNewNode, MFnDagNode &dgNode)
{
    // Check for an Attribute to add a Double Sided property
    if(CheckForExtraAttribute(dgNode,"Ni_DoubleSidedNode",true) )
    {
        bool bValue;
        if(GetExtraAttribute(dgNode, "Ni_DoubleSidedNode", true, bValue))
        {
            NiStencilPropertyPtr spStencil = new NiStencilProperty;

            if(bValue)
                spStencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);

            pkNewNode->AttachProperty(spStencil);
        }
    }
}
//---------------------------------------------------------------------------
void MyiNode::AddNoStripifyAttributes(NiNode* pkNewNode, MFnDagNode& dgNode)
{
    if(CheckForExtraAttribute(dgNode, "Ni_No_Stripify", true))
    {
        bool bValue;
        if(GetExtraAttribute(dgNode, "Ni_No_Stripify", true, bValue))
        {
            if(bValue)
            {
                NiStringExtraData* pkSData = new NiStringExtraData(
                    "NiNoStripify");
                pkNewNode->AddExtraData("NiNoStripify", 
                    (NiExtraData*)pkSData);       
            }
        }
    }
}
//---------------------------------------------------------------------------
bool MyiNode::HandleComponent(int iComponentNum, EType eType, 
                              NiTList<NiAVObject*>& pkSelectedObjects,
                              NiLightPtr* sppLights)
{
    bool bResult; 

    switch(eType)
    {
        case ETypeEmitter: 
            bResult = HandleParticleSystemEmitter( iComponentNum, pkSelectedObjects, sppLights); 
            break;
        case ETypeParticles: 
            bResult = HandleParticleSystemParticles(iComponentNum, pkSelectedObjects, sppLights); 
            break;
        case ETypeShape: 
            bResult = HandleShape(iComponentNum, pkSelectedObjects, sppLights); 
            break;
        case ETypeLight: 
            bResult = HandleLight(iComponentNum, pkSelectedObjects, sppLights); 
            break;
        case ETypeCamera:
            bResult = HandleCamera(iComponentNum, pkSelectedObjects, sppLights);
            break;
        case ETypeJoint: 
            bResult = HandleJointBone(iComponentNum, pkSelectedObjects, sppLights);
            break;
        case ETypeLevelOfDetail: 
            bResult = HandleLevelOfDetail(iComponentNum, pkSelectedObjects, sppLights); 
            break;
        default: 
            bResult = HandleUnknown(iComponentNum, pkSelectedObjects, sppLights); 
            break;
    }

    if (bResult)
        AttachUserDefinedAttributeDataToNode(iComponentNum, eType);

    return bResult;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleUnknown(int iComponentNum, 
                            NiTList<NiAVObject*>& pkSelectedObjects,
                            NiLightPtr* sppLights)
{
    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";

    m_spNode = CreateNiNode(iComponentNum, ETypeUnknown);

    if (m_spNode == NULL)
        return false;

#ifdef SHOW_OBJECT_TYPE_IN_NAME
    sprintf(szName,"NiNode Unknown Component %d: ",iComponentNum);
#endif

    AddABVNamingConvention(szName, iComponentNum, ETypeUnknown);

    // SET THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    gUserData.SetNode( iComponentNum, m_spNode);

    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);

    if (!MakeChildren( iComponentNum, m_spNode, pkSelectedObjects, sppLights ))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool MyiNode::HandleShape(int iComponentNum, 
                          NiTList<NiAVObject*>& pkSelectedObjects,
                          NiLightPtr* sppLights)
{
    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    int iShapeNum = gMDtObjectGetTypeIndex(iComponentNum);

    // Shape May have a Skeleton... or it may have an Animation.
    // It will not have both since, if it has a skeleton, then
    // the Animation will be applied to the skeleton, not the
    // shape.

        // Determine if shape is animated...
    CheckForAnimations(iComponentNum);

    m_spNode = CreateNiNode(iComponentNum, ETypeShape);

#ifdef SHOW_OBJECT_TYPE_IN_NAME
        if (m_bAnimated)
            sprintf(szName,"AnimNode for Shape %d: ",iShapeNum);
        else
            sprintf(szName,"NiNode for Shape %d: ",iShapeNum);
#endif

    if (m_spNode == NULL)
        return false;

    AddABVNamingConvention(szName, iComponentNum, ETypeShape);

    // ADD IN THE OBJECT NAME
    strcat( szName, gMDtObjectGetName( iComponentNum ) );

    m_spNode->SetName(szName);

    // Set the transforms.
    if(!CreateTransformsAndAnimation(iComponentNum))
        return false;

    // SET SO LOCATORS DON"T GET CULLED DURING OPTIMIZATION
    if((gMDtObjectGetType(iComponentNum) == ETypeShape) &&
        DtShapeIsLocator( gMDtObjectGetTypeIndex(iComponentNum) ) &&
        (m_spNode->GetExtraData("sgoKeep") == NULL))
    {
        NiStringExtraData* pDontCull = new NiStringExtraData("sgoKeep");

        m_spNode->AddExtraData("sgoKeep", pDontCull);
    }

    // If this object is selected add it to the selected list
    if(gMDtObjectIsSelected(iComponentNum))
        pkSelectedObjects.AddTail((NiAVObject*)m_spNode);

    
    ApplyLightInclusionList(iComponentNum, sppLights);
    ApplyTextureEffects(iComponentNum, sppLights);
    CreateMorphTagExtraData(iComponentNum);
    CreateTextKeyExtraData(iComponentNum);


    if (!MakeChildren( iComponentNum, GetLastNode(), pkSelectedObjects, sppLights ))
        return false;

    // Handle adding switch nodes after the children are attached
    AddSwitchNodeProperties(GetLastNode(), iComponentNum);

    return true;
}
//---------------------------------------------------------------------------
MyiNode::MyiNode( int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
    NiLightPtr* sppLights, MyiTextureEffectManager* pkTextureEffectManager,
    MStringArray& akParentLights)
{
    m_pkTransformController = NULL;
    m_bAnimated = false;
    m_bAnyPosAnimations = false;
    m_bAnyRotAnimations = false;

    m_fPivot[0] = 0.0f;
    m_fPivot[1] = 0.0f;
    m_fPivot[2] = 0.0f;

    m_fPivotTranslation[0] = 0.0f;
    m_fPivotTranslation[1] = 0.0f;
    m_fPivotTranslation[2] = 0.0f;

    m_fOrientation[0] = 0.0f;
    m_fOrientation[1] = 0.0f;
    m_fOrientation[2] = 0.0f;

    m_fScalePivot[0] = 0.0f;
    m_fScalePivot[1] = 0.0f;
    m_fScalePivot[2] = 0.0f;

    m_fScalePivotTranslation[0] = 0.0f;
    m_fScalePivotTranslation[1] = 0.0f;
    m_fScalePivotTranslation[2] = 0.0f;

    m_fRotateAxis[0] = 0.0f;
    m_fRotateAxis[1] = 0.0f;
    m_fRotateAxis[2] = 0.0f;

    // Copy over the parent lights
    m_akParentLights = akParentLights;


    m_pkTextureEffectManager = pkTextureEffectManager;


    // Determine iComponent Type
    EType eType = gMDtObjectGetType(iComponentNum);

    if (!HandleComponent(iComponentNum, eType, pkSelectedObjects, sppLights))
        return;

    m_bFail = false;
}
//---------------------------------------------------------------------------
void MyiNode::GetPivot(int iComponentNum)
{
    // There are not pivots on Joints
    if(gMDtObjectGetType(iComponentNum) == ETypeJoint)
        return;

    gMDtObjectGetPivot(iComponentNum, &m_fPivot[0], &m_fPivot[1], 
        &m_fPivot[2]);

    gMDtObjectGetPivotTranslation(iComponentNum, &m_fPivotTranslation[0], 
        &m_fPivotTranslation[1], &m_fPivotTranslation[2]);

    // Modify the Object by the scale
    ModifyTranslationByScale(iComponentNum, m_fPivot);
    ModifyTranslationByScale(iComponentNum, m_fPivotTranslation);

    // Check for the current working units
    if(gExport.m_bUseCurrentWorkingUnits)
    {
        m_fPivot[0] *= gExport.m_fLinearUnitMultiplier;
        m_fPivot[1] *= gExport.m_fLinearUnitMultiplier;
        m_fPivot[2] *= gExport.m_fLinearUnitMultiplier;

        m_fPivotTranslation[0] *= gExport.m_fLinearUnitMultiplier;
        m_fPivotTranslation[1] *= gExport.m_fLinearUnitMultiplier;
        m_fPivotTranslation[2] *= gExport.m_fLinearUnitMultiplier;
    }
}
//---------------------------------------------------------------------------
void MyiNode::GetScalePivot(int iComponentNum)
{
    // There are not pivots on Joints
    if(gMDtObjectGetType(iComponentNum) == ETypeJoint)
        return;

    gMDtObjectGetScalePivot(iComponentNum, &m_fScalePivot[0], 
        &m_fScalePivot[1], &m_fScalePivot[2]);

    gMDtObjectGetScalePivotTranslation(iComponentNum, &m_fScalePivotTranslation[0], 
        &m_fScalePivotTranslation[1], &m_fScalePivotTranslation[2]);


    // Modify the Object by the scale
    ModifyTranslationByScale(iComponentNum, m_fScalePivot);
    ModifyTranslationByScale(iComponentNum, m_fScalePivotTranslation);

    // Check for the current working units
    if(gExport.m_bUseCurrentWorkingUnits)
    {
        m_fScalePivot[0] *= gExport.m_fLinearUnitMultiplier;
        m_fScalePivot[1] *= gExport.m_fLinearUnitMultiplier;
        m_fScalePivot[2] *= gExport.m_fLinearUnitMultiplier;

        m_fScalePivotTranslation[0] *= gExport.m_fLinearUnitMultiplier;
        m_fScalePivotTranslation[1] *= gExport.m_fLinearUnitMultiplier;
        m_fScalePivotTranslation[2] *= gExport.m_fLinearUnitMultiplier;
    }
}
//---------------------------------------------------------------------------
void MyiNode::GetOrientations(int iComponentNum)
{
    if(gMDtObjectGetType(iComponentNum) != ETypeJoint)
        return;

    gMDtObjectGetJointOrientation(iComponentNum, &m_fOrientation[0], 
        &m_fOrientation[1], &m_fOrientation[2]);
//    gMDtObjectGetCombinedOrientation(iComponentNum, &m_fOrientation[0], 
//        &m_fOrientation[1], &m_fOrientation[2]);
}
//---------------------------------------------------------------------------
void MyiNode::GetRotateAxis(int iComponentNum)
{
    gMDtObjectGetRotateAxis(iComponentNum, &m_fRotateAxis[0], 
        &m_fRotateAxis[1], &m_fRotateAxis[2]);
}
//---------------------------------------------------------------------------
void MyiNode::HandlePivots()
{
    if(!AnyPivots())
        return;

    NiNode* pkLastNode = GetLastNode();

    // Apply the Local Pivot
    if(!EquivelentToZero(m_fPivot))
    {
       
        // Compress pivot into the Scale's translate or create a new node
        if(AnyPivots() && !m_bAnyPosAnimations)
        {
            NiPoint3 kTranslate = m_spNode->GetTranslate();
            kTranslate.x += m_fPivot[0];
            kTranslate.y += m_fPivot[1];
            kTranslate.z += m_fPivot[2];
            m_spNode->SetTranslate(kTranslate);

        }

        // Set the -Pivot Translation
        NiPoint3 kTranslate = m_spPivot->GetTranslate();
        kTranslate.x = -m_fPivot[0];
        kTranslate.y = -m_fPivot[1];
        kTranslate.z = -m_fPivot[2];
        m_spPivot->SetTranslate(kTranslate);

    }

    // Apply the World Pivot
    if (!m_bAnyPosAnimations &&
        !EquivelentToZero(m_fPivotTranslation))
    {
        // APPLY the pivot to the base node
        NiPoint3 kTranslate = m_spNode->GetTranslate();
        kTranslate.x += m_fPivotTranslation[0];
        kTranslate.y += m_fPivotTranslation[1];
        kTranslate.z += m_fPivotTranslation[2];
        m_spNode->SetTranslate(kTranslate);
    }

}
//---------------------------------------------------------------------------
void MyiNode::HandleScalePivots(int iComponentNum)
{
    if(!AnyScalePivots())
        return;

    NiNode* pkLastNode = GetLastNode();

    // Apply the Local Pivot
    if(!EquivelentToZero(m_fScalePivot))
    {
        // Apply the Scale Pivot
        NiPoint3 kTranslate = m_spPivot->GetTranslate();
        kTranslate.x += m_fScalePivot[0];
        kTranslate.y += m_fScalePivot[1];
        kTranslate.z += m_fScalePivot[2];
        m_spPivot->SetTranslate(kTranslate);

        // Remove the Scale Pivot

        // Find the Non-Uniform Scale for this Node so we can add
        // it into the Scale Pivot
        float fScale[3];
        
        gMDtObjectGetScale( iComponentNum, &fScale[0], &fScale[1], &fScale[2] );
        // Only add Non Uniform Scale for the inverse scale pivot
        if (Equivelent(fScale[0], fScale[1], fScale[2]))
        {
            fScale[0] = 1.0f;
            fScale[1] = 1.0f;
            fScale[2] = 1.0f;
        }

        NiPoint3 kTransform = m_spScalePivot->GetTranslate();
        kTransform.x -= m_fScalePivot[0] * fScale[0];
        kTransform.y -= m_fScalePivot[1] * fScale[1];
        kTransform.z -= m_fScalePivot[2] * fScale[2];
        m_spScalePivot->SetTranslate(kTransform);
    }


    // Apply the World Scale Pivot
    NiPoint3 kTransform = m_spPivot->GetTranslate();
    kTransform.x += m_fScalePivotTranslation[0];
    kTransform.y += m_fScalePivotTranslation[1];
    kTransform.z += m_fScalePivotTranslation[2];
    m_spPivot->SetTranslate(kTransform);
}
//---------------------------------------------------------------------------
void MyiNode::HandleOrientations()
{
    if(!(AnyOrientations() && m_bAnyRotAnimations))
        return;

    NiMatrix3 rotatex, rotatey, rotatez;
    rotatex.MakeXRotation(-m_fOrientation[0]);
    rotatey.MakeYRotation(-m_fOrientation[1]);
    rotatez.MakeZRotation(-m_fOrientation[2]);
    NiMatrix3 rotate(rotatez*rotatey*rotatex);
    
    m_spJointOrientation->SetRotate(rotate);
    
    m_spJointOrientation->AttachChild(m_spNode);


    // Move translation to the Joint Orientation 
    // *** THIS MUST BE DONE AFTER ALL PIVOTS HAVE BEEN TAKEN CARE OF ***
    m_spJointOrientation->SetTranslate(m_spNode->GetTranslate());
    m_spNode->SetTranslate(NiPoint3::ZERO);

}
//---------------------------------------------------------------------------
int MyiNode::SetRotations(int iComponentNum,NiNode* pkNode, bool bFinal)
{
    int result;

    float fRotate[3];

    if(bFinal)
    {
        result = gMDtObjectGetRotation( iComponentNum, &fRotate[0], &fRotate[1], &fRotate[2]);
    }
    else
    {
        result = gMDtObjectGetRotationWOOrientation( iComponentNum, &fRotate[0], &fRotate[1], &fRotate[2]);
    }

    NiMatrix3 rotatex,rotatey,rotatez;
    rotatex.MakeXRotation(-fRotate[0]);
    rotatey.MakeYRotation(-fRotate[1]);
    rotatez.MakeZRotation(-fRotate[2]);
    NiMatrix3 rotate(rotatez*rotatey*rotatex);

    pkNode->SetRotate(rotate);

    return result;
}
//---------------------------------------------------------------------------
int MyiNode::SetPivots(NiNode *pkNode, float fX, float fY, float fZ)
{
    pkNode->SetTranslate( fX, fY, fZ);
    return true;
}
//---------------------------------------------------------------------------
int MyiNode::SetTranslations(int iComponentNum, NiNode* pkNode, bool bFinal)
{
    int result;

    // Find the Final translation. This is the the translation if nothing is
    // animating and all of the pivots and scales are compressed into one
    // translation
    float fTranslate[3];


    if(bFinal)
    {
        // the Final translation. This is the the translation if nothing is
        // animating and all of the pivots and scales are compressed into one
        // translation
        result = gMDtObjectGetFinalTranslation( iComponentNum, &fTranslate[0], 
                    &fTranslate[1], &fTranslate[2] );
    }
    else
    {
        // This is the translation if something is animating. It is just the
        // Translation values we will need to do the pivoting by hand.
        result = gMDtObjectGetTranslation( iComponentNum, &fTranslate[0], 
                    &fTranslate[1], &fTranslate[2] );
    }
    
   

    // Check for the current working units
    if(gExport.m_bUseCurrentWorkingUnits)
    {
        fTranslate[0] *= gExport.m_fLinearUnitMultiplier;
        fTranslate[1] *= gExport.m_fLinearUnitMultiplier;
        fTranslate[2] *= gExport.m_fLinearUnitMultiplier;
    }

    // Modify the translation by the scale
    ModifyTranslationByScale(iComponentNum, fTranslate);

    pkNode->SetTranslate( fTranslate[0], fTranslate[1], fTranslate[2]);

    return result;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void MyiNode::SetTransforms(int iComponentNum, NiNode* pkNode)
{
    int result = 1;
    result &= SetRotations(iComponentNum, pkNode, true);
    result &= SetTranslations(iComponentNum, pkNode, true);

    // Set the Scale if it is uniform
    float fS[3];
    result &= gMDtObjectGetScale( iComponentNum, &fS[0], &fS[1], &fS[2] );

    MStatus s;
    MObject kMObject;
    gMDtObjectGetTransform(iComponentNum, kMObject);
    MFnTransform kTransform(kMObject, &s);

    if (s != MS::kSuccess)
        return;

    if( Equivelent(fS[0], fS[1], fS[2]) )
    {
        pkNode->SetScale(fS[0]);

        HandleSegmentScaleCompensate(kTransform, pkNode);
    }

    // Check for non-xyz rotations

    if ((kTransform.rotationOrder() != MTransformationMatrix::kXYZ))
    {
        char szBuffer[1024];
        sprintf(szBuffer, 
			"Error:: Object ( %s ) contains invalid rotation order. Gamebryo only "
            "supports XYZ\n", kTransform.fullPathName().asChar());

        DtExt_Err(szBuffer);
    }


    assert(result==1);
}
//---------------------------------------------------------------------------
void MyiNode::HandleSegmentScaleCompensate(MFnTransform& kTransform,
    NiNode* pkNode)
{
    // Check for Segment Scale Compensate on Joints
    MStatus kStatus;
    MPlug kCompensate = kTransform.findPlug("segmentScaleCompensate", &kStatus);
    if (kStatus != MS::kSuccess)
        return;

    MPlug kInverseScaleX = kTransform.findPlug("inverseScaleX", &kStatus);
    if (kStatus != MS::kSuccess)
        return;

    MPlug kInverseScaleY = kTransform.findPlug("inverseScaleY", &kStatus);
    if (kStatus != MS::kSuccess)
        return;

    MPlug kInverseScaleZ = kTransform.findPlug("inverseScaleZ", &kStatus);
    if (kStatus != MS::kSuccess)
        return;

    bool bCompensate = false;

    // Check to see if segment scale compensate is true
    if ((kCompensate.getValue(bCompensate) != MS::kSuccess) || 
        (bCompensate == false))
        return;
    
    // See what the inverse scale is connected to.
    MPlugArray kaDestinationParentConnections;
    MPlugArray kaParentScale;
    MPlug kInverseScale = kTransform.findPlug("inverseScale", &kStatus);
    if (kStatus != MS::kSuccess)
        return;

    kInverseScale.connectedTo(kaParentScale, true, false, &kStatus);
    int iLength = kaParentScale.length();
    if ((kStatus != MS::kSuccess) || (kaParentScale.length() == 0))
        return;

    // Make sure the parent scale isn't animating
    kaParentScale[0].connectedTo(kaDestinationParentConnections, true, false &kStatus);
    if ((kStatus != MS::kSuccess) || (kaDestinationParentConnections.length() != 0))
    {
        DtExt_Err("Error:: Object ( %s ) Segment Scale Compensate"
            " unsupported when the parent scale is animated.\n",
            kTransform.fullPathName().asChar()); 
        return;
    }


    // Read in the scale values
    float fScaleX;
    float fScaleY;
    float fScaleZ;
    if (kInverseScaleX.getValue(fScaleX) != MS::kSuccess)
        return;

    if (kInverseScaleY.getValue(fScaleY) != MS::kSuccess)
        return;

    if (kInverseScaleZ.getValue(fScaleZ) != MS::kSuccess)
        return;

    // Only Compensate for Uniform Scale
    if (!Equivelent(fScaleX, fScaleY, fScaleZ))
    {
        DtExt_Err("Error:: Object ( %s ) Segment Scale Compensate"
            " unsupported when the parent has non-uniform scale.\n",
            kTransform.fullPathName().asChar()); 
    }

    // Apply the inverse scale of the connected object
    pkNode->SetScale( pkNode->GetScale() / fScaleX);
}
//---------------------------------------------------------------------------
void MyiNode::SetInverseTransforms(int iComponentNum, NiNode* pkNode)
{
    int result = 1;
    result &= SetInverseRotations(iComponentNum, pkNode);
    result &= SetInverseTranslations(iComponentNum, pkNode);
    assert(result==1);
}
//---------------------------------------------------------------------------
int MyiNode::SetInverseRotations(int iComponentNum,NiNode* pkNode)
{
    int result;

    float fRotate[3];
    result = gMDtObjectGetRotation( iComponentNum, &fRotate[0], &fRotate[1], &fRotate[2]);
    
    NiMatrix3 rotatex,rotatey,rotatez;
    rotatex.MakeXRotation(fRotate[0]);
    rotatey.MakeYRotation(fRotate[1]);
    rotatez.MakeZRotation(fRotate[2]);
    NiMatrix3 rotate(rotatez*rotatey*rotatex);
    pkNode->SetRotate(rotate);

    return result;
}
//---------------------------------------------------------------------------
int MyiNode::SetInverseTranslations(int iComponentNum,NiNode* pkNode)
{
    int result;

    // Add the Translation Component
    float fTranslate[3];
    result = gMDtObjectGetTranslation( iComponentNum, &fTranslate[0], &fTranslate[1], &fTranslate[2] );

    // Check for the current working units
    if(gExport.m_bUseCurrentWorkingUnits)
    {
        fTranslate[0] *= gExport.m_fLinearUnitMultiplier;
        fTranslate[1] *= gExport.m_fLinearUnitMultiplier;
        fTranslate[2] *= gExport.m_fLinearUnitMultiplier;
    }

    // Modify the translation by the scale
    ModifyTranslationByScale(iComponentNum, fTranslate);

    pkNode->SetTranslate( -fTranslate[0], -fTranslate[1], -fTranslate[2]);

    return result;
}
//---------------------------------------------------------------------------
bool MyiNode::MakeChildren( int iComponentNum, NiNode* pkNode, 
                           NiTList<NiAVObject*>& pkSelectedObjects,
                           NiLightPtr* sppLights)
{
    int iNumChildren;
    int *piChildren;
    
    gMDtObjectGetChildren(iComponentNum,&iNumChildren,&piChildren);

    if (iNumChildren < 1)
        return true;

    for (int i = 0; i < iNumChildren; i++)
    {
        // Note that recursion occurs in the construction
        MyiNode kMyiNode(piChildren[i], pkSelectedObjects, sppLights, 
            m_pkTextureEffectManager, m_akAffectedLights); 

        NiNode *pChild;
        
        if (kMyiNode.Fail())
        {
            delete [] piChildren; piChildren = NULL;
            return true;
        }

        pChild = kMyiNode.GetNode();   
        
        pkNode->AttachChild(pChild);
    }
    delete[] piChildren; piChildren = NULL;

    return true;
}
//---------------------------------------------------------------------------
bool MyiNode::CreateAnimations(int iComponent, NiNodePtr spNode)
{
    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    GetOrientations(iComponent);

    GetPivot(iComponent);
    GetScalePivot(iComponent);
    GetRotateAxis(iComponent);

    // Reset the Translation to be NON final translation
    SetTranslations(iComponent, m_spNode, false);


    // Create the Pivot Node if we need one. 
    // If there is a pivot the scale will be placed there.
    if(!EquivelentToZero(m_fPivot) ||
        AnyScalePivots())
    {
        m_spPivot = new NiNode;
        
        // ADD IN THE OBJECT NAME
        char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
        strcat( szName, gMDtObjectGetName( iComponent ) );
        strcat( szName, "_Pivot");
        m_spPivot->SetName(szName);
        m_spNode->AttachChild(m_spPivot);

        // Move the Scale to the pivot
        m_spPivot->SetScale(m_spNode->GetScale());
        m_spNode->SetScale(1.0f);
    }

    // Create the ScalePivot Nodes
    if(AnyScalePivots())
    {
        m_spScalePivot = new NiNode;
        
        // ADD IN THE OBJECT NAME
        char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
        strcat( szName, gMDtObjectGetName( iComponent ) );
        strcat( szName, "_ScalePivot");
        m_spScalePivot->SetName(szName);
        m_spPivot->AttachChild(m_spScalePivot);
    }

    // Create the Rotate Axis
    if(AnyRotateAxis())
    {
        m_spRotateAxis = new NiNode;
        
        // ADD IN THE OBJECT NAME
        char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
        strcat( szName, gMDtObjectGetName( iComponent ) );
        strcat( szName, "_RotateAxis");
        m_spRotateAxis->SetName(szName);
        m_spNode->AttachChild(m_spRotateAxis);

        // Attach in the pivot if one exists
        if(m_spPivot)
            m_spRotateAxis->AttachChild(m_spPivot);
    }

    if(AnyOrientations() && m_bAnyRotAnimations)
    {
        m_spJointOrientation = new NiNode;

        // ADD IN THE OBJECT NAME
        char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
        strcpy( szName, gMDtObjectGetName( iComponent ) );
        m_spJointOrientation->SetName(szName);

        m_spJointOrientation->AttachChild(m_spNode);

        // The top of this object needs to have the name so we need
        // to rename base node.
        strcpy( szName, gMDtObjectGetName( iComponent ) );
        strcat( szName, "_Base");
        m_spNode->SetName(szName);
    }

    if (m_bAnyRotAnimations)
    {
        // Create a KF Controller if one is not defined yet
        if (m_pkTransformController == NULL)
        {
            // Create the Data
            NiTransformData* pkData = new NiTransformData;

            // Create theInterpolator
            NiTransformInterpolator* pkInterp = new NiTransformInterpolator(pkData);

            // Create the Controller
            m_pkTransformController = new NiTransformController;
            m_pkTransformController->SetInterpolator(pkInterp);

            SetAnimations(m_pkTransformController);
            m_pkTransformController->SetTarget(spNode);
        }

        MyiRotData kRotData(iComponent);

        if (kRotData.Fail())
            return false;

        // Get the Interpolator
        NiTransformInterpolator* pkInterp =(NiTransformInterpolator*)m_pkTransformController->GetInterpolator();

        // Get the Data
        NiTransformData* pkData = pkInterp->GetTransformData();

        // Get the Rotation Key
        NiEulerRotKey *pEulerRot;
        pEulerRot = kRotData.GetRotData();
        assert(pEulerRot);

        // Replace the Rotation Key
        pkData->ReplaceRotAnim(pEulerRot, 1, NiRotKey::EULERKEY);
        m_pkTransformController->ResetTimeExtrema();
    }

    // For now, assume a translation component
    if (m_bAnyPosAnimations)
    {

        MyiPosData kPosData( iComponent );

        if (kPosData.Fail())
            return false;
    
        NiPosKey *pPos;
        int iKeys;
    
        kPosData.GetPosData(pPos, iKeys);


        if (AnyOrientations() && m_bAnyRotAnimations)
        {
            // Create the Data
            NiTransformData* pkData = new NiTransformData();
            pkData->ReplacePosAnim(pPos, iKeys, NiPosKey::BEZKEY);
        
            // Create the Interpolator
            NiTransformInterpolator* pkInterp = new NiTransformInterpolator(pkData);
            pkInterp->Collapse();

            // Create the Controller
            NiTransformController* pkTransformController2 = new NiTransformController;
            pkTransformController2->SetInterpolator(pkInterp);
            pkTransformController2->ResetTimeExtrema();

            SetAnimations(pkTransformController2);
            pkTransformController2->SetTarget(m_spJointOrientation);

            m_spJointOrientation->AttachChild(m_spNode);

            // Clear the Translation on the Base Node
            m_spNode->SetTranslate(NiPoint3::ZERO);

        }
        else
        {

            // Create a KF Controller if one is not defined yet
            if (m_pkTransformController == NULL)
            {
                // Create the Data
                NiTransformData* pkData = new NiTransformData;

                // Create theInterpolator
                NiTransformInterpolator* pkInterp = new NiTransformInterpolator(pkData);

                // Create the Controller
                m_pkTransformController = new NiTransformController;
                m_pkTransformController->SetInterpolator(pkInterp);

                SetAnimations(m_pkTransformController);
                m_pkTransformController->SetTarget(spNode);
            }


            // Get the Interpolator
            NiTransformInterpolator* pkInterp =(NiTransformInterpolator*)m_pkTransformController->GetInterpolator();

            // Get the Data
            NiTransformData* pkData = pkInterp->GetTransformData();

            // Add in the position keys.
            pkData->ReplacePosAnim(pPos, iKeys, NiPosKey::BEZKEY);
            m_pkTransformController->ResetTimeExtrema();

        }

    }


    // Animate Scale
    if(m_bAnyScaleAnimations)
    {
        MyiScaleData kScaleData(iComponent);
        if(kScaleData.GetNumKeys() > 0)
        {
            NiBezFloatKey *pScale;
            int iKeys;

                // Check to see if there are rotation pivots
            if(!EquivelentToZero(m_fPivot) || AnyScalePivots())
            {
                // Get the Scale Data
                kScaleData.GetScaleData(pScale, iKeys);

                // Create the Data
                NiTransformData* pkData = new NiTransformData;
                pkData->ReplaceScaleAnim(pScale, iKeys, NiFloatKey::BEZKEY);

                // Create theInterpolator
                NiTransformInterpolator* pkInterp = new NiTransformInterpolator(pkData);
                pkInterp->Collapse();

                // Create the Controller
                NiTransformController* pkTransformController2 = new NiTransformController;
                pkTransformController2->SetInterpolator(pkInterp);
                pkTransformController2->ResetTimeExtrema();

                SetAnimations(pkTransformController2);
                pkTransformController2->SetTarget(m_spPivot);
            }
            else
            {
                // JUST ADD THE SCALE ANIMATION TO THE BASE NODE
                // BECAUSE THER ARE NO SCALE OR ROTATION PIVOTS
                
                // Create a KF Controller if one is not defined yet
                if (m_pkTransformController == NULL)
                {
                    // Create the Data
                    NiTransformData* pkData = new NiTransformData;

                    // Create theInterpolator
                    NiTransformInterpolator* pkInterp = new NiTransformInterpolator(pkData);

                    // Create the Controller
                    m_pkTransformController = new NiTransformController;
                    m_pkTransformController->SetInterpolator(pkInterp);

                    SetAnimations(m_pkTransformController);
                    m_pkTransformController->SetTarget(spNode);
                }
                
                kScaleData.GetScaleData(pScale, iKeys);

                // Get the Interpolator
                NiTransformInterpolator* pkInterp =(NiTransformInterpolator*)m_pkTransformController->GetInterpolator();

                // Get the Data
                NiTransformData* pkData = pkInterp->GetTransformData();

                // Add in the position keys.
                pkData->ReplaceScaleAnim(pScale, iKeys, NiFloatKey::BEZKEY);
                m_pkTransformController->ResetTimeExtrema();
            }
        }
    }

    // Collapse the transform interpolator if there is any animation
    if (m_pkTransformController)
    {
        // Get the Interpolator
        NiTransformInterpolator* pkInterp =(NiTransformInterpolator*)m_pkTransformController->GetInterpolator();

        // Collapse and Reset the Extrema
        pkInterp->Collapse();
        m_pkTransformController->ResetTimeExtrema();
    }

    // Animate Visibility
    MyiVisibleData kVisibleData(iComponent);
    if(kVisibleData.GetNumKeys() > 0)
    {
        
        // Create the Data
        NiBoolData* pkData = new NiBoolData();
        pkData->ReplaceAnim(kVisibleData.GetKeys(), kVisibleData.GetNumKeys(),
            NiAnimationKey::STEPKEY);

        // Create the Interpolator
        NiBoolInterpolator* pkInterp = new NiBoolInterpolator(pkData);
        pkInterp->Collapse();

        // Create the Controller
        NiVisController* pkVisController = new NiVisController;
        pkVisController->SetInterpolator(pkInterp);
        pkVisController->ResetTimeExtrema();

        pkVisController->SetTarget(spNode);
        SetAnimations(pkVisController);
    }
    return true;
}
//---------------------------------------------------------------------------
void SetAnimations(NiTimeController* pkCtrl)
{
    // This function sets up the playback settings for the NiTimeController.
    // Currently these are set based on Maya global playback settings.
    
    pkCtrl->SetAnimType(NiTransformController::APP_TIME);
    
    // Set frequency
    float fPlaybackTime = (float)gAnimControlGetPlayBackSpeed();
    // Check for a zero playback frame rate.
    if( fPlaybackTime == 0.0f )
    {
        // Echo to the Output Window
        // DtExt_Err("Animation Export Error: \n\tFor animation the Playback Speed is set to 0.0 ( free ). \n\tThis is currently not supported.\n");
        
        // no error, just set frequency to 1
        fPlaybackTime = 1.0f;
    }

    pkCtrl->SetFrequency(fPlaybackTime);
    
    //      0=kPlaybackOnce 
    //      1=kPlaybackLoop 
    //      2=kPlaybackOscillate => We'll just make this Reverse...  
    int iMode = gAnimControlGetPlayBackMode();
    if      (iMode == 0) pkCtrl->SetCycleType(NiTransformController::CLAMP);
    else if (iMode == 2) pkCtrl->SetCycleType(NiTransformController::REVERSE);
    else pkCtrl->SetCycleType(NiTransformController::LOOP);

    // Explicit SetBeginKeyTime and SetEndKeyTime calls
    // are not necessary, since ResetKeyTimeExtrema is called when
    // the keyframe data is called.

#if 0
    // Determine fStartTime and fEndTime
    // This time is in units of 24FPS
    //      (see the gAnimControl functions)
    float fStartTime    = (float)gAnimControlGetMinTime();
    float fEndTime  = (float)gAnimControlGetMaxTime();

    pkCtrl->SetBeginKeyTime(fStartTime);
    pkCtrl->SetEndKeyTime(fEndTime);
#endif

}
//---------------------------------------------------------------------------
void MyiNode::ApplyLightInclusionList(int iComponent, NiLightPtr* sppLights)
{
//lightlink -q -object group1 -shp false -h false -sets false
//DtLightFindByTransformName


    // Find the light list for this object
    MStatus s;
    MObject Transform;
    gMDtObjectGetTransform(iComponent, Transform);

    MFnDagNode dgNode;

    s = dgNode.setObject(Transform);

    // Create the command to get our Attribute
    MString command = MString("lightlink -q -object ") + dgNode.fullPathName(&s) + 
        MString(" -shp false -h false -sets false;");


    s = MGlobal::executeCommand(command, m_akAffectedLights);

    if(s != MS::kSuccess)
        return;

    MStringArray akLightList = m_akAffectedLights;

    // Remove the parent lights from the child lights
    for(unsigned int uiParentLight = 0; uiParentLight < m_akParentLights.length(); uiParentLight++)
    {
        for(unsigned int uiChildLight = 0; uiChildLight < akLightList.length(); uiChildLight++)
        {
            if(m_akParentLights[uiParentLight] == akLightList[uiChildLight])
            {
                akLightList.remove(uiChildLight);
                break;
            }
        }
    }


    // Loop through all the lights applied to this object
    for(unsigned int uiLoop = 0; uiLoop < akLightList.length(); uiLoop++)
    {
        int iLightID = DtLightFindByTransformName(akLightList[uiLoop]);
        
        // It is possible that during an export selected
        // the light will not be included
        if(iLightID >= 0)
        {
            sppLights[iLightID]->AttachAffectedNode(m_spNode);
        }
    }
}
//---------------------------------------------------------------------------
void MyiNode::ApplyTextureEffects(int iComponent, NiLightPtr* sppLights)
{
//lightlink -q -object group1 -shp false -h false -sets false
//DtLightFindByTransformName

    MStringArray akLightList = m_akAffectedLights;

    // Remove the parent lights from the child lights
    for(unsigned int uiParentLight = 0; uiParentLight < m_akParentLights.length(); uiParentLight++)
    {
        for(unsigned int uiChildLight = 0; uiChildLight < akLightList.length(); uiChildLight++)
        {
            if(m_akParentLights[uiParentLight] == akLightList[uiChildLight])
            {
                akLightList.remove(uiChildLight);
                break;
            }
        }
    }

    // Loop through all the lights applied to this object
    for(unsigned int uiLoop = 0; uiLoop < akLightList.length(); uiLoop++)
    {
        int iLightID = DtLightFindByTransformName(akLightList[uiLoop]);
        
        // It is possible that during an export selected
        // the light will not be included
        if(iLightID >= 0)
        {
            NiTextureEffect *pkTextureEffect = m_pkTextureEffectManager->GetTextureEffect(iLightID);
            
            // Check to see if this light is actually a Texture Effect
            if(pkTextureEffect != NULL)
            {
                // Attach This Node to the Texture Effect
                pkTextureEffect->AttachAffectedNode(m_spNode);
            }
        }
    }
}
//---------------------------------------------------------------------------
void MyiNode::CheckForAnimations(int iComponentNum)
{
    // Determine if Light is animated...
    bool abPosAnimated[3], abRotAnimated[3], abScaleAnimated[3];

    m_bAnimated = gAnimDataIsObjectAnimated(iComponentNum, abPosAnimated, 
        abRotAnimated, abScaleAnimated, &m_bVisibleAnimation);

    m_bAnyPosAnimations = abPosAnimated[0] || abPosAnimated[1] || abPosAnimated[2];
    m_bAnyRotAnimations = abRotAnimated[0] || abRotAnimated[1] || abRotAnimated[2];
    m_bAnyScaleAnimations = abScaleAnimated[0] || abScaleAnimated[1] || abScaleAnimated[2];
}
//---------------------------------------------------------------------------
void MyiNode::HandleRotateAxis()
{
    if(!AnyRotateAxis())
        return;

    // Build the rotation Matrix and apply to the pivot node
    NiMatrix3 rotatex, rotatey, rotatez;
    rotatex.MakeXRotation(-m_fRotateAxis[0]);
    rotatey.MakeYRotation(-m_fRotateAxis[1]);
    rotatez.MakeZRotation(-m_fRotateAxis[2]);
    NiMatrix3 rotateOrient(rotatez*rotatey*rotatex);
    m_spRotateAxis->SetRotate(rotateOrient);
}
//---------------------------------------------------------------------------
NiNode* MyiNode::GetLastNode()
{
    if(m_spScalePivot)
        return m_spScalePivot;

    if(m_spPivot)
        return m_spPivot;

    if(m_spRotateAxis)
        return m_spRotateAxis;
   
    return m_spNode;
}
//---------------------------------------------------------------------------
void MyiNode::CreateMorphTagExtraData(int iComponentNum)
{
    MObject Object;
    if( gMDtObjectGetTransform(iComponentNum, Object) == 0)
        return;


    MFnDagNode dgNode;
    dgNode.setObject(Object);


        // Check for a Sequence
    if(!CheckForExtraAttribute(dgNode, "Ni_MorphTag", true))
        return;

    MStatus stat;
    MString sFullPathName = dgNode.fullPathName(&stat);

    assert(stat == MS::kSuccess);

    // Collect the Number of MorphTags
    MString sCommand = "getAttr -s " + sFullPathName + ".Ni_MorphTag";

    int iTotalMorphTags;
    stat = MGlobal::executeCommand(sCommand, iTotalMorphTags);
    assert(stat == MS::kSuccess);

    int iNumMorphTags = 0;

    int iValue;
    double dValue;
    
    int iLoop;
    for(iLoop = 0; iLoop < iTotalMorphTags; iLoop++)
    {
        bool bValid = false;;
        MString sValue;

        sCommand = "getAttr " + sFullPathName + ".Ni_MorphTag[" + iLoop + "].Ni_MorphTag_Valid"; 
        stat = MGlobal::executeCommand(sCommand, iValue);
        assert(stat == MS::kSuccess);

        // Incroment the Number of MorphTags if we found a valid one
        if(iValue == 1)
            iNumMorphTags++;
    }

    if(iNumMorphTags == 0)
        return;


    // Allocate the New Sequence Info
    NiTextKey* pkTextKeys = new NiTextKey[iNumMorphTags];
    int iCurrentMorphTag = 0;

    for(iLoop = 0; iLoop < iTotalMorphTags; iLoop++)
    {
        sCommand = "getAttr " + sFullPathName + ".Ni_MorphTag[" + iLoop + "].Ni_MorphTag_Valid"; 
        stat = MGlobal::executeCommand(sCommand, iValue);
        assert(stat == MS::kSuccess);

        // Incroment the Number of MorphTags if we found a valid one
        if(iValue == 1)
        {
            // Load the Sequence Name
            MString sNameBuffer;
            char* pcTagName;

            sCommand = "getAttr " + sFullPathName + ".Ni_MorphTag[" + iLoop + "].Ni_MorphTag_Name"; 

            stat = MGlobal::executeCommand(sCommand, sNameBuffer);
            assert(stat == MS::kSuccess);

            pcTagName = new char[sNameBuffer.length() + strlen("morph:") + 1];

            strcpy(pcTagName, "morph:");
            strcat(pcTagName, sNameBuffer.asChar());

            pkTextKeys[iCurrentMorphTag].SetText( pcTagName );

            // Load the Sequence StartTime
            sCommand = "getAttr " + sFullPathName + ".Ni_MorphTag[" + iLoop + "].Ni_MorphTag_Time"; 

            stat = MGlobal::executeCommand(sCommand, dValue);
            assert(stat == MS::kSuccess);

            pkTextKeys[iCurrentMorphTag].SetTime((float)dValue);

            // Incroment the current Morph Tag.
            iCurrentMorphTag++;
        }
    }

    NiTextKeyExtraData* pkExtraMorphTextKeys = new NiTextKeyExtraData(pkTextKeys, iNumMorphTags);
    m_spNode->AddExtraData("Morph Tags", pkExtraMorphTextKeys );
}
//---------------------------------------------------------------------------
void MyiNode::CreateTextKeyExtraData(int iComponentNum)
{
    MObject Object;
    if( gMDtObjectGetTransform(iComponentNum, Object) == 0)
        return;


    MFnDagNode dgNode;
    dgNode.setObject(Object);


        // Check for a Sequence
    if(!CheckForExtraAttribute(dgNode, "Ni_TextKey", true))
        return;

    MStatus stat;
    MString sFullPathName = dgNode.fullPathName(&stat);

    assert(stat == MS::kSuccess);

    // Collect the Number of TextKeys
    MString sCommand = "getAttr -s " + sFullPathName + ".Ni_TextKey";

    int iTotalTextKeys;
    stat = MGlobal::executeCommand(sCommand, iTotalTextKeys);
    assert(stat == MS::kSuccess);

    int iNumTextKeys = 0;

    int iValue;
    double dValue;

    int iLoop;
    for(iLoop = 0; iLoop < iTotalTextKeys; iLoop++)
    {
        bool bValid = false;;
        MString sValue;

        sCommand = "getAttr " + sFullPathName + ".Ni_TextKey[" + iLoop + "].Ni_TextKey_Valid"; 
        stat = MGlobal::executeCommand(sCommand, iValue);
        assert(stat == MS::kSuccess);

        // Incroment the Number of TextKeys if we found a valid one
        if(iValue == 1)
            iNumTextKeys++;
    }

    if(iNumTextKeys == 0)
        return;

    // Allocate the New Text Keys Info
    NiTextKey* pkTextKeys = new NiTextKey[iNumTextKeys];
    int iCurrentTextKey = 0;

    for(iLoop = 0; iLoop < iTotalTextKeys; iLoop++)
    {
        sCommand = "getAttr " + sFullPathName + ".Ni_TextKey[" + iLoop + "].Ni_TextKey_Valid"; 
        stat = MGlobal::executeCommand(sCommand, iValue);
        assert(stat == MS::kSuccess);

        // Incroment the Number of TextKeys if we found a valid one
        if(iValue == 1)
        {
            // Load the Sequence Name
            MString sNameBuffer;
            char* pcTagName;

            sCommand = "getAttr " + sFullPathName + ".Ni_TextKey[" + iLoop + "].Ni_TextKey_Name"; 

            stat = MGlobal::executeCommand(sCommand, sNameBuffer);
            assert(stat == MS::kSuccess);

            pcTagName = new char[sNameBuffer.length()+ 1];

            strcpy(pcTagName, sNameBuffer.asChar());

            pkTextKeys[iCurrentTextKey].SetText( pcTagName );

            // Load the Sequence StartTime
            sCommand = "getAttr " + sFullPathName + ".Ni_TextKey[" + iLoop + "].Ni_TextKey_Time"; 

            stat = MGlobal::executeCommand(sCommand, dValue);
            assert(stat == MS::kSuccess);

            pkTextKeys[iCurrentTextKey].SetTime((float)dValue);

            // Incroment the current Morph Tag.
            iCurrentTextKey++;
        }
    }

    NiTextKeyExtraData* pkExtraTextKeys = new NiTextKeyExtraData(pkTextKeys, iNumTextKeys);
    m_spNode->AddExtraData("Text Keys", pkExtraTextKeys );
}
//---------------------------------------------------------------------------
void MyiNode::AddABVNamingConvention(char* pcName, int iComponentNum, EType eType)
{
    // Look at the DagNode to determine if there are the correct 
    // Extra User Data fields to control what type of NiNode we create
    MObject mObj;
    MFnDagNode dgNode;

    int iNum = gMDtObjectGetTypeIndex(iComponentNum);
    NiNodePtr spNewNode = NULL;
    
    switch(eType)
    {
        case ETypeShape: DtExt_ShapeGetTransform( iNum, mObj ); break;
        case ETypeLight: DtExt_LightGetTransform( iNum, mObj ); break;
        case ETypeCamera:DtExt_CameraGetTransform(iNum, mObj ); break;
        default:

            // Can't get the MObject so don't check for special user data
            return;
    }

    dgNode.setObject( mObj );

    bool bEnableABV;
    int iPropogate;
    int iShape;
    int iAttach;

    // Check for Old Style Collision Data
    if( GetExtraAttribute(dgNode, "Ni_EnableAlternateBoundingVolumes", true, bEnableABV) &&
        GetExtraAttribute(dgNode, "Ni_ABVPropogateMode", true, iPropogate) &&
        GetExtraAttribute(dgNode, "Ni_ABVShape", true, iShape) &&
        GetExtraAttribute(dgNode, "Ni_ABVAttachType", true, iAttach))
    {
        char szBuffer[1024];
        sprintf(szBuffer,"Error:: Object ( %s ) contains Old Style ABV information. It will be Ignored\n", pcName);
        DtExt_Err(szBuffer);
    }


    // Check for the New Collision Data
    if( GetExtraAttribute(dgNode, "Ni_EnableABVCollisionData", true, bEnableABV) &&
        GetExtraAttribute(dgNode, "Ni_ABV_Propogate", true, iPropogate) &&
        GetExtraAttribute(dgNode, "Ni_ABV_CollisionShape", true, iShape))
    {
        if (bEnableABV)
        {
            strcat(pcName, "NDLCD ");

            // Handle the Shape
            switch(iShape)
            {
            case 0:
                strcat(pcName, "C");
                break;
            case 1:
                strcat(pcName, "S");
                break;
            case 2:
                strcat(pcName, "H");
                break;
            case 3:
                strcat(pcName, "B");
                break;
            case 4:
                strcat(pcName, "U");
                break;
            case 5:
                strcat(pcName, "T");
                break;
            case 6:
                strcat(pcName, "O");
                break;
            case 7:
                strcat(pcName, "N");
                break;
            case 8:
                strcat(pcName, "W");
                break;
            default:
                assert(false);
            }


            // Handle the Propogation
            switch(iPropogate)
            {
            case 0:
                strcat(pcName, "S");
                break;
            case 1:
                strcat(pcName, "F");
                break;
            case 2:
                strcat(pcName, "A");
                break;
            case 3:
                strcat(pcName, "N");
                break;
            default:
                assert(false);
            }

            // Add in an additional space
            strcat(pcName, " ");
        }
    }
}
//---------------------------------------------------------------------------
bool MyiNode::Equivelent(float fValue1, float fValue2, float fValue3)
{
    // Check to see if these three values are equivelent
    float fEpsilon = fValue1 * 0.001f;
    
    return( NiOptimize::CloseTo(fValue1, fValue2, fEpsilon) &&
            NiOptimize::CloseTo(fValue1, fValue3, fEpsilon) );

}
//---------------------------------------------------------------------------
bool MyiNode::Equivelent(float* pfValue)
{
    return Equivelent(pfValue[0], pfValue[1], pfValue[2]);
}
//---------------------------------------------------------------------------
bool MyiNode::EquivelentToZero(float fValue1, float fValue2, float fValue3)
{
    float fEpsilon[3];
    fEpsilon[0] = fValue1 * 0.001f;
    fEpsilon[1] = fValue2 * 0.001f;
    fEpsilon[2] = fValue3 * 0.001f;

    return( NiOptimize::CloseTo(fValue1, 0.0f, fEpsilon[0]) &&
            NiOptimize::CloseTo(fValue2, 0.0f, fEpsilon[1]) &&
            NiOptimize::CloseTo(fValue3, 0.0f, fEpsilon[2]));
}
//---------------------------------------------------------------------------
bool MyiNode::EquivelentToZero(float* pfValue)
{
    return EquivelentToZero(pfValue[0], pfValue[1], pfValue[2]);
}
//---------------------------------------------------------------------------
void MyiNode::ModifyTranslationByScale(int iComponentNum, float* pfTranslate)
{
    int iParent = gMDtObjectGetParentID( iComponentNum );
    if (iParent == -1)
        return;

    // This shape has a parent.. we will modify translations to compensate for
    // all the (possibly non-uniform) scaling.
    float fScale[3];
    fScale[0] = fScale[1] = fScale[2] = 1.0f;
    gMDtObjectGetFinalNonAnimatingNotUniformScale( iComponentNum, &fScale[0], 
        &fScale[1], &fScale[2] );
    
    
    // Remove the current NOT animated Scale
    if(!gMDtObjectGetAnimatedScale(iComponentNum))
    {
        float fS[3];
        
        gMDtObjectGetScale( iComponentNum, &fS[0], &fS[1], &fS[2] );
        
        // Only Remove Non Uniform Scale for NonUniformScale
        if (!Equivelent(fS[0], fS[1], fS[2]))
        {
            if (fS[0] != 0) fScale[0] /= fS[0];
            if (fS[1] != 0) fScale[1] /= fS[1];
            if (fS[2] != 0) fScale[2] /= fS[2];
        }
    }

    // Modify the translate by the scale
    pfTranslate[0] *= fScale[0];
    pfTranslate[1] *= fScale[1];
    pfTranslate[2] *= fScale[2];
}
//---------------------------------------------------------------------------
bool MyiNode::CreateTransformsAndAnimation(int iComponentNum)
{
    // Set the transforms.
    SetTransforms(iComponentNum, m_spNode);

    // Set the AppCulled Flag for this node
    m_spNode->SetAppCulled(!gMDtObjectIsVisible(iComponentNum));

    if (m_bAnimated)
    {
        if (!CreateAnimations(iComponentNum, m_spNode))
            return false;

        HandleRotateAxis();
        HandlePivots();
        HandleScalePivots(iComponentNum);

        //*** This must happen after any pivots ***
        HandleOrientations();
    }
    gUserData.SetNode( iComponentNum, GetLastNode());

    return true;
}

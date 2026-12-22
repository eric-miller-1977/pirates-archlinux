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

// MyImmerse.cpp
// =============
//      Contains the MyImmerse API including direct Exporting facilities

// Precompiled Headers
#include "MayaPluginPCH.h"

//---------------------------------------------------------------------------
MyImmerse::MyImmerse()
{
    NiImageConverter::SetImageConverter(NiDevImageQuantizer::Create());
    NiTexture::SetMipmapByDefault(true); 


    m_spScene = NULL;
    m_sppLights = NULL;

    assert(m_spScene == NULL);
    m_spScene = new NiNode;

    m_uiLights = 0;
    m_bExportingCharacter = false;


    // Create Texture Manager.
    MyiTextureManager::Create();
    if (MyiTextureManager::GetTextureManager()->Fail())
    {
        printf("MakeComponents FAILED Creating TextureManager\n");
        return;
    }

        // Create the Texture Effect Manager
    m_pkTextureEffectManager = new MyiTextureEffectManager();
    if (m_pkTextureEffectManager->Fail())
    {
        printf("MakeComponents FAILED Creating Texture Effect\n");
        return;
    }

    if (!MakeLights())
        return;

    m_bFail = false;

    CreateDefaultViewerScripts();
}
//---------------------------------------------------------------------------
MyImmerse::~MyImmerse( void )
{

    if (m_spScene)
        m_spScene = 0;


    if (m_sppLights)    
        delete [] m_sppLights;
    m_sppLights = NULL;

    // Empty the selected list Selected list just 
    // points back to the scene graph so don't delete the Items
    m_pkSelectedObjects.RemoveAll();

    // Delete all of the Old Particle systems and remove them from the list
    while (!m_pkOldParticleSystems.IsEmpty())
    {
        delete m_pkOldParticleSystems.RemoveHead();
    }

    // Delete all of the Particle systems and remove them from the list
    while (!m_pkParticleSystems.IsEmpty())
    {
        delete m_pkParticleSystems.RemoveHead();
    }

    // Delete Any Texture Effects
    if(m_pkTextureEffectManager)
        delete m_pkTextureEffectManager;
    m_pkTextureEffectManager = NULL;

    // Shut Down the Texture Manager
    MyiTextureManager::Destroy();

    // Reset the User Data
    gUserData.Reset();
}
//---------------------------------------------------------------------------
bool MyImmerse::MakeLights( void )
{
    int i, iLights;
    NiLight* pkLight;

    DtLightGetCount( &iLights );

    if (iLights > 0)
    {
        // m_uiLights = iLights + 1; // add one for the ambient light
        m_uiLights = iLights;        // Temporarly remove space for ambient light

        // Allocate holding area for Lights
        m_sppLights = new NiLightPtr[m_uiLights];
        if (m_sppLights == NULL)
            return false;
        
        for (i = 0; i < iLights; i++)
        {
            MyiLight kMyiLight( i );
            
            if (kMyiLight.Fail())
            {
                return false;
            }

            pkLight = kMyiLight.GetLight();

            m_sppLights[i] = pkLight;
        }
    }
    else
    {
        //m_uiLights = 2; // 1 for the default light, 1 for the ambient light
        m_uiLights = 1;   // Temporaryly remove 1 for the ambient light

        // Allocate holding area for Lights
        m_sppLights = new NiLightPtr[m_uiLights];
        if (m_sppLights == NULL)
            return false;

        // default constructor creates default light
        MyiLight kMyiLight;
        
        if (kMyiLight.Fail())
        {
            return false;
        }
        
        pkLight = kMyiLight.GetLight();

        // Add a default light to the scene
        pkLight->AttachAffectedNode(m_spScene);

        m_sppLights[0] = pkLight;
    }

    //*NoAmbient*/    kMyiLight ambientLight; 
    //*NoAmbient*/    if (ambientLight.Fail())
    //*NoAmbient*/        return false;

    //*NoAmbient*/    pkLight = ambientLight.GetLight();
    //*NoAmbient*/    pkLight->AttachIlluminatedNode(m_spScene);
    //*NoAmbient*/    m_sppLights[m_uiLights - 1] = pkLight;

    return true;
}
//---------------------------------------------------------------------------
bool MyImmerse::AttachLight( int iComponent )
{
    // Lights have already been created - we just need
    // to attach them...

    // Get light index from component.
    int iLight = gMDtObjectGetTypeIndex(iComponent);

    NiNode* pkNode = gUserData.GetNode(iComponent);
    if (pkNode == NULL)
    {
        assert(pkNode);
        printf("***WARNING*** Found Light with no Data\n");
        return true;
    }

    // Could be A Texturing Effect or a light
    NiTextureEffect* pkTextureEffect = m_pkTextureEffectManager->GetTextureEffect(iLight);
    if(pkTextureEffect != NULL)
    {
        // Attach the Texture Effect
        pkNode->AttachChild(pkTextureEffect);
    }
    else
    {
        // Attach The Light
        pkNode->AttachChild(m_sppLights[iLight]);
    }

    return true;
}
//---------------------------------------------------------------------------
bool MyImmerse::AttachParticleSystemEmitter( int iComponent, 
        MyiMaterialManager* pkMaterialManager, 
        MyiTextureManager* pkTextureManager )
{
    // Lights have already been created - we just need
    // to attach them...

    // Get Particle System Index from component.
    int iEmitterID = gMDtObjectGetTypeIndex(iComponent);
    
    NiNode* pkNode = gUserData.GetNode(iComponent);
    if (pkNode == NULL)
    {
        assert(pkNode);
        printf("***WARNING*** Emitter with no Data\n");
        return true;
    }
    
    // Check for using the old particle systems. This is for conversion from
    // Gamebryo 1.0.1 to 1.1 where the particle system has been rearchatected.
    // The New Particle system only constructs with the particles
    if (gExport.m_bUseOldParticleSystems)
    {
        // Search the list to see if the ParticleSystem has already been created
        NiTListIterator kCurrent = m_pkOldParticleSystems.GetHeadPos();
        while((kCurrent != NULL) &&
            (m_pkOldParticleSystems.Get(kCurrent)->GetParticleSystemEmitterID() != 
            iEmitterID))
        {
            kCurrent = m_pkOldParticleSystems.GetNextPos(kCurrent);
        }
        
        MyiOldParticleSystem* pkNewPSystem = NULL;
        
        if(kCurrent == NULL)
        {
            // CREATE THE NEW PARTICLE SYSTEM
            pkNewPSystem = new MyiOldParticleSystem(iEmitterID, -1, 
                pkMaterialManager, pkTextureManager);
            
            if(!pkNewPSystem->Fail())
                m_pkOldParticleSystems.AddTail(pkNewPSystem);
        }
        else
            pkNewPSystem = m_pkOldParticleSystems.Get(kCurrent);
        
        
        if(!pkNewPSystem->Fail())
            pkNewPSystem->GetParticleSystemController()->SetEmitter(pkNode);
    }

    return true;
}
//---------------------------------------------------------------------------
bool MyImmerse::AttachParticleSystemParticles( int iComponent,
    MyiMaterialManager* pkMaterialManager, 
    MyiTextureManager *pkTextureManager )
{
    // Lights have already been created - we just need
    // to attach them...

    // Get Particle System Index from component.
    int iParticles = gMDtObjectGetTypeIndex(iComponent);

    NiNode* pkNode = gUserData.GetNode(iComponent);
    if (pkNode == NULL)
    {
        assert(pkNode);
        printf("***WARNING*** Found Particle System with no Data\n");
        return true;
    }

    // Check for using the old particle systems. This is for conversion from
    // Gamebryo 1.0.1 to 1.1 where the particle system has been rearchatected.
    if (gExport.m_bUseOldParticleSystems)
    {
        // Search the list to see if the ParticleSystem has already been created
        NiTListIterator kCurrent = m_pkOldParticleSystems.GetHeadPos();
        while((kCurrent != NULL) &&
            (m_pkOldParticleSystems.Get(kCurrent)->GetParticleSystemParticlesID() != 
            iParticles))
        {
            kCurrent = m_pkOldParticleSystems.GetNextPos(kCurrent);
        }
        
        MyiOldParticleSystem* pkNewPSystem = NULL;
        
        if(kCurrent == NULL)
        {
            // CREATE THE NEW PARTICLE SYSTEM
            pkNewPSystem = new MyiOldParticleSystem(-1, iParticles, 
                pkMaterialManager, pkTextureManager);
            
            if(!pkNewPSystem->Fail())
                m_pkOldParticleSystems.AddTail(pkNewPSystem);
        }
        else
            pkNewPSystem = m_pkOldParticleSystems.Get(kCurrent);
        
        
        if(!pkNewPSystem->Fail())
            pkNode->AttachChild((NiAVObject*)pkNewPSystem->GetParticles());
    }
    else
    {
        MyiParticleSystem* pkNewPSystem = new MyiParticleSystem(iParticles,
            pkMaterialManager, pkTextureManager);

        pkNode->AttachChild((NiAVObject*)pkNewPSystem->GetParticleSystem());

        m_pkParticleSystems.AddTail(pkNewPSystem);
    }


    return true;
}
//---------------------------------------------------------------------------
bool MyImmerse::MakeNodes(void)
{
    // PSEUDO-CODE

    // iChild = 0;
    // For i = 0 to number of Components
    // {
    //      level = models level
    //      if (level == 0)
    //      {
    //          pChild = (Construct NiNode in some fashion)
    //          m_spScene->SetAt( iChild++, pChild );
    //      }
    // }

    // Get the count of transform objects - shapes, lights, cameras, joints, etc.
    int iComponents = gMDtObjectGetUsed();

    gUserData.InitSize( iComponents );  // Initialize our UserData area to the number of models.

    int iChild = 0;
    for(int i=0; i < iComponents; i++ )
    {

        // We want to process only Parent nodes or level 0 nodes
        if ( gMDtObjectGetParentID( i ) >= 0)
            continue;


        // This is an emypy array of strings used by the recursive call.
        MStringArray kParentAffectedLights;

        // Note:  Constructor of MyiNode will create an NiNode
        // with children nodes attached.  So we just simply attach
        // it to the scene graph with the SetAt method.
        MyiNode kMyiNode(i, m_pkSelectedObjects, m_sppLights, 
            m_pkTextureEffectManager, kParentAffectedLights);
        
        if (kMyiNode.Fail())
            continue;

        m_spScene->AttachChild(kMyiNode.GetNode());
    }
    return true;
}
//---------------------------------------------------------------------------
bool MyImmerse::MakeComponents(void)
{
    // Create Material Manager
    MyiMaterialManager* pkMtlManager = new MyiMaterialManager();
    if (pkMtlManager->Fail())
    {
        printf("MakeComponents FAILED Creating MaterialManager\n");
        return false;
    }


    int iComponents = gMDtObjectGetUsed();
    bool bResult = false;

    for(int i=0; i < iComponents; i++ )
    {
        EType eType = gMDtObjectGetType(i);
        
        switch(eType)
        {
            case ETypeShape:
                bResult = MakeTriShape(i, pkMtlManager, MyiTextureManager::GetTextureManager());
                break;
            case ETypeLight:
                bResult = AttachLight( i );
                break;
            case ETypeEmitter:
                bResult = AttachParticleSystemEmitter( i, pkMtlManager, MyiTextureManager::GetTextureManager() );
                break;
            case ETypeParticles:
                bResult = AttachParticleSystemParticles( i, pkMtlManager, MyiTextureManager::GetTextureManager() );
                break;
            case ETypeJoint:
            case ETypeCamera:
            case ETypeUnknown:
            default:
                // for now...
                // Normally, we would attach cameras, joints, etc. as well.
                bResult = true;
        }

        if (bResult == false)
            break;
    }


    // Post Process the new particle systems
    NiTListIterator kIter = m_pkParticleSystems.GetHeadPos();
    while (kIter != NULL)
    {
        m_pkParticleSystems.GetNext(kIter)->PostProcess(m_pkParticleSystems);
    }


    // FAILED - Delete memory
    if (pkMtlManager)
        delete pkMtlManager;
    pkMtlManager = NULL;
    

    if (bResult == true)
        return true;

    return false;
}
//---------------------------------------------------------------------------
bool MyImmerse::MakeTriShape(int iComponentNum,
    MyiMaterialManager* pkMtlManager, MyiTextureManager* pkTexManager)
{
    NiNode* pkNode = NULL;
    NiTriShape* pkTriShape;

    // Find Shape Number
    int iShapeNum = gMDtObjectGetTypeIndex(iComponentNum);
    int i = iShapeNum;

    // abnormal geometry test... continue if have children
    int iNumChildren = DtShapeGetChildCount(i);
    int iGroupCnt = DtGroupGetCount( i );

    if (iNumChildren > 0 && iGroupCnt < 1)
        return true;

    //int iGroupID = iGroupCnt - 1;
    for (int iGroupID = 0; iGroupID < iGroupCnt; iGroupID++)
    {
        pkNode = NULL;

        // Grab Geometry through the MDtAPI interface
        // Note, we have to ensure geometry is in tris later.
        // For now, assume that geometry is already in tris.
        MyiTriShape kMyiTriShape( i, iGroupID, pkMtlManager, pkTexManager );

        if (kMyiTriShape.Fail())
        {
            return true;
            //return false; // Consider if we shouldn't abort entire process...?
        }

        pkTriShape = kMyiTriShape.GetTriShape();
        assert(pkNode == NULL);

        pkNode = gUserData.GetNode(iComponentNum);

        if (pkNode == NULL)
        {
            assert(pkNode);
            printf("***WARNING*** Found Shape with no Data\n");
            return true;
        }

        if (pkTriShape == NULL)
        {
            printf("***WARNING*** Found NULL Shape\n");
            return true;
        }

        pkNode->AttachChild(pkTriShape);
    }

    return true;
}
//---------------------------------------------------------------------------
bool MyImmerse::Export( void )
{
    printf("Starting MyImmerse Export::\n");

    // Initialize Exporting.
    // Export by making scene.
    bool bResult = MakeScene();

    gUserData.Reset();
    return bResult;
}
//---------------------------------------------------------------------------
bool MyImmerse::MakeScene( void )
{
    if (m_spScene == NULL)
        return false;

    if (!AttachDefaultSceneProperties())
        return false;

    if (!MakeNodes())
        return false;


    if (!MakeComponents())
        return false;

    ReparentScreenSpaceCameras(m_spScene);

    RemoveExportOptionsNode();

    if(gExport.m_bAutoCenterLODs)
        CenterAllLODOnBounds(m_spScene);

    if(gExport.m_bLightingOptimizeSceneRootLights)
        CheckForLightsAtSceneRoot();

    m_spScene->SetName("SceneNode");
    HWND hWndActiveWindow = GetActiveWindow();


    // Generate Unique Names for every object in the scene
    if (gExport.m_bGuaranteeObjectNamesAreUnique)
    {
        GenerateUniqueNames(m_spScene);
        VerifyUniqueNames(m_spScene);
    }

    // Recurse the scene graph setting the animation looping controls
    SetAnimationLoopingControls(m_spScene, NiTimeController::MAX_CYCLE_TYPES);

    ShareAllDuplicateAnimationData();

    // Set the Geometry Attributes for the Scene; keep none, compres none
    SetGeometryAttributes(m_spScene, NiGeometryData::STATIC, 0, 0);

    // Recurse the scene graph creating the Bone LOD Tags
    CreateBoneLODTags(m_spScene);

    NiOptimize::CleanUpAnimationKeys(m_spScene);

    // Create an NiStringExtraData containning the original file name
    // and the version of MyImmerse used to crete this object.
    CreateSceneNameAndVersionTag();

    // Set the Selective Update Flags for the scene
    bool bSelectiveUpdate = false;
    bool bRigid = false;
    m_spScene->SetSelectiveUpdateFlags(bSelectiveUpdate, false, bRigid);
    

    m_spScene->Update(0.0);
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    ExecuteScript();    

    m_spScene->Update(0.0);
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    return true;
}
//---------------------------------------------------------------------------
bool MyImmerse::AttachDefaultSceneProperties( void )
{
    // Set up a ZBuffer Property
    NiZBufferPropertyPtr spZBufferProperty;
    spZBufferProperty = new NiZBufferProperty;
    if (spZBufferProperty == NULL)
        return false;
    spZBufferProperty->SetZBufferTest(TRUE);
    spZBufferProperty->SetZBufferWrite(TRUE);
    m_spScene->AttachProperty(spZBufferProperty);


    // APPLY THE SHADE PROPERTY
    NiShadePropertyPtr spShadeProperty = new NiShadeProperty;
    if (spShadeProperty == NULL) 
        return false;

    spShadeProperty->SetSmooth(gExport.m_ShadingType == SHADING_GOURAUD);
    m_spScene->AttachProperty(spShadeProperty);


    // Set up Vertex Color Property
    NiVertexColorPropertyPtr spVertexColorProperty;
    spVertexColorProperty = new NiVertexColorProperty;
    if (spVertexColorProperty == NULL)
        return false;
    spVertexColorProperty->SetSourceMode(NiVertexColorProperty::SourceVertexMode::SOURCE_EMISSIVE);
    spVertexColorProperty->SetLightingMode(NiVertexColorProperty::LightingMode::LIGHTING_E_A_D); 
    
    m_spScene->AttachProperty(spVertexColorProperty);

    // Set up a default Material Property
    NiMaterialPropertyPtr spMaterialProperty;
    spMaterialProperty = new NiMaterialProperty;
    if (spMaterialProperty == NULL)
        return false;
    spMaterialProperty->SetAmbientColor(NiColor(0.5f, 0.5f, 0.5f));
    spMaterialProperty->SetDiffuseColor(NiColor(0.7f, 0.7f, 0.7f));
    spMaterialProperty->SetEmittance(NiColor(0.0f, 0.0f, 0.0f));
    spMaterialProperty->SetSpecularColor(NiColor(1.0f, 1.0f, 1.0f));
    m_spScene->AttachProperty(spMaterialProperty);

    return true;
}
//---------------------------------------------------------------------------
NiCamera *MyImmerse::CreateDefaultCamera(void)
{
    NiCamera* pkCamera;

    pkCamera = new NiCamera;
    assert(pkCamera != NULL);
    pkCamera->SetName("<default>");

    CalcCameraFrustum(pkCamera);
    CalcInitialCameraTransform(pkCamera);

    pkCamera->SetScene(m_spScene);
    
    return pkCamera;
}
//---------------------------------------------------------------------------
void MyImmerse::CalcCameraFrustum(NiCamera* pkCamera) const
{
    float fSceneRadius, fR;

    fSceneRadius = m_spScene->GetWorldBound().GetRadius();
    fR = 2.0f * fSceneRadius / NiSqrt(3.0f);

    NiFrustum kFrustum( -fR, fR, fR, -fR, 0.05f  * fSceneRadius, 
        40.0f * fSceneRadius, false);

    pkCamera->SetViewFrustum(kFrustum);
}
//---------------------------------------------------------------------------
void MyImmerse::CalcInitialCameraTransform(NiCamera* pkCamera) const
{
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = m_spScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    // Rotate and position the camera so that we are looking down the world
    // y-axis and z is up.
    kSceneCenter.x = 0.0f; 
    kSceneCenter.y = 0.0f;
    kSceneCenter.z = 0.0f;

    kInitialCameraPos = NiPoint3( 
        kSceneCenter.x, 
        kSceneCenter.y - 2.0f * fSceneRadius, 
        kSceneCenter.z 
    );

    NiMatrix3 rot(
        NiPoint3(0.0f,1.0f,0.0f),
        NiPoint3(0.0f,0.0f,1.0f),
        NiPoint3(1.0f,0.0f,0.0f));

    pkCamera->SetRotate(rot);
    pkCamera->SetTranslate(kInitialCameraPos);
}
//---------------------------------------------------------------------------
NiTextKeyExtraDataPtr MyImmerse::MergeTextKeyExtraData(NiNode* pkNode, 
    const char* pkName1, const char* pkName2)
{
    // Get the Text Keys
    NiExtraData* pkMorphExtraData = pkNode->GetExtraData(pkName1);

    // Get the Text Keys
    NiExtraData* pkTextExtraData = pkNode->GetExtraData(pkName2);

    // Check for No Keys
    if((pkMorphExtraData == NULL) && (pkTextExtraData == NULL))
    {
        return NULL;
    }
    
    // Check for Only Morph Tags
    if(pkTextExtraData == NULL)
    {
        return NiDynamicCast(NiTextKeyExtraData, pkMorphExtraData);            
    }

    // Check for Only Text Tags
    if(pkMorphExtraData == NULL)
    {
        return NiDynamicCast(NiTextKeyExtraData, pkTextExtraData);            ;
    }

    NiTextKeyExtraDataPtr spMorphTags = NiDynamicCast(NiTextKeyExtraData, pkMorphExtraData);            
    unsigned int uiNumMorphKeys;
    NiTextKey* pkMorphKeys = spMorphTags->GetKeys(uiNumMorphKeys);

    NiTextKeyExtraDataPtr spTextKeys = NiDynamicCast(NiTextKeyExtraData, pkTextExtraData);            
    unsigned int uiNumTextKeys;
    NiTextKey* pkTextKeys = spTextKeys->GetKeys(uiNumTextKeys);

    NiTextKey* pkSequenceKeys = new NiTextKey[uiNumMorphKeys + uiNumTextKeys];

    unsigned int uiMLoop = 0;
    unsigned int uiTLoop = 0;
    unsigned int uiSLoop = 0;

    while ((uiMLoop < uiNumMorphKeys) || (uiTLoop < uiNumTextKeys))
    {
        if((uiMLoop < uiNumMorphKeys) &&
           ((uiTLoop >= uiNumTextKeys) || 
            (pkMorphKeys[uiMLoop].GetTime() < pkTextKeys[uiTLoop].GetTime())))
        {
            pkSequenceKeys[uiSLoop].SetText( pkMorphKeys[uiMLoop].GetText() );
            pkSequenceKeys[uiSLoop++].SetTime( pkMorphKeys[uiMLoop++].GetTime() );
        }
        else
        {
            pkSequenceKeys[uiSLoop].SetText( pkTextKeys[uiTLoop].GetText() );
            pkSequenceKeys[uiSLoop++].SetTime( pkTextKeys[uiTLoop++].GetTime() );
        }

    }

    // Create the Merged Extra Data
    NiTextKeyExtraDataPtr spSequenceKeys = new NiTextKeyExtraData;
    spSequenceKeys->SetKeys(pkSequenceKeys, uiSLoop);

    return spSequenceKeys;
}
//---------------------------------------------------------------------------
void MyImmerse::CreateControllerExtractorSequences(NiNode* pkNode, 
    NiControllerExtractor::InfoArray& kInfoArray, NiNode*& pkAccumulationNode,
    NiNode*& pkCharacterRoot)
{
    int iComponentNum = gUserData.GetShapeNum(pkNode);

    if(iComponentNum < 0)
        return;

    MObject Object;
    if( gMDtObjectGetTransform(iComponentNum, Object) == 0)
        return;


    MFnDagNode dgNode;
    dgNode.setObject(Object);


        // Check for a Sequence
    if(!CheckForExtraAttribute(dgNode, "Ni_Sequence", true))
        return;


        // Check for Animation Accumulation
    bool bAccumulateAnimations = false;
    if(!GetExtraAttribute(dgNode, "Ni_Sequence_Animation_Accumulation", 
        true, bAccumulateAnimations))
    {
        char pcBuffer[512];
        sprintf(pcBuffer, "ERROR:: Attempting to Export Key Frame Sequences for Object %s. Missing Extra Attribute Ni_Sequence_Animation_Accumulation. Assuming No Accumulation\n",
            pkNode->GetName() );

        DtExt_Err(pcBuffer);
    }

    MStatus stat;
    MString sFullPathName = dgNode.fullPathName(&stat);

    assert(stat == MS::kSuccess);

    // Collect the Number of sequences
    MString sCommand = "getAttr -s " + sFullPathName + ".Ni_Sequence";

    int iTotalSequences;
    stat = MGlobal::executeCommand(sCommand, iTotalSequences);
    assert(stat == MS::kSuccess);

    int iNumSequences = 0;

    int iValue;
    double dValue;

    int iLoop = 0;
    for(; iLoop < iTotalSequences; iLoop++)
    {
        bool bValid = false;;
        MString sValue;

        sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Valid"; 
        stat = MGlobal::executeCommand(sCommand, iValue);
        assert(stat == MS::kSuccess);

        // Incroment the Number of Sequences if we found a valid one
        if(iValue == 1)
            iNumSequences++;
    }

    if(iNumSequences == 0)
        return;

    // Remember we are exporting a character
    m_bExportingCharacter = true;

    // Guarantee the character has unique names
    VerifyUniqueNames(pkNode);


    NiNodePtr spAccumulationRoot;
    NiNodePtr spLayerRoot;

    // Setup the Nodes
    if(pkAccumulationNode == NULL)
    {
        spAccumulationRoot = pkNode;
        spLayerRoot = NULL;
        
        // Update the actor root
        pkAccumulationNode = pkNode;
    }
    else
    {
        spAccumulationRoot = pkAccumulationNode;
        spLayerRoot = pkNode;
    }


    // If the Character root hasn't been defined then it
    // is the Accumulation root by default
    if(pkCharacterRoot == NULL)
    {
        pkCharacterRoot = pkAccumulationNode;
    }

    // Merge the Morph Keys and the Text Keys for the Sequence

    // Get the Text Keys
    NiTextKeyExtraDataPtr spSequenceKeys = MergeTextKeyExtraData(pkNode, 
        "Morph Tags", "Text Keys");



    for(iLoop = 0; iLoop < iTotalSequences; iLoop++)
    {
        sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Valid"; 
        stat = MGlobal::executeCommand(sCommand, iValue);
        assert(stat == MS::kSuccess);

        // Incroment the Number of Sequences if we found a valid one
        if(iValue == 1)
        {
            NiControllerExtractor::SequenceInfo* pkSequence = 
                new NiControllerExtractor::SequenceInfo;

            // Setup the Character and Layer                
            pkSequence->m_spCharacterRoot = pkCharacterRoot;
            pkSequence->m_spAccumRoot = spAccumulationRoot;
            pkSequence->m_spLayerRoot = spLayerRoot;

            // Load the Sequence Name
            MString sNameBuffer;
            char* pcSequenceName;

            sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Name"; 

            stat = MGlobal::executeCommand(sCommand, sNameBuffer);
            assert(stat == MS::kSuccess);

            pcSequenceName = new char[sNameBuffer.length() + 1];
            strcpy(pcSequenceName, sNameBuffer.asChar());

            pkSequence->m_pcName = pcSequenceName;

            // Load the Sequence StartTime
            sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Start_Time"; 

            stat = MGlobal::executeCommand(sCommand, dValue);
            assert(stat == MS::kSuccess);

            pkSequence->m_fStartTime = (float)dValue;

            // Load the Sequence End Time
            sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_End_Time"; 

            stat = MGlobal::executeCommand(sCommand, dValue);
            assert(stat == MS::kSuccess);
        
            pkSequence->m_fEndTime = (float)dValue;

            // Load the Sequence Looping
            sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Looping"; 

            stat = MGlobal::executeCommand(sCommand, iValue);
            assert(stat == MS::kSuccess);
        
            pkSequence->m_bLoop = iValue == 1 ? true : false;

                // We are Doing Accumulation
            if(bAccumulateAnimations)
            {
                NiControllerExtractor::AxisFlags AccumulateAxis = NiControllerExtractor::NO_FLAGS;

                // Load the Sequence Rotation X
                sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Rot"; 

                stat = MGlobal::executeCommand(sCommand, iValue);
                assert(stat == MS::kSuccess);

                if(iValue == 1)
                    pkSequence->m_eRotFlags = NiControllerExtractor::ALL_FLAGS;

                AccumulateAxis = NiControllerExtractor::NO_FLAGS;

                // Load the Sequence Translation X
                sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Tran_X"; 

                stat = MGlobal::executeCommand(sCommand, iValue);
                assert(stat == MS::kSuccess);

                if(iValue == 1)
                    AccumulateAxis = (NiControllerExtractor::AxisFlags)(AccumulateAxis | NiControllerExtractor::X_FLAG);

                // Load the Sequence Translation Y
                sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Tran_Y"; 

                stat = MGlobal::executeCommand(sCommand, iValue);
                assert(stat == MS::kSuccess);

                if(iValue == 1)
                    AccumulateAxis = (NiControllerExtractor::AxisFlags)(AccumulateAxis | NiControllerExtractor::Y_FLAG);

                // Load the Sequence Translation Z
                sCommand = "getAttr " + sFullPathName + ".Ni_Sequence[" + iLoop + "].Ni_Sequence_Tran_Z"; 

                stat = MGlobal::executeCommand(sCommand, iValue);
                assert(stat == MS::kSuccess);

                if(iValue == 1)
                    AccumulateAxis = (NiControllerExtractor::AxisFlags)(AccumulateAxis | NiControllerExtractor::Z_FLAG);

                // Set the Rotation Axis
                pkSequence->m_uiTransFlags = AccumulateAxis;
            }


            // Create the Text Keys for this sequence
            pkSequence->m_spTextKeys = CreateSequenceTextKeys(
                *pkSequence, spSequenceKeys);

            // Add this sequence to the actor data
            kInfoArray.Add(pkSequence);
        }

    }

    return;
}
//---------------------------------------------------------------------------
NiTextKeyExtraDataPtr MyImmerse::CreateSequenceTextKeys(
    NiControllerExtractor::SequenceInfo& kSequenceInfo,
    NiTextKeyExtraDataPtr spTextKeys)
{

    unsigned int uiNumKeys = 0;
    int iNumKeysInSequence = 0;
    NiTextKey* pkKeys = NULL;


    if(spTextKeys != NULL)
        pkKeys = spTextKeys->GetKeys(uiNumKeys);
    
    // Count the Keys in Sequence Range
    int iLoop = 0;
    for(; iLoop < (int)uiNumKeys; iLoop++)
    {
        if ((pkKeys[iLoop].GetTime() >= kSequenceInfo.m_fStartTime) &&
            (pkKeys[iLoop].GetTime() <= kSequenceInfo.m_fEndTime))
        {
            iNumKeysInSequence++;
        }
    }
    
    // Copy the Keys in the sequence
    NiTextKey* pkSeqKeys = new NiTextKey[iNumKeysInSequence + 2];
    
    // Create the default Start Key
    pkSeqKeys[0].SetTime(0.0f);
    pkSeqKeys[0].SetText("start");
    
    int iCurrentKey = 1;
    for(iLoop = 0; iLoop < (int)uiNumKeys; iLoop++)
    {
        if ((pkKeys[iLoop].GetTime() >= kSequenceInfo.m_fStartTime) &&
            (pkKeys[iLoop].GetTime() <= kSequenceInfo.m_fEndTime))
        {
            pkSeqKeys[iCurrentKey].SetTime(pkKeys[iLoop].GetTime() - kSequenceInfo.m_fStartTime);
            pkSeqKeys[iCurrentKey++].SetText(pkKeys[iLoop].GetText());
        }
    }
    
    // Create the default Start Key
    pkSeqKeys[iNumKeysInSequence+1].SetTime(kSequenceInfo.m_fEndTime - kSequenceInfo.m_fStartTime);
    pkSeqKeys[iNumKeysInSequence+1].SetText("end");
    
    float fMinOffset = 0.0001f;

    // Adjust Key Times up to the final key
    for (iLoop = 1; iLoop < iNumKeysInSequence + 1; iLoop++)
    {
        if (pkSeqKeys[iLoop].GetTime() <= pkSeqKeys[iLoop-1].GetTime())
        {
            pkSeqKeys[iLoop].SetTime(pkSeqKeys[iLoop-1].GetTime() + fMinOffset);
        }
    }

    // Adjust Keys down to the First
    for (iLoop = iNumKeysInSequence; iLoop > 0; iLoop--)
    {
        if (pkSeqKeys[iLoop].GetTime() >= pkSeqKeys[iLoop+1].GetTime())
        {
            pkSeqKeys[iLoop].SetTime(pkSeqKeys[iLoop+1].GetTime() - fMinOffset);
        }
    }
    return new NiTextKeyExtraData(pkSeqKeys, iNumKeysInSequence + 2);
    
}
//---------------------------------------------------------------------------
void MyImmerse::BuildNameList(NiTList<NiAVObject*> &kNameList, NiAVObject* pkObject)
{
    kNameList.AddTail(pkObject);

    // Check if we can have children
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);

    if(pkNode != NULL)
    {
        // Add all of the children to the list
        for(unsigned int iLoop = 0; iLoop < pkNode->GetChildCount(); iLoop++)
        {
            if(pkNode->GetAt(iLoop) != NULL)
                BuildNameList(kNameList, pkNode->GetAt(iLoop));
        }
    }
}
//---------------------------------------------------------------------------
bool MyImmerse::VerifyUniqueNames(NiAVObject* pkNode)
{
    // Build the Node List
    NiTList<NiAVObject *>kNameList;

    BuildNameList(kNameList, pkNode);


    NiTListIterator kCurrent = kNameList.GetHeadPos();
    NiTListIterator kAgainst;
    bool bUniqueNames = true;

    while(kCurrent != NULL)
    {
        // Verify this object has a name
        if(kNameList.Get(kCurrent)->GetName() != NULL)
        {
            kAgainst = kNameList.GetNextPos(kCurrent);
            
            // Compare our name against all prevous in the list
            while(kAgainst != NULL)
            {
                if((kNameList.Get(kAgainst)->GetName() != NULL) &&
                    ( strcmp(kNameList.Get(kCurrent)->GetName(), 
                        kNameList.Get(kAgainst)->GetName()) == 0 ) )
                {

                    char pcBuffer[512];
                    sprintf(pcBuffer, "ERROR:: Controller Sequences require unique names but a duplicate name was found. Name = %s\n",
                        kNameList.Get(kCurrent)->GetName() );

                    DtExt_Err(pcBuffer);
                    bUniqueNames = false;
                }
                kAgainst = kNameList.GetNextPos(kAgainst);
            }
        }

        kCurrent = kNameList.GetNextPos(kCurrent);
    }


    kNameList.RemoveAll();
    return bUniqueNames;
}
//---------------------------------------------------------------------------
void MyImmerse::ParseName(const char* szName, char* szBase, int& iIndex)
{

    const char *szIndex = szName + strlen(szName) - 1;

    // Check for an No Index
    if( (*szIndex < '0') ||
        (*szIndex > '9') ||
        (szIndex < szName))
    {
        strcpy(szBase, szName);
        iIndex = 0;
        return;
    }


    // Find the beginning of the UniqueIndex
    while( (szIndex > szName) &&
            (*szIndex >= '0') &&
            (*szIndex <= '9') )
    {
        szIndex--;
    }

    szIndex++;

    // Copy off the base
    strncpy(szBase, szName, szIndex - szName);

    *(szBase + (szIndex - szName)) = '\0';

    sscanf(szIndex,"%d", &iIndex);
}
//---------------------------------------------------------------------------
bool MyImmerse::CheckUniqueName(const char* szAgainst, char* szCurrentBase, 
                                 int iCurrentIndex, int &iMaxIndex)
{
    if(szAgainst == NULL)
        return false;

    char szAgainstBase[512];
    int iAgainstIndex;

    ParseName( szAgainst, szAgainstBase, iAgainstIndex);


    // Compare the Base of each is the same length
    // make sure the bases are equal
    if( strcmp(szAgainstBase, szCurrentBase) == 0)
    {
        if( iAgainstIndex > iMaxIndex) 
        {
            iMaxIndex = iAgainstIndex;
        }   

        if(iAgainstIndex == iCurrentIndex)
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void MyImmerse::GenerateUniqueNames(NiAVObject* pkObject)
{
    // Build the Node List
    NiTList<NiAVObject *>kNameList;

    BuildNameList(kNameList, pkObject);


    NiTListIterator kCurrent = kNameList.GetHeadPos();
    NiTListIterator kAgainst;

    while(kCurrent != NULL)
    {
        int iMaxIndex = 0;

        // Verify this object has a name
        if(kNameList.Get(kCurrent)->GetName() != NULL)
        {
            char szCurrentBase[512];
            int iCurrentIndex;
            int iMaxIndex = 0;
            bool bAdjustedIndex = false;

            ParseName(kNameList.Get(kCurrent)->GetName(), szCurrentBase, iCurrentIndex);

            

            kAgainst = kNameList.GetPrevPos(kCurrent);
            
            // Compare our name against all prevous in the list
            while(kAgainst != NULL)
            {

                // Check to see if we need to adjust our Index
                if(CheckUniqueName(kNameList.Get(kAgainst)->GetName(), 
                    szCurrentBase, iCurrentIndex, iMaxIndex))
                    bAdjustedIndex = true;

                kAgainst = kNameList.GetPrevPos(kAgainst);
            }

            // If we adjusted our indexes lets change the object name
            if(bAdjustedIndex)
            {
                char* szEnd = szCurrentBase + strlen(szCurrentBase);

                // Add the index to the end of the string
                sprintf(szEnd,"%d",iMaxIndex + 1);

                kNameList.Get(kCurrent)->SetName(szCurrentBase);
            }
        }

        kCurrent = kNameList.GetNextPos(kCurrent);
    }


    kNameList.RemoveAll();
    return;
}
//---------------------------------------------------------------------------
void MyImmerse::AddSelectedObject(NiAVObject* pkObject)
{
    m_pkSelectedObjects.AddTail(pkObject);
}
//---------------------------------------------------------------------------
bool MyImmerse::HasAnimations(NiAVObject* pkObject)
{
    
    if( NiGetController(NiTransformController, pkObject) != NULL )
        return true;


    // Check if we can have children
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);

    if(pkNode != NULL)
    {
        // Add all of the children to the list
        for(unsigned int iLoop = 0; iLoop < pkNode->GetArrayCount(); iLoop++)
        {
            if((pkNode->GetAt(iLoop) != NULL) &&
                HasAnimations(pkNode->GetAt(iLoop)) )
                return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool MyImmerse::GetAnimationTimeRange(NiAVObject* pkObject, float& fStartTime, float& fEndTime)
{
    bool bFoundController = false;
    NiTimeController* pkCtrl = pkObject->GetControllers();

    // Iterate throught each controller getting the unscaled Start and End Time
    while(pkCtrl != NULL)
    {
        float fControllerStart = (pkCtrl->GetBeginKeyTime() / 
                pkCtrl->GetFrequency()) + pkCtrl->GetPhase();

        float fControllerEnd = (pkCtrl->GetEndKeyTime() / 
                pkCtrl->GetFrequency()) + pkCtrl->GetPhase();

        if(fControllerStart < fStartTime)
            fStartTime = fControllerStart;

        if(fControllerEnd > fEndTime)
            fEndTime = fControllerEnd;

        bFoundController = true;

        pkCtrl = pkCtrl->GetNext();
    }


    // Check if we can have children
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);

    if(pkNode != NULL)
    {
        // Add all of the children to the list
        for(unsigned int iLoop = 0; iLoop < pkNode->GetArrayCount(); iLoop++)
        {
            if( (pkNode->GetAt(iLoop) != NULL) &&
                GetAnimationTimeRange(pkNode->GetAt(iLoop), fStartTime, fEndTime))
                bFoundController = true;
        }
    }

    // Return true if we or any of our children has a controller
    return((pkCtrl != NULL) || (bFoundController));
}
//---------------------------------------------------------------------------
void MyImmerse::CheckForLightsAtSceneRoot()
{
    // Check each light to see if all of the Children of the scene root
    // is on it's affected list. If so then remove all the children and
    // andd the Scene node
    int iNumSceneChildren = m_spScene->GetArrayCount();
    int iChildLoop = 0;

    for( int iLoop = 0; iLoop < (int)m_uiLights; iLoop++)
    {


        bool bFound = true;
        
        // Loop through each of the Children of the Scene
        // checking for Affected node
        for( iChildLoop = 0; (iChildLoop < iNumSceneChildren) && 
            bFound; iChildLoop++)
        {
            bFound = true;

            // Only check for nodes with Geometry underneath
            if( (m_spScene->GetAt(iChildLoop) != NULL) &&
                HasGeometryChild(m_spScene->GetAt(iChildLoop)))
            {
                bFound = false;
                const NiNodeList& AffectedList = m_sppLights[iLoop]->GetAffectedNodeList();
                NiTListIterator kIterator = AffectedList.GetHeadPos();

                while((kIterator != NULL) && !bFound)
                {
                    if(AffectedList.GetNext(kIterator) == m_spScene->GetAt(iChildLoop))
                    {
                        bFound = true;
                    }
                }
            }
        }
        
        // Make Sure Every
        // If Every Affected is a child of the scene
        if(bFound)
        {
            m_sppLights[iLoop]->DetachAllAffectedNodes();
            m_sppLights[iLoop]->AttachAffectedNode(m_spScene);
        }
    }
}
//---------------------------------------------------------------------------
bool MyImmerse::HasGeometryChild(NiAVObject* pObject)
{
    // Are we a geometry object
    if(NiDynamicCast(NiGeometry, pObject) != NULL)
        return true;

    NiNode* pNode = NiDynamicCast(NiNode, pObject);

    // Are we a Node?
    if(pNode != NULL)
    {

        // Check each of our children for Geometry
        for( int iLoop = 0; iLoop < (int)pNode->GetArrayCount(); iLoop++)
        {
            if( (pNode->GetAt(iLoop) != NULL) &&
                HasGeometryChild(pNode->GetAt(iLoop)))
                return true;
        }
    }
    return false;
}
//---------------------------------------------------------------------------
void MyImmerse::CenterAllLODOnBounds(NiNodePtr spNode)
{

    NiLODNodePtr kLODNode = NiDynamicCast(NiLODNode, spNode);
    int iLoop;

    if(kLODNode)
    {
        // Center the LOD on the bounds of it's children
        bool bFirst = true;
        NiBound kNewBound;
        
        for(iLoop = 0; iLoop < (int)spNode->GetArrayCount(); iLoop++)
        {
            NiAVObjectPtr spChild = spNode->GetAt(iLoop);
            if(spChild != NULL)
            {
                spChild->Update(0.0f);

                if(bFirst)
                {
                    kNewBound = spChild->GetWorldBound();
                    bFirst = false;
                }
                else
                {
                    kNewBound.Merge(&spChild->GetWorldBound());
                }
            }
        }
        
        // Translate the LOD to the center of the bound;
        NiTransform kWorld;
        NiTransform kWorldInverse = spNode->GetWorldTransform();
        kWorldInverse.Invert(kWorld);
        
        NiPoint3 kDeltaCenter = (kWorldInverse * kNewBound.GetCenter()) - 
            spNode->GetTranslate();
        
        spNode->SetTranslate( kDeltaCenter + spNode->GetTranslate());
        
        for(iLoop = 0; iLoop < (int)spNode->GetArrayCount(); iLoop++)
        {
            NiAVObjectPtr spChild = spNode->GetAt(iLoop);
            if(spChild != NULL)
            {
                spChild->SetTranslate(spChild->GetTranslate() - kDeltaCenter);
            }
        }
    }
 

    // Check the Children
    for(iLoop = 0; iLoop < (int)spNode->GetArrayCount(); iLoop++)
    {
        if((spNode->GetAt(iLoop) != NULL) &&
            NiIsKindOf(NiNode, spNode->GetAt(iLoop)))
        {
            CenterAllLODOnBounds(NiDynamicCast(NiNode, spNode->GetAt(iLoop)));
        }
    }
}
//---------------------------------------------------------------------------
void MyImmerse::GetAllAnimations(NiTList<NiTimeController*>& kTList, 
    NiAVObject* pkObject)
{
    // Add to the list of 
    NiTimeController* pkController = pkObject->GetControllers();

    while( pkController != NULL)
    {
        kTList.AddTail(pkController);
        pkController = pkController->GetNext();
    }


    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);

    // Only loop on children
    if(pkNode == NULL)
        return;

    // Check the Children
    for(int iLoop = 0; iLoop < (int)pkNode->GetArrayCount(); iLoop++)
    {
        NiAVObject* pkChild = pkNode->GetAt(iLoop);

        if(pkChild != NULL)
        {
            GetAllAnimations(kTList, pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void MyImmerse::ShareAllDuplicateAnimationData()
{
    // Build the List of aniumating controllers
    NiTList<NiTimeController*> kTList;
    GetAllAnimations(kTList, m_spScene);

    // Search the list sharing Data
    NiTListIterator kCurrent = kTList.GetHeadPos();

        // Found no time controllers
    if(kCurrent == NULL)
        return;

    NiTListIterator kTarget = kTList.GetNextPos(kCurrent);

    NiTimeController* pkCurrentCtrl = NULL;
    NiTimeController* pkTargetCtrl = NULL;

    while(kCurrent != NULL)
    {
        pkCurrentCtrl = kTList.Get(kCurrent);

        while(kTarget != NULL)
        {
            pkTargetCtrl = kTList.Get(kTarget);

            if(DuplicateAnimationData(pkCurrentCtrl,pkTargetCtrl))
            {
                // Remove the current from the list
                NiTListIterator kTemp = kTarget;
                kTarget = kTList.GetNextPos(kTarget);

                kTList.RemovePos(kTemp);
            }
            else
            {
                kTarget = kTList.GetNextPos(kTarget);
            }
        }

        kCurrent = kTList.GetNextPos(kCurrent);
        kTarget = kTList.GetNextPos(kCurrent);

    }

    kTList.RemoveAll();
}
//---------------------------------------------------------------------------
bool MyImmerse::DuplicateAnimationData(NiTimeController* pkCtrl, 
    NiTimeController* pkCtrl2)
{
    // Make sure they are of the same type
    if(pkCtrl->GetRTTI() != pkCtrl2->GetRTTI())
        return false;

    if(NiIsExactKindOf(NiTransformController, pkCtrl))
    {
        return DuplicateAnimationData((NiTransformController*)pkCtrl, 
                (NiTransformController* )pkCtrl2);
    }


    return false;
}
//---------------------------------------------------------------------------
bool MyImmerse::DuplicateAnimationData(NiTransformController*  pkCtrl, 
    NiTransformController* pkCtrl2)
{

    // Compare the Key Frame Data
    NiTransformData* pkData1 = ((NiTransformInterpolator*)pkCtrl->GetInterpolator())->GetTransformData();
    NiTransformData* pkData2 = ((NiTransformInterpolator*)pkCtrl2->GetInterpolator())->GetTransformData();

    if(pkData1->IsEqual(pkData2))
    {
        ((NiTransformInterpolator*)pkCtrl2->GetInterpolator())->SetTransformData(pkData1);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void MyImmerse::SetGeometryAttributeFromExtaAttributes(NiNode* pkNode, 
    NiGeometryData::Consistency& kConsistency, unsigned int& uiKeepFlags, 
    unsigned int& uiCompressFlags)
{
    // Check for an Extra Attribute
    int iComponentNum = gUserData.GetShapeNum(pkNode);
    MObject Object;
    
    if ((iComponentNum == -1) ||
        (gMDtObjectGetTransform(iComponentNum, Object) == 0))
    {
        return;
    }


    MFnDagNode dgNode(Object);
    
    int iConsistency = 0;
    if (GetExtraAttribute(dgNode, "Ni_GeometryStability", true, iConsistency))
    {
        switch(iConsistency)
        {
        case 0:
            kConsistency = NiGeometryData::STATIC;
            break;
        case 1:
            kConsistency = NiGeometryData::MUTABLE;
            break;
        case 2:
            kConsistency = NiGeometryData::VOLATILE;
            break;
        }
    }
    
    bool bValue = false;
    if (GetExtraAttribute(dgNode, "Ni_GeometryStaticKeepPositions", true, bValue))
    {
        if (bValue)
            uiKeepFlags |= NiGeometryData::KEEP_XYZ;
        else
            uiKeepFlags &= ~NiGeometryData::KEEP_XYZ;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_GeometryStaticKeepNormals", true, bValue))
    {
        if (bValue)
            uiKeepFlags |= NiGeometryData::KEEP_NORM;
        else
            uiKeepFlags &= ~NiGeometryData::KEEP_NORM;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_GeometryStaticKeepColors", true, bValue))
    {
        if (bValue)
            uiKeepFlags |= NiGeometryData::KEEP_COLOR;
        else
            uiKeepFlags &= ~NiGeometryData::KEEP_COLOR;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_GeometryStaticKeepUVs", true, bValue))
    {
        if (bValue)
            uiKeepFlags |= NiGeometryData::KEEP_UV;
        else
            uiKeepFlags &= ~NiGeometryData::KEEP_UV;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_GeometryStaticKeepIndices", true, bValue))
    {
        if (bValue)
            uiKeepFlags |= NiGeometryData::KEEP_INDICES;
        else
            uiKeepFlags &= ~NiGeometryData::KEEP_INDICES;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_GeometryStaticKeepBoneData", true, bValue))
    {
        if (bValue)
            uiKeepFlags |= NiGeometryData::KEEP_BONEDATA;
        else
            uiKeepFlags &= ~NiGeometryData::KEEP_BONEDATA;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_RendererGeometryUseCompressedNormals", true, bValue))
    {
        if (bValue)
            uiCompressFlags |= NiGeometryData::COMPRESS_NORM;
        else
            uiCompressFlags &= ~NiGeometryData::COMPRESS_NORM;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_RendererGeometryUseCompressedColors", true, bValue))
    {
        if (bValue)
            uiCompressFlags |= NiGeometryData::COMPRESS_COLOR;
        else
            uiCompressFlags &= ~NiGeometryData::COMPRESS_COLOR;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_RendererGeometryUseCompressedUVs", true, bValue))
    {
        if (bValue)
            uiCompressFlags |= NiGeometryData::COMPRESS_UV;
        else
            uiCompressFlags &= ~NiGeometryData::COMPRESS_UV;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_RendererGeometryUseCompressedWeights", true, bValue))
    {
        if (bValue)
            uiCompressFlags |= NiGeometryData::COMPRESS_WEIGHT;
        else
            uiCompressFlags &= ~NiGeometryData::COMPRESS_WEIGHT;
    }
    
    if (GetExtraAttribute(dgNode, "Ni_RendererGeometryUseCompressedPositions", true, bValue))
    {
        if (bValue)
            uiCompressFlags |= NiGeometryData::COMPRESS_POSITION;
        else
            uiCompressFlags &= ~NiGeometryData::COMPRESS_POSITION;
    }
       
}
//---------------------------------------------------------------------------
void MyImmerse::SetGeometryAttributes(NiAVObject* pkObject, 
                NiGeometryData::Consistency kConsistency,
                unsigned int uiKeepFlags, unsigned int uiCompressFlags)
{
    if(NiIsKindOf(NiGeometry, pkObject))
    {
        NiGeometry* pkGeometry = (NiGeometry*)pkObject;

        // Check to see if the artist is specifying an option
        if (kConsistency != NiGeometryData::CONSISTENCY_MASK)
        {
            // Check to make sure the artist isn't trying to specify
            // something obviously invaid. The artist should be specifying
            // something less restrictive.
            if ((pkGeometry->GetConsistency() == NiGeometryData::STATIC) ||
                (kConsistency == NiGeometryData::VOLATILE))
            {
                pkGeometry->SetConsistency(kConsistency);
            }
        }

        // Set the keep flags with what was there plus our new flags
        pkGeometry->GetModelData()->SetKeepFlags(
            pkGeometry->GetModelData()->GetKeepFlags() | uiKeepFlags);

        // Set the compress flags with what is passed down.
        pkGeometry->GetModelData()->SetCompressFlags(uiCompressFlags);
        
    }

    // Look for the user defined options and recurse over all of the children
    if(NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;

        // Check this node for updated flags
        SetGeometryAttributeFromExtaAttributes(pkNode, kConsistency, 
            uiKeepFlags, uiCompressFlags);


        // Apply Consistency to All of the children
        for(int iLoop = 0; iLoop < (int)pkNode->GetArrayCount(); iLoop++)
        {
            NiAVObject* pkChild = pkNode->GetAt(iLoop);
            if(pkChild != NULL) 
            {
                SetGeometryAttributes(pkChild, kConsistency, uiKeepFlags,
                    uiCompressFlags);
            }
        }
    }
}
//---------------------------------------------------------------------------
void MyImmerse::SetAnimationLoopingControls(NiAVObject* pkObject, 
        NiTimeController::CycleType kCycleType)
{

    NiTimeController::CycleType kLocalCycleType = kCycleType;

    // Look for the user defined options
    if(NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;

        // Check for an Extra Attribute
        int iComponentNum = gUserData.GetShapeNum(pkNode);
        MFnDagNode dgNode;
        MObject Object;

        if ((iComponentNum != -1) &&
            (gMDtObjectGetTransform(iComponentNum, Object) != 0))
        {
            MFnDagNode dgNode;
            dgNode.setObject(Object);

            // Check for the looping type
            int iLoopingType = 0;
            if (GetExtraAttribute(dgNode, "Ni_AnimationLoopingType", true, iLoopingType))
            {
                kLocalCycleType = (NiTimeController::CycleType)iLoopingType;
            }

            // Check to see if this should be recursed down to all children
            bool bForAllChildren = false;
            if (GetExtraAttribute(dgNode, "Ni_AnimationLoopingForAllChildren", true, bForAllChildren) &&
                bForAllChildren)
            {
                kCycleType = kLocalCycleType;
            }
        }
    }



    // Check for Time controllers and set the looping values
    if(kLocalCycleType != NiTimeController::MAX_CYCLE_TYPES)
    {
        for(NiTimeController* pkController = pkObject->GetControllers();
                pkController != NULL; pkController = pkController->GetNext())
        {
            pkController->SetCycleType(kLocalCycleType);
        }
    }


    // Recurse over the children
    if(NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;

        for(int iLoop = 0; iLoop < (int)pkNode->GetArrayCount(); iLoop++)
        {
            if(pkNode->GetAt(iLoop) != NULL)
            {
                SetAnimationLoopingControls(pkNode->GetAt(iLoop), kCycleType);
            }
        }
    }
}
//---------------------------------------------------------------------------
void MyImmerse::CreateBoneLODTags(NiNode* pkNode)
{

    // Look for the pkCharacterNode
    int iComponentNum = gUserData.GetShapeNum(pkNode);
    
    if(iComponentNum >= 0)
    {
        MObject Object;
        if( gMDtObjectGetTransform(iComponentNum, Object) != 0)
        {
            MFnDagNode dgNode;
            dgNode.setObject(Object);
            
            // Check for a Bone LOD Root
            if(CheckForExtraAttribute(dgNode, "Ni_BoneLODRoot", true))
            {
                NiStringExtraData* pData = new NiStringExtraData("NiBoneLOD#BoneRoot#");
                pkNode->AddExtraData("BoneLODRoot", pData );
            }
            
            char cBuffer[256];
            int iBoneLODLevel;
            
            // Check for a Bone LOD Level
            if(GetExtraAttribute(dgNode, "Ni_BoneLODLevel", true, iBoneLODLevel))
            {
                sprintf(cBuffer, "NiBoneLOD#Bone#%d", iBoneLODLevel);
                NiStringExtraData* pData = new NiStringExtraData(cBuffer);
                pkNode->AddExtraData("BoneLODLevel", pData );
            }

            int iSkinMinLevel;
            int iSkinMaxLevel;

            // Check for a Bone LOD SKin Level
            if(GetExtraAttribute(dgNode, "Ni_SkinLODLevelMinimum", true, iSkinMinLevel) &&
               GetExtraAttribute(dgNode, "Ni_SkinLODLevelMaximum", true, iSkinMaxLevel) )
            {
                sprintf(cBuffer, "NiBoneLOD#Skin#%d#%d", iSkinMinLevel, iSkinMaxLevel);
                NiStringExtraData* pData = new NiStringExtraData(cBuffer);
                pkNode->AddExtraData("BoneLODSkin", pData );
            }
        }
    }


    // Recurse over the children
    for(int iLoop = 0; iLoop < (int)pkNode->GetArrayCount(); iLoop++)
    {
        NiAVObject* pkObject = pkNode->GetAt(iLoop);

        if((pkObject != NULL) &&
           NiIsKindOf(NiNode, pkObject))
        {
            CreateBoneLODTags((NiNode*)pkObject);
        }
    }
}
//---------------------------------------------------------------------------
void MyImmerse::RemoveExportOptionsNode()
{
    // Check the Children
    for(int iLoop = 0; iLoop < (int)m_spScene->GetArrayCount(); iLoop++)
    {
        NiAVObjectPtr spChild = m_spScene->GetAt(iLoop);
        if(spChild != NULL) 
        {
            // Check to see if this is our options node
            if(strstr(spChild->GetName(), "Please_Dont_Delete_MyImmerse_Export_Options" ) != 0)
            {
                m_spScene->DetachChildAt(iLoop);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool MyImmerse::ExecuteScript()
{
    // Build Shared Data
    BuildSceneGraphSharedData();
    BuildControllerExtractorSharedData();
    BuildRendererSharedData();
    BuildTimerSharedData();


    // Create the script we are going to run
    NiScriptInfoPtr spScriptInfo = CreateScript();
   
    // Save the Script back into the scene
    SaveScript(spScriptInfo);

    // Strip Exporting plugins if we arn't saving
    if(!gExport.m_bSaveExport)
        RemoveExportPluginsForViewOnly(spScriptInfo);

    // Seperate off the final Export Plug-in
    NiScriptInfoPtr spExportOnlyScript = SeperateFinalExportScripts(spScriptInfo);

    BuildExportOptionsSharedData(spScriptInfo);
    
    // Execute the Processing 
    NiFramework& kFramework = NiFramework::GetFramework();
    NiBatchExecutionResultPtr spResult = kFramework.ExecuteScript(spScriptInfo);

    if (spResult->m_eReturnCode != NiExecutionResult::EXECUTE_SUCCESS)
    {
        DeleteAllSharedData();
        printf("\nError: Could not execute script.\n");
        return false;
    }

    HandleScriptResults(spResult, spScriptInfo);

    // Set the Selective Update Flags for the scene after processing has been done
    bool bSelectiveUpdate = false;
    bool bRigid = false;
    m_spScene->SetSelectiveUpdateFlags(bSelectiveUpdate, false, bRigid);


    if(spExportOnlyScript != NULL)
    {
        // Execute the Export Script
        NiBatchExecutionResultPtr spExportResult = kFramework.ExecuteScript(spExportOnlyScript);

        if (spExportResult->m_eReturnCode != NiExecutionResult::EXECUTE_SUCCESS)
        {
            DeleteAllSharedData();
            printf("\nError: Could not execute export Script.\n");
            return false;
        }

        HandleScriptResults(spExportResult, spExportOnlyScript);
    }

    // Call the correct viewer
    if(gExport.m_bViewExport)
    {
        NiScriptInfo* pkViewerInfo = GetViewerScript();

        // Execute the Viewer Script
        NiBatchExecutionResultPtr spViewerResult = 
            kFramework.ExecuteScript(pkViewerInfo);

        HandleScriptResults(spViewerResult, pkViewerInfo);

        if (spViewerResult->m_eReturnCode != NiExecutionResult::EXECUTE_SUCCESS)
        {
            DeleteAllSharedData();
            printf("\nError: Could not execute viewer script.\n");
            return false;
        }

    }

    PostScriptProcess();

    DeleteAllSharedData();
    return true;
}
//---------------------------------------------------------------------------
void MyImmerse::CreateFullPath(char* szFullPath)
{
    // Create the full export path.
    char *pcSceneName;
    DtSceneGetName(&pcSceneName);

    char *pcDirectory;
    DtGetDirectory(&pcDirectory);
    
    sprintf(szFullPath,"%s/%s",pcDirectory,pcSceneName);
    
    
    // APPEND .nif ONLY IF IT ISN NOT THERE ALREADY
    char szTempFileName[_MAX_PATH];
    char *pszFileExt;
    
    strcpy( szTempFileName, pcSceneName );
    strupr( szTempFileName );
    pszFileExt = strstr( szTempFileName, ".NIF" );
    
    
    // IF THE EXTENSION ISN"T THERE OR IT ISN"T AT THE END
    if( !pszFileExt ||      // NO EXTENSION
        ( pszFileExt != ( szTempFileName + strlen( szTempFileName ) - strlen(".NIF") ) ) ) // AT THE END
    {
        // APPEND THE .NIF
        strcat(szFullPath,".nif");
    }
}
//---------------------------------------------------------------------------
void MyImmerse::SaveScript(NiScriptInfo* pkScriptInfo)
{
    // Save the Active Selection List
    MSelectionList activeSelectionList;
    MGlobal::getActiveSelectionList (activeSelectionList);

    int iIntVar;

    // Check if the Locator exists
    MStatus stat = MGlobal::executeCommand(MString("objExists |Please_Dont_Delete_MyImmerse_Export_Options"), iIntVar);
    assert(stat == MS::kSuccess);

    if(iIntVar == 0)
    {
        stat = MGlobal::executeCommand(MString("spaceLocator -p 0 0 0 -n |Please_Dont_Delete_MyImmerse_Export_Options"));
        assert(stat == MS::kSuccess);

        stat = MGlobal::executeCommand(MString("setAttr |Please_Dont_Delete_MyImmerse_Export_Options.visibility false"));
        assert(stat == MS::kSuccess);
    }

    // Check if the Export Options Attribute Exists
    stat = MGlobal::executeCommand(MString("attributeExists MyImmerseNIFOptionsVar |Please_Dont_Delete_MyImmerse_Export_Options"), iIntVar);
    assert(stat == MS::kSuccess);

    if(iIntVar == 0)
    {
        // Select the Options Locator
        stat = MGlobal::executeCommand(MString("select |Please_Dont_Delete_MyImmerse_Export_Options"));
        assert(stat == MS::kSuccess);

        // Create the string
        stat = MGlobal::executeCommand(MString("addAttr -dt \"string\" -ln MyImmerseNIFOptionsVar"));
        assert(stat == MS::kSuccess);

        // Initialize the string
        stat = MGlobal::executeCommand(MString("setAttr |Please_Dont_Delete_MyImmerse_Export_Options.MyImmerseNIFOptionsVar -type \"string\" \"\""));
        assert(stat == MS::kSuccess);
    }

    // Check if the Export Options Attribute Exists
    stat = MGlobal::executeCommand(MString("attributeExists MyImmerseScriptVar |Please_Dont_Delete_MyImmerse_Export_Options"), iIntVar);
    assert(stat == MS::kSuccess);

    if(iIntVar == 0)
    {
        // Select the Options Locator
        stat = MGlobal::executeCommand(MString("select |Please_Dont_Delete_MyImmerse_Export_Options"));
        assert(stat == MS::kSuccess);

        stat = MGlobal::executeCommand(MString("addAttr -dt \"string\" -ln MyImmerseScriptVar"));
        assert(stat == MS::kSuccess);
    }

    NiDefaultScriptWriter kWriter;
    NiString strScript = kWriter.Encode(pkScriptInfo);
    strScript.Replace("\"", "<QUOTE>");
    strScript.Replace("\n", "<NEWLINE>");
    MString sOptions(strScript.GetBuffer()->m_pcString);
    stat = MGlobal::executeCommand(MString("setAttr |Please_Dont_Delete_MyImmerse_Export_Options.MyImmerseScriptVar -type \"string\" \"") +
            sOptions + "\"");
    assert(stat == MS::kSuccess);


    // Restore the Active Selection LIst
    MGlobal::setActiveSelectionList (activeSelectionList);
}
//---------------------------------------------------------------------------
NiScriptInfoPtr MyImmerse::CreateScript()
{
    char szFullPath[_MAX_PATH];
    CreateFullPath(szFullPath);

    // Try and load the script from the Maya file
    NiScriptInfoPtr spSceneScriptInfo = LoadScriptFromScene();

    // Try and Build a script from the old settings
    if(spSceneScriptInfo == NULL)
        spSceneScriptInfo = LoadScriptFromPreT3D();

    // Use the "Default Export" Script if there isn't a previous script
    if(spSceneScriptInfo == NULL)
    {
        spSceneScriptInfo = NiScriptTemplateManager::GetInstance()->GetScript("Default Export");
    }

    // Just use a blank script if we can't get anything
    if (spSceneScriptInfo == NULL)
    {
        spSceneScriptInfo = new NiScriptInfo;
    }

    NiScriptInfoPtr spScriptInfo;

    // Check for Running Silently
    if (gExport.m_bUseLastOrDefaultScript)
    {
        spScriptInfo = spSceneScriptInfo;
    }
    else
    {
        // Give the User the option of selecting a different script
        spScriptInfo = NiScriptInfoDialogs::DoSelectionDialog(
            spSceneScriptInfo, NULL, GetActiveWindow(), "PROCESS\nEXPORT\nVIEWER")->Clone();
    }


    // Setup Plugin Info for Exporters

    // Crate the File name with the extension removed
    char* pcSceneName;
    DtSceneGetName(&pcSceneName);
    char pcPluginFile[MAX_PATH];
    strcpy(pcPluginFile, pcSceneName);

        // Strip off the extension if it exists
    if(strlen(pcPluginFile) >= strlen(".nif"))
    {
        char* pcTemp = pcPluginFile + strlen(pcPluginFile) - strlen(".nif");

        if(stricmp(pcTemp, ".nif") == 0)
            *pcTemp = '\0';
    }


    // Create the directory with extra back slash
    char *pcDirectory;
    DtGetDirectory(&pcDirectory);
    char pcPluginDir[MAX_PATH];
    sprintf(pcPluginDir, "%s\\", pcDirectory);
    MyiTexture::ReplaceChar(pcPluginDir, '/', '\\');


    NiTPtrSet<NiPluginInfoPtr>& kInfo = spScriptInfo->GetPluginSet();

    for(unsigned int uiLoop = 0; uiLoop < kInfo.GetSize(); uiLoop++)
    {
        if(NiIsKindOf(NiExportPluginInfo, kInfo.GetAt(uiLoop)))
        {
            NiPluginInfo* pkTemp = kInfo.GetAt(uiLoop);
            NiExportPluginInfo* pkExportInfo = (NiExportPluginInfo*)pkTemp;

            pkExportInfo->SetDirectory(pcPluginDir);
            pkExportInfo->SetFile(pcPluginFile);
            pkExportInfo->SetExtension(".nif");
        }
    }

    return spScriptInfo;
}
//---------------------------------------------------------------------------
NiScriptInfo* MyImmerse::LoadScriptFromScene()
{
    int iIntVar;

    // Check if the Locator exists
    MStatus stat = MGlobal::executeCommand(MString("objExists |Please_Dont_Delete_MyImmerse_Export_Options"), iIntVar);
    assert(stat == MS::kSuccess);

    if(iIntVar == 0)
    {
        return NULL;
    }

    // Check if the Export Options Attribute Exists
    stat = MGlobal::executeCommand(MString("attributeExists MyImmerseScriptVar |Please_Dont_Delete_MyImmerse_Export_Options"), iIntVar);
    assert(stat == MS::kSuccess);

    if(iIntVar == 0)
    {
        return NULL;
    }

    MString sOptions;
    stat = MGlobal::executeCommand(MString("getAttr |Please_Dont_Delete_MyImmerse_Export_Options.MyImmerseScriptVar"), sOptions);
    assert(stat == MS::kSuccess);

    NiString strScript = sOptions.asChar();
    strScript.Replace("<QUOTE>", "\"");
    strScript.Replace("<NEWLINE>", "\n");

    NiString strErrors;

    NiDefaultScriptReader kReader;
    NiScriptInfo* pkScriptInfo = kReader.Parse(strScript, strErrors);

    if(strErrors != "")
    {
        printf(strErrors);
    }

    return pkScriptInfo;
}
//---------------------------------------------------------------------------
NiScriptInfo* MyImmerse::LoadScriptFromPreT3D()
{
    int iIntVar;

    // Check if the Locator exists
    MStatus stat = MGlobal::executeCommand(MString("objExists |Please_Dont_Delete_MyImmerse_Export_Options"), iIntVar);
    assert(stat == MS::kSuccess);

    if(iIntVar == 0)
    {
        return NULL;
    }

    // Check if the Export Options Attribute Exists
    stat = MGlobal::executeCommand(MString("attributeExists MyImmerseNIFOptimizationVar |Please_Dont_Delete_MyImmerse_Export_Options"), iIntVar);
    assert(stat == MS::kSuccess);

    if(iIntVar == 0)
    {
        return NULL;
    }


    // Load the plugins we will need
    NiPlugin* pkOptimizationPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiSceneGraphOptimizationPlugin");
    if(pkOptimizationPlugin == NULL)
        return NULL;

    NiPlugin* pkStripifyPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiStripifyGeometryPlugin");
    if(pkStripifyPlugin == NULL)
        return NULL;

    NiPlugin* pkCreateABVPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiCreateABVPlugin");
    if(pkCreateABVPlugin == NULL)
        return NULL;

    NiPlugin* pkExportNIFPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NifExportPlugin");
    if(pkExportNIFPlugin == NULL)
        return NULL;

    NiPluginInfo* pkOptimizationPluginInfo = pkOptimizationPlugin->GetDefaultPluginInfo();
    NiPluginInfo* pkStripifyPluginInfo = pkStripifyPlugin->GetDefaultPluginInfo();
    NiPluginInfo* pkCreateABVPluginInfo = pkCreateABVPlugin->GetDefaultPluginInfo();
    NiPluginInfo* pkExportNIFPluginInfo = pkExportNIFPlugin->GetDefaultPluginInfo();

    // Read the Attribute String
    MString sStringVar;
    stat = MGlobal::executeCommand(MString("getAttr |Please_Dont_Delete_MyImmerse_Export_Options.MyImmerseNIFOptimizationVar"), sStringVar);
    assert(stat == MS::kSuccess);

    char* pcOptions = new char[sStringVar.length() + 1];

    strcpy(pcOptions, sStringVar.asChar());

    bool bStripify = false;
    bool bCreateABVs = false;
    char* pcCurrentOption = pcOptions;
    char* pcNextOption = strstr(pcCurrentOption, ";");
    char* pcVariable;
    NiString strTrue = NiString::FromBool(true);
    NiString strFalse = NiString::FromBool(false);


    while((pcCurrentOption != NULL) && (pcNextOption != NULL))
    {
        *pcNextOption = '\0';

        pcVariable = strstr(pcCurrentOption, ":"); 
        assert(pcVariable != NULL);

        *pcVariable++ = '\0';
        *pcNextOption++ = '\0';

        // Find and set the variable
        if(strcmp(pcCurrentOption,"ms_bRemoveDupProperties") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveDupProperties", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveDupProperties", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveChildlessNodes") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveChildlessNodes", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveChildlessNodes", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveMultiMtlNodes") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveMultiMtlNodes", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveMultiMtlNodes", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveSingleChildNodes") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveSingleChildNodes", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveSingleChildNodes", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bMergeSiblingNodes") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("MergeSiblingNodes", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("MergeSiblingNodes", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bOptimizeTriShapes") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("OptimizeTriShapes", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("OptimizeTriShapes", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bMergeSiblingTriShapes") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("MergeSiblingTriShapes", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("MergeSiblingTriShapes", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bNoMergeOnAlpha") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("NoMergeOnAlpha", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("NoMergeOnAlpha", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveExtraUVSets") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveExtraUVSets", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveExtraUVSets", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveUnnecessaryNormals") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryNormals", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryNormals", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveUnnecessaryVisControllers") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryVisControllers", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryVisControllers", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveNames") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveNames", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveNames", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bNameUnnamedObjects") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("NameUnnamedObjects", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("NameUnnamedObjects", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveBadTexturingProps") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveBadTexturingProps", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveBadTexturingProps", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveUnnecessaryExtraData") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryExtraData", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryExtraData", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveSgoKeepTags") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveSgoKeepTags", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveSgoKeepTags", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveUnnecessaryLookAtControllers") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryLookAtControllers", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveUnnecessaryLookAtControllers", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveHiddenBoneGeometry") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("RemoveHiddenBoneGeometry", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("RemoveHiddenBoneGeometry", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bReduceAnimationKeys") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("ReduceAnimationKeys", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("ReduceAnimationKeys", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bSetSelectiveUpdate") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("SetSelectiveUpdate", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("SetSelectiveUpdate", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_fAnimationKeyReductionTolerance") == 0)
        {
            pkOptimizationPluginInfo->SetValue("AnimationKeyReductionTolerance", pcVariable);
        }
        else if(strcmp(pcCurrentOption,"ms_bSortByTexturingProp") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("SortByTexturingProp", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("SortByTexturingProp", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bConvertExternalTexturesToNIF") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("ConvertExternalTexturesToNIF", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("ConvertExternalTexturesToNIF", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bStripify") == 0)
        {
            bStripify = *pcVariable == '1';
        }
        else if(strcmp(pcCurrentOption,"ms_eStripifyPlatform") == 0)
        {
            NiStripifyInterface::Platform ePlatform;

            sscanf(pcVariable,"%d", &ePlatform);

            switch(ePlatform)
            {
            case 0:     // NiStripifyInterface::PLATFORM_DX7 in NetImmerse 4.2.2
                pkStripifyPluginInfo->SetValue("Platform", "PC_Unaccelerated");
                break;
            case 1:     // NiStripifyInterface::PLATFORM_DX8 in NetImmerse 4.2.2
                pkStripifyPluginInfo->SetValue("Platform", "PC_NextGeneration");
                break;
            case 2:     // NiStripifyInterface::PLATFORM_OGL in NetImmerse 4.2.2
                pkStripifyPluginInfo->SetValue("Platform", "Do NOT Stripify");
                break;
            case 3:     // NiStripifyInterface::PLATFORM_NGC in NetImmerse 4.2.2
                pkStripifyPluginInfo->SetValue("Platform", "GameCube");
                break;
            case 4:     // NiStripifyInterface::PLATFORM_PS2 in NetImmerse 4.2.2
                pkStripifyPluginInfo->SetValue("Platform", "PS2");
                break;
            case 5:     // NiStripifyInterface::PLATFORM_XBOX in NetImmerse 4.2.2
                pkStripifyPluginInfo->SetValue("Platform", "XBox");
                break;
            }
        }
        else if(strcmp(pcCurrentOption,"ms_eStripifyAlgorithm") == 0)
        {
            // Don't Do Anything
        }
        else if(strcmp(pcCurrentOption,"ms_uiStripifyCacheSize") == 0)
        {
            // Don't Do Anything
        }
        else if(strcmp(pcCurrentOption,"ms_bCreateABVs") == 0)
        {
            bCreateABVs = *pcVariable == '1';
        }
        else if(strcmp(pcCurrentOption,"ms_bRemoveABVProxyGeometry") == 0)
        {
            if(*pcVariable == '1')
                pkCreateABVPluginInfo->SetValue("RemoveProxyGeometry", strTrue);
            else
                pkCreateABVPluginInfo->SetValue("RemoveProxyGeometry", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bExportSoftwareSkin") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("SetSelectiveUpdate", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("SetSelectiveUpdate", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_bExportHardwareSkin") == 0)
        {
            if(*pcVariable == '1')
                pkOptimizationPluginInfo->SetValue("SetSelectiveUpdate", strTrue);
            else
                pkOptimizationPluginInfo->SetValue("SetSelectiveUpdate", strFalse);
        }
        else if(strcmp(pcCurrentOption,"ms_uiBonesPerPartition") == 0)
        {
            pkOptimizationPluginInfo->SetValue("BonesPerPartition", pcVariable);
        }
        else 
        {
            assert(false);
        }


        pcCurrentOption = pcNextOption;
        pcNextOption = strstr(pcCurrentOption, ";");
    }

    delete[] pcOptions;

    // Create a New Script Info
    NiScriptInfo* pkScriptInfo = new NiScriptInfo;

    // Add in the Optimization plugin
    pkScriptInfo->AddPluginInfo(pkOptimizationPluginInfo);

    // Add in the stripification plugin
    if (bStripify)
    {
        pkScriptInfo->AddPluginInfo(pkStripifyPluginInfo);
    }

    // Create ABV's plugin
    if (bCreateABVs)
    {
        pkScriptInfo->AddPluginInfo(pkCreateABVPluginInfo);
    }

    // Add on the export plugin
    pkScriptInfo->AddPluginInfo(pkExportNIFPluginInfo);

    return pkScriptInfo;

}
//---------------------------------------------------------------------------
void MyImmerse::BuildControllerExtractorSharedData()
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedDataList = kFramework.GetSharedDataList();

    // Lock the shared data list so other thread don't use it
    kSharedDataList.Lock();

    // Create the Shared Data
    NiControllerExtractorSharedData* pkControllerExtractorSharedData = 
        new NiControllerExtractorSharedData;

    NiControllerExtractor::InfoArray& kInfoArray = 
        pkControllerExtractorSharedData->GetInfoArray();

    NiControllerExtractor::NiCCAGlobalInfoArray& kGlobalArray = 
        pkControllerExtractorSharedData->GetCCAGlobalInfoArray();

    NiControllerExtractor::NiCCAInfoArray& kOverrideArray = 
        pkControllerExtractorSharedData->GetCCAOverrideInfoArray();


    NiNode* pkAccumulationNode = NULL;
    RecursivelyBuildControllerExtractorSharedData(
        kInfoArray, kGlobalArray, kOverrideArray, m_spScene, 
        pkAccumulationNode, NULL);

    kSharedDataList.Insert(pkControllerExtractorSharedData);
    
    kSharedDataList.Unlock();
    
}
//---------------------------------------------------------------------------
void MyImmerse::RecursivelyBuildControllerExtractorSharedData(
    NiControllerExtractor::InfoArray& kInfoArray, 
    NiControllerExtractor::NiCCAGlobalInfoArray& kGlobalArray,
    NiControllerExtractor::NiCCAInfoArray& kOverrideArray,
    NiNode* pkNode, NiNode*& pkAccumulationNode, NiNode* pkCharacterNode)
{
    // Get the DagNode for our NiNode
    MFnDagNode dgNode;
    int iComponentNum = gUserData.GetShapeNum(pkNode);

    if(iComponentNum >= 0)
    {
        MObject Object;
        if( gMDtObjectGetTransform(iComponentNum, Object) != 0)
        {
            dgNode.setObject(Object);
        }
    }

    // Remember if the character node hasn't bee set
    bool bNullCharacter = (pkCharacterNode == NULL);

    // only look for the Charactre Root Tag Hightest in the scene graph
    if(pkCharacterNode == NULL)
    {
        // Check for a Sequence
        if(CheckForExtraAttribute(dgNode, "Ni_CharacterRoot", true))


        {
            pkCharacterNode = pkNode;
            pkAccumulationNode = NULL;
        }
    }

    // Create the Sequence Info

    CreateControllerExtractorSequences(pkNode, kInfoArray, pkAccumulationNode,
        pkCharacterNode);

    if (pkCharacterNode != NULL)
    {
        // Check for the Character Compression Global Attributes at the top of 
        // the character root
        if (bNullCharacter)
        {
            AddControllerExtractorCCAGlobalInfo(kGlobalArray, dgNode,
                pkCharacterNode);
        }

        AddControllerExtractorCCAInfo(kOverrideArray, dgNode, pkNode, 
            pkCharacterNode);
    }

    // Add all of the children to the list
    for(unsigned int iLoop = 0; iLoop < pkNode->GetArrayCount(); iLoop++)
    {
        if(pkNode->GetAt(iLoop) != NULL)
        {
            NiNode* pkChild = NiDynamicCast(NiNode, pkNode->GetAt(iLoop));
            
            if(pkChild != NULL)
            {
                RecursivelyBuildControllerExtractorSharedData(kInfoArray,
                    kGlobalArray, kOverrideArray, pkChild, pkAccumulationNode,
                    pkCharacterNode);
            }
        }
    }
}
//---------------------------------------------------------------------------
void MyImmerse::AddControllerExtractorCCAGlobalInfo(
    NiControllerExtractor::NiCCAGlobalInfoArray& kGlobalArray,
    MFnDagNode& dgNode, NiNode* pkCharacterNode)
{
    NiControllerExtractor::NiCCAGlobalInfo* pkGlobalInfo =
        new NiControllerExtractor::NiCCAGlobalInfo;

    pkGlobalInfo->m_spCharacterRoot = pkCharacterNode;
    pkGlobalInfo->m_bUseBSplineCompression = false;
    pkGlobalInfo->m_fBSplineCompressionRatio = 1.0f;
    pkGlobalInfo->m_bUseCompactControlPoints = false;

    // Check for a character compression
    int iCompressionGlobal;
    if (GetExtraAttribute(dgNode, 
        "Ni_CharacterCompressionGlobal", true, 
        iCompressionGlobal))
    {
        // 101 indicated it will be uncompressed
        pkGlobalInfo->m_bUseBSplineCompression = (iCompressionGlobal < 101);
        pkGlobalInfo->m_fBSplineCompressionRatio = (float)iCompressionGlobal / 100.0f;

        // Check for the Compact Global
        GetExtraAttribute(dgNode, 
            "Ni_CharacterCompactGlobal", true, 
            pkGlobalInfo->m_bUseCompactControlPoints);
    }

    // Add in this character
    kGlobalArray.Add(pkGlobalInfo);

}
//---------------------------------------------------------------------------
void MyImmerse::AddControllerExtractorCCAInfo(
    NiControllerExtractor::NiCCAInfoArray& kInfoArray,
    MFnDagNode& dgNode, NiNode* pkCurrent, NiNode* pkCharacterNode)
{
    MStatus s;

    int iNumAttributes = dgNode.attributeCount(&s);

    // Loop through each attribute attached to this node
    // looking for attributes which start with "Ni_CharacterCompression_"
    for(int iLoop = 0; iLoop < iNumAttributes; iLoop++)
    {
        MObject AttributeName = dgNode.attribute(iLoop, &s);    
        MFnAttribute Attribute;
        Attribute.setObject(AttributeName);

        bool bIsArray = Attribute.isArray(&s);
        assert(s == MS::kSuccess);

        MPlug kMPlug(dgNode.object(), AttributeName);

        const char* pcAttributeName = Attribute.name().asChar();
        const char* pcResult = strstr( pcAttributeName, 
            "Ni_CharacterCompression_" );

        if (pcResult)
        {
            // Collect the info from the attributes
            int iCompression = 101;
            GetExtraAttribute(dgNode, (char*)pcAttributeName, true, 
                iCompression);

            char pcSequenceName[256];
            GetCharacterCompressedSequenceNameFromAttribute(pcAttributeName, 
                pcSequenceName);

            // Create the Info
            NiControllerExtractor::NiCCAInfo* pkInfo = 
                new NiControllerExtractor::NiCCAInfo;

            pkInfo->m_spCharacterRoot = pkCharacterNode;
            pkInfo->m_spObject = pkCurrent;
            pkInfo->SetSequenceName(pcSequenceName);
            pkInfo->m_bUseBSplineCompression = (iCompression < 101);
            pkInfo->m_fBSplineCompressionRatio = (float)iCompression / 100.0f;

            pkInfo->m_bUseCompactControlPoints = 
                GetCompactKey(pcAttributeName, dgNode);


            kInfoArray.Add(pkInfo);
        }
    }
}
//---------------------------------------------------------------------------
bool MyImmerse::GetCompactKey(const char* pcAttributeName, MFnDagNode& dgNode)
{
    // Convert the attribute name
    char pcCompactAttributeName[256] = "Ni_CharacterCompactKeys_";

    // Find the beginnning of the sequence name
    char* pcSequenceName = (char*)pcAttributeName + 
        strlen("Ni_CharacterCompression_");

    // concatinate it to te compact attribute name
    strcat(pcCompactAttributeName, pcSequenceName);

    bool bCompactKey = false;

    // Check for the Compact Key
    GetExtraAttribute(dgNode, pcCompactAttributeName, true, bCompactKey);

    return bCompactKey;
}
//---------------------------------------------------------------------------
void MyImmerse::GetCharacterCompressedSequenceNameFromAttribute(
    const char* pcAttributeName, char* pcSequenceName)
{
    // Strip off the beginning
    if (strlen(pcAttributeName) < strlen("Ni_CharacterCompression_"))
        return;

    char* pcBeginning = (char *)pcAttributeName + strlen("Ni_CharacterCompression_");
    strcpy(pcSequenceName, pcBeginning);

    // Convert in place all "_SpAcE_" back to a simple space
    pcBeginning = strstr(pcSequenceName, "_SpAcE_");
    while(pcBeginning)
    {
        // convert to space
        *pcBeginning++ = ' ';

        // copy over the rest of the string
        strcpy(pcBeginning, (char*)(pcBeginning + strlen("_SpAcE_") - 1));

        // Convert in place all "_SpAcE_" back to a simple space
        pcBeginning = strstr(pcSequenceName, "_SpAcE_");
    }
}
//---------------------------------------------------------------------------
void MyImmerse::BuildSceneGraphSharedData()
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedDataList = kFramework.GetSharedDataList();

    // Lock the shared data list so other thread don't use it
    kSharedDataList.Lock();

    // Build the Shared Data
    NiSceneGraphSharedDataPtr spSceneGraph = new NiSceneGraphSharedData;
    
    kSharedDataList.Insert(spSceneGraph);
    
    spSceneGraph->AddRoot(m_spScene, "", true, 
        (NiPluginToolkitRenderer)gExport.m_eExportForPlatform);
    
    kSharedDataList.Unlock();
}
//---------------------------------------------------------------------------
void MyImmerse::BuildExportOptionsSharedData(NiScriptInfo* pkCurrentScript)
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedDataList = kFramework.GetSharedDataList();

    // Lock the shared data list so other thread don't use it
    kSharedDataList.Lock();

    // Build the Shared Data
    NiExporterOptionsSharedDataPtr spOptions = new NiExporterOptionsSharedData;

    char *pcSceneName;
    DtSceneGetName(&pcSceneName);

    // Set the Options
    spOptions->SetCurrentScript(pkCurrentScript);
    spOptions->SetViewerRun(strcmp(pcSceneName,"NifViewerMode")==0);
    spOptions->SetStripifyForViewer(gExport.m_bStripifyForViewer);
    spOptions->SetTargetPlatform((NiPluginToolkitRenderer)gExport.m_eExportForPlatform);
        
    kSharedDataList.Insert(spOptions);
    kSharedDataList.Unlock();
}
//---------------------------------------------------------------------------
void MyImmerse::BuildRendererSharedData()
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedDataList = kFramework.GetSharedDataList();

    // Lock the shared data list so other thread don't use it
    kSharedDataList.Lock();

    // Build the Shared Data
    NiRendererSharedDataPtr spRenderer = new NiRendererSharedData;

    // Set the Renderer Values
    spRenderer->SetBackgroundColor(NiColor(gExport.m_fRed, gExport.m_fGreen, gExport.m_fBlue));
    spRenderer->SetFullscreen(gExport.m_bFullScreen);
    spRenderer->SetWindowSize(NiPoint2((float)gExport.m_iWindowWidth, (float)gExport.m_iWindowHeight));
   
    kSharedDataList.Insert(spRenderer);
    kSharedDataList.Unlock();
}
//---------------------------------------------------------------------------
void MyImmerse::BuildTimerSharedData()
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedDataList = kFramework.GetSharedDataList();

    // Lock the shared data list so other thread don't use it
    kSharedDataList.Lock();

    // Build the Shared Data
    NiTimerSharedDataPtr spTimer = new NiTimerSharedData;

    spTimer->SetCurrentTime(0.0f);
    spTimer->SetScaleFactor(1.0f);
    spTimer->SetTimeMode(NiTimerSharedData::LOOP);


    // Initialize the Start and End Time
    float fStartTime = NI_INFINITY;
    float fEndTime = -NI_INFINITY;

    // Determine the starting and ending time of the animation loop time
    if(gExport.m_bAnimationExportAnimationRange || 
        !GetAnimationTimeRange(m_spScene, fStartTime, fEndTime) )
    {
        // Set the start and end times based on Maya's animations slider
        spTimer->SetStartTime( (float)(gAnimControlGetMinTime() / 
            (gAnimControlGetFramesPerSecond() * gAnimControlGetPlayBackSpeed())) );

        spTimer->SetEndTime( (float)(gAnimControlGetMaxTime() / 
            (gAnimControlGetFramesPerSecond() * gAnimControlGetPlayBackSpeed())) );
    }
    else
    {
        // Set the start and end times based on the extreems for the scene
        spTimer->SetStartTime(fStartTime);
        spTimer->SetEndTime(fEndTime);
    }

    kSharedDataList.Insert(spTimer);
    kSharedDataList.Unlock();
}
//---------------------------------------------------------------------------
void MyImmerse::DeleteAllSharedData()
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedDataList = kFramework.GetSharedDataList();

    // Lock the shared data list so other thread don't use it
    kSharedDataList.Lock();

    // Delete the SceneGraphSharedData
    kSharedDataList.DeleteAll();

    // UnLock the shared data list so other thread don't use it
    kSharedDataList.Unlock();
}
//---------------------------------------------------------------------------
void MyImmerse::CreateSceneNameAndVersionTag()
{
    // Get the Scene Name
    MString MVersionDescripter("NIF Creation Information");

    MString MSceneName;
    MStatus stat = MGlobal::executeCommand(MString("file -q -sn"), MSceneName);

    assert(stat == MS::kSuccess);
    if(stat != MS::kSuccess)
        return;

    MString MPluginName;
    MString MShaderName;

#ifdef MAYA40
    MPluginName = "MyImmerse";
    MShaderName = "NiMultiShader";
#endif

#ifdef MAYA45
    MPluginName = "MyImmerse45";
    MShaderName = "NiMultiShader45";
#endif

#ifdef MAYA50
    MPluginName = "MyImmerse50";
    MShaderName = "NiMultiShader50";
#endif

#ifdef MAYA60
    MPluginName = "MyImmerse60";
    MShaderName = "NiMultiShader60";
#endif

#ifdef MAYA65
    MPluginName = "MyImmerse65";
    MShaderName = "NiMultiShader65";
#endif

#ifdef MAYA70
    MPluginName = "MyImmerse70";
    MShaderName = "NiMultiShader70";
#endif

    MString MMyImmerseVersion;
    stat = MGlobal::executeCommand(MString("pluginInfo -q -v ") + MPluginName, 
        MMyImmerseVersion);

    MString MMultiShaderVersion;
    stat = MGlobal::executeCommand(MString("pluginInfo -q -v ") + MShaderName,
        MMultiShaderVersion);

    MString MProduct;
    stat = MGlobal::executeCommand(MString("about -p"),
        MProduct);

    MString MPlatform;
    switch(gExport.m_eExportForPlatform)
    {
    case RENDER_DX8:
        MPlatform = "Platform = DX8/9";
        break;
    case RENDER_PS2:
        MPlatform = "Platform = PS2";
        break;
    case RENDER_GAMECUBE:
        MPlatform = "Platform = GameCube";
        break;
    case RENDER_XBOX:
        MPlatform = "Platform = XBox";
        break;
    case RENDER_HURRICANE:
        MPlatform = "Platform = Hurricane";
        break;
    }

    MString MFileVersion = MVersionDescripter + MString(" >> ") + 
        MSceneName + MString(" >> ") + 
        MPlatform + MString(" >> ") +
        MMyImmerseVersion + MString(" >> ") + 
        MMultiShaderVersion + MString(" >> ") + 
        MProduct;

    // Create a Extra Data of the Scene Name
    NiStringExtraData* pData = new NiStringExtraData( MFileVersion.asChar() );
    m_spScene->AddExtraData("Scene Name and Version", pData );

}
//---------------------------------------------------------------------------
void MyImmerse::ReparentScreenSpaceCameras(NiAVObject* pkObject)
{

    NiScreenSpaceCamera* pkCamera = 
        NiDynamicCast(NiScreenSpaceCamera, pkObject);

    if (pkCamera)
    {
        // Copy The children of the grand parent into the node of the camera scene
        
        // Get the parent
        NiNode* pkParent = pkObject->GetParent();
        if (pkParent)
        {
            // Get the Grand Parent
            NiNode* pkGrandParent = pkParent->GetParent();
            if (pkGrandParent)
            {
                // Check the Children
                for(int iLoop = 0; iLoop < (int)pkGrandParent->GetArrayCount(); iLoop++)
                {
                    // Copy each to the pkCamera scene node
                    NiAVObject* pkChild = pkGrandParent->GetAt(iLoop);
                    if((pkChild != NULL) && (pkChild != pkParent))
                    {
/*
                        NiTransform kChildT = pkChild->GetLocalTransform();
                        NiTransform kParent = pkParent->GetLocalTransform();
                        NiTransform kCamera = pkCamera->GetLocalTransform();

                        pkParent->GetLocalTransform().Invert(kParent);
                        pkCamera->GetLocalTransform().Invert(kCamera);
//                        pkParent->GetLocalTransform().Invert(kTemp);

//                        pkCamera->GetLocalTransform().Invert(kTemp);
                        kChildT = kCamera * kParent * kChildT;
                        
                        pkChild->SetTranslate(kChildT.m_Translate);
                        pkChild->SetRotate(kChildT.m_Rotate);
                        pkChild->SetScale(kChildT.m_fScale);
*/

                        pkCamera->GetScene()->AttachChild(pkChild);
                    }
                }
            }
        }


        // Get All Effects on all parents and apply to the camera scene
        NiNode* pkCurrent = pkParent;

        while(pkCurrent != NULL)
        {
            const NiDynamicEffectList& kEffects = pkCurrent->GetEffectList();

            NiTListIterator kIter = kEffects.GetHeadPos();
            while (kIter)
            {
                pkCamera->GetScene()->AttachEffect(kEffects.GetNext(kIter));
            }

            pkCurrent = pkCurrent->GetParent();
        }

        pkCamera->SetTranslate(NiPoint3::ZERO);
        pkCamera->SetScale(1.0f);
        pkCamera->SetRotate(NiMatrix3::IDENTITY);
        m_spScene->AttachChild(pkCamera);
    }


    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);

    if (pkNode)
    {
        // Check the Children
        for(int iLoop = 0; iLoop < (int)pkNode->GetArrayCount(); iLoop++)
        {
            NiAVObject* pkChild = pkNode->GetAt(iLoop);
            if(pkChild != NULL) 
            {
                ReparentScreenSpaceCameras(pkChild);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool MyImmerse::PostScriptProcess()
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedData = kFramework.GetSharedDataList();

    // Lock the shared data list so other thread don't use it
    kSharedData.Lock();

    NiSharedData* pkRBSD = 
        kSharedData.Get(NiGetSharedDataType(NiPS2ReadBackSharedData));

    if (pkRBSD)
    {
        NiPS2ReadBackSharedData* pkPS2ReadBackSD = (NiPS2ReadBackSharedData*)
            pkRBSD;

        NiPSX2ReadBackData* pData = pkPS2ReadBackSD->GetReadBackData();
        int iNumEntries = pkPS2ReadBackSD->GetNumEntries();
        
        if (iNumEntries > 0)
        {
            UpdateLKValues(m_spScene, iNumEntries, pData);
        }
    }

    kSharedData.Unlock();
    return true;
}
//---------------------------------------------------------------------------
void MyImmerse::UpdateLKValues(NiAVObject* pkObject, 
                                  int iNumEntries, NiPSX2ReadBackData* pData)
{
    // Find the Material property
    NiMaterialPropertyPtr pkMaterial = NiDynamicCast(NiMaterialProperty, 
        pkObject->GetProperty(NiProperty::MATERIAL));

    // Find the Texture property
    NiTexturingPropertyPtr pkTexture = NiDynamicCast(NiTexturingProperty, 
        pkObject->GetProperty(NiProperty::TEXTURING));

    if((pkTexture != NULL) && (pkMaterial != NULL))
    {
        // Scan the entries looking for a match with this texture
        for(int iEntry = 0; iEntry < iNumEntries; iEntry++)
        {
            if((pkMaterial->GetName() != NULL) &&
                (pData[iEntry].GetMaterialName() != NULL) &&
                (strcmp(pkMaterial->GetName(), pData[iEntry].GetMaterialName()) == 0))
            {
                UpdateTexturingProperty(pkTexture, &pData[iEntry]);

                UpdateMayaMaterial(&pData[iEntry]);
                break;
            }
        }
    }


    // Apply to all of the children
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if(pkNode != NULL)
    {
        for(int iLoop = 0; iLoop < (int)pkNode->GetArrayCount(); iLoop++)
        {
            if(pkNode->GetAt(iLoop) != NULL)
                UpdateLKValues(pkNode->GetAt(iLoop), iNumEntries, pData);
        }
    }
}
//---------------------------------------------------------------------------
void MyImmerse::UpdateTexturingProperty(NiTexturingProperty* pkTexture,
        NiPSX2ReadBackData* pData)
{
    // Replace the LK values for the Base Map
    if((pData->GetBaseL() != -1) &&
        (pData->GetBaseK() != -1))
    {
        assert(pkTexture->GetBaseMap() != NULL);
        pkTexture->GetBaseMap()->SetL(pData->GetBaseL());
        pkTexture->GetBaseMap()->SetK(pData->GetBaseK());
    }
    
    
    // Replace the LK values for the Dark Map
    if((pData->GetDarkL() != -1) &&
        (pData->GetDarkK() != -1))
    {
        assert(pkTexture->GetDarkMap() != NULL);
        pkTexture->GetDarkMap()->SetL(pData->GetDarkL());
        pkTexture->GetDarkMap()->SetK(pData->GetDarkK());
    }
    
    // Replace the LK values for the Detail Map
    if((pData->GetDetailL() != -1) &&
        (pData->GetDetailK() != -1))
    {
        assert(pkTexture->GetDetailMap() != NULL);
        pkTexture->GetDetailMap()->SetL(pData->GetDetailL());
        pkTexture->GetDetailMap()->SetK(pData->GetDetailK());
    }
    
    // Replace the LK values for the Gloss Map
    if((pData->GetGlossL() != -1) &&
        (pData->GetGlossK() != -1))
    {
        assert(pkTexture->GetGlossMap() != NULL);
        pkTexture->GetGlossMap()->SetL(pData->GetGlossL());
        pkTexture->GetGlossMap()->SetK(pData->GetGlossK());
    }
    
    // Replace the LK values for the Glow Map
    if((pData->GetGlowL() != -1) &&
        (pData->GetGlowK() != -1))
    {
        assert(pkTexture->GetGlowMap() != NULL);
        pkTexture->GetGlowMap()->SetL(pData->GetGlowL());
        pkTexture->GetGlowMap()->SetK(pData->GetGlowK());
    }
    
    
    // Check for the Decal Maps
    for(int iDecalLoop  = 0; iDecalLoop < pData->GetDecalCount(); iDecalLoop++)
    {
        if( (pData->GetDecalL(iDecalLoop) != -1) &&
            (pData->GetDecalK(iDecalLoop) != -1) )
        {
            assert(pkTexture->GetDecalMap(iDecalLoop) != NULL);
            pkTexture->GetDecalMap(iDecalLoop)->SetL(pData->GetDecalL(iDecalLoop));
            pkTexture->GetDecalMap(iDecalLoop)->SetK(pData->GetDecalK(iDecalLoop));
        }
    }
    
    // **** NOTE ****
    // THE PS2 DOES NOT SUPPORT BUMP MAPPING THAT IS WHY THERE
    // IS NO REFERENCES TO BUMP MAP L & K VALUES

}
//---------------------------------------------------------------------------
void MyImmerse::UpdateMayaMaterial(NiPSX2ReadBackData* pData)
{
    // Replace the LK values for the Base Map
    if((pData->GetBaseL() != -1) &&
        (pData->GetBaseK() != -1))
    {
        DtUpdateLAndKForMaterial(pData->GetMaterialName(), "Base", 
            pData->GetBaseL(), pData->GetBaseK() );
    }
    
    
    // Replace the LK values for the Dark Map
    if((pData->GetDarkL() != -1) &&
        (pData->GetDarkK() != -1))
    {
        DtUpdateLAndKForMaterial(pData->GetMaterialName(), "Dark", 
            pData->GetDarkL(), pData->GetDarkK() );
    }
    
    // Replace the LK values for the Detail Map
    if((pData->GetDetailL() != -1) &&
        (pData->GetDetailK() != -1))
    {
        DtUpdateLAndKForMaterial(pData->GetMaterialName(), "Detail", 
            pData->GetDetailL(), pData->GetDetailK() );
    }
    
    // Replace the LK values for the Gloss Map
    if((pData->GetGlossL() != -1) &&
        (pData->GetGlossK() != -1))
    {
        DtUpdateLAndKForMaterial(pData->GetMaterialName(), "Gloss", 
            pData->GetGlossL(), pData->GetGlossK() );
    }
    
    // Replace the LK values for the Glow Map
    if((pData->GetGlowL() != -1) &&
        (pData->GetGlowK() != -1))
    {
        DtUpdateLAndKForMaterial(pData->GetMaterialName(), "Glow", 
            pData->GetGlowL(), pData->GetGlowK() );
    }
    
    
    // Check for the Decal Maps
    for(int iDecalLoop  = 0; iDecalLoop < pData->GetDecalCount(); iDecalLoop++)
    {
        if( (pData->GetDecalL(iDecalLoop) != -1) &&
            (pData->GetDecalK(iDecalLoop) != -1) )
        {
            char pcDecalName[80];
            sprintf(pcDecalName,"Decal%d", iDecalLoop + 1);

            DtUpdateLAndKForMaterial(pData->GetMaterialName(), pcDecalName, 
                pData->GetDecalL(iDecalLoop), pData->GetDecalK(iDecalLoop) );
        }
    }
    
}
//---------------------------------------------------------------------------
bool MyImmerse::HandleScriptResults(NiBatchExecutionResult* pkResults,
                                        NiScriptInfo* pkScript)
{
    bool bSuccessful = true;
    NiString strResults = "The converter encountered the following errors: \n";

    if (!pkResults)
    {
        bSuccessful = false;
        strResults += "Invalid Batch Execution Result.\n";
    }
    else if (pkResults && !pkResults->WasSuccessful())
    {
        bSuccessful = false;
        unsigned int ui = 0;

        for (ui = 0; ui < pkResults->m_pkPluginResults.GetSize(); 
            ui++)
        {
            NiExecutionResult* pkExecResult = 
                pkResults->m_pkPluginResults.GetAt(ui);
            if (pkExecResult && pkExecResult->m_eReturnCode != 
                NiExecutionResult::EXECUTE_SUCCESS)
            {
                NiPluginInfo* pkInfo = pkScript->GetPluginInfoAt(ui);
                if (pkInfo)
                {
                    strResults += pkInfo->GetName() + " was not successful.\n";
                }
                else
                {
                    strResults += "Plugin #";
                    strResults += ui;
                    strResults += " is not a valid Plugin\n";
                }
            }
        }
    }

    if (!bSuccessful)
    {
        NiMessageBox((const char*) strResults, "Export Failure");
    }
    
    return bSuccessful;
}
//---------------------------------------------------------------------------
NiScriptInfo* MyImmerse::GetViewerScript()
{
    // Create the Default Scripts just to make sure they haven't been deleted
    CreateDefaultViewerScripts();

    NiScriptTemplateManager* pkManager = 
        NiScriptTemplateManager::GetInstance();


    int iCurrentViewer = gExport.m_iViewer;

    // Default to Scene Viewer if we arn't viewing a character
    if (!m_bExportingCharacter && (gExport.m_iViewer == VIEWER_KFMVIEWER))
    {
        DtExt_Err("Warning: The scene contains no characters. Using Scene Viewer instead of the Animation Tool to view the scene.");
        iCurrentViewer = VIEWER_SCENEIMMERSE;
    }

    switch(iCurrentViewer)
    {
    case VIEWER_DX8:
        return pkManager->GetScript("Viewer_Script_DX8");
        break;
    case VIEWER_DX9:
        return pkManager->GetScript("Viewer_Script_DX9");
        break;
    case VIEWER_KFMVIEWER:
        return pkManager->GetScript("Viewer_Script_KFM");
        break;
    case VIEWER_SCENEIMMERSE:
        return pkManager->GetScript("Viewer_Script_Scene_Viewer");
        break;
    case VIEWER_PS2:
        return pkManager->GetScript("Viewer_Script_PS2");
        break;
    case VIEWER_GAME_CUBE:
        return pkManager->GetScript("Viewer_Script_GameCube");
        break;
    case VIEWER_XB0X:
        return pkManager->GetScript("Viewer_Script_XBox");
        break;
    default:
        assert(false);
        break;
    }

    return NULL;
}
//---------------------------------------------------------------------------
void MyImmerse::RemoveExportPluginsForViewOnly(NiScriptInfo* pkScriptInfo)
{
    NiTPtrSet<NiPluginInfoPtr>& kInfo = pkScriptInfo->GetPluginSet();

    // Loop Backwords because we are removing
    for(int iLoop = ((int)kInfo.GetSize() - 1); iLoop >= 0; iLoop--)
    {
        if(kInfo.GetAt(iLoop)->GetType() == "EXPORT")
        {
            pkScriptInfo->RemovePlugin(kInfo.GetAt(iLoop));
        }
    }
}
//---------------------------------------------------------------------------
NiScriptInfo* MyImmerse::SeperateFinalExportScripts(
        NiScriptInfo* pkScriptInfo)
{
    // Find the last export script
    NiTPtrSet<NiPluginInfoPtr>& kInfo = pkScriptInfo->GetPluginSet();

    // Look for the empty List
    if(kInfo.GetSize() == 0)
        return NULL;

    // Look for No ending Export
    if(kInfo.GetAt(kInfo.GetSize() - 1)->GetType() != "EXPORT")
        return NULL;

    // Loop Backwords Looking for the first non export
    int iFirstEndExport;
    for(iFirstEndExport = ((int)kInfo.GetSize() - 1); 
        (iFirstEndExport >= 0) && (kInfo.GetAt(iFirstEndExport)->GetType() == "EXPORT"); 
        iFirstEndExport--)
    {
    }

    NiScriptInfo* pkExportScript = new NiScriptInfo;

    // Copy the Final Export Plugins
    int iLoop;
    for(iLoop = ++iFirstEndExport; iLoop < (int)kInfo.GetSize(); iLoop++)
    {
        pkExportScript->AddPluginInfo(kInfo.GetAt(iLoop));
    }

    // Remove the End Export Plugins from the original script
    for(iLoop = kInfo.GetSize()-1; iLoop >= iFirstEndExport; iLoop--)
    {
        kInfo.RemoveAt(iLoop);
    }

    return pkExportScript;
}
//---------------------------------------------------------------------------
void MyImmerse::CreateDefaultViewerScripts()
{
    NiScriptTemplateManager* pkManager = NiScriptTemplateManager::GetInstance();

    char pcMayaLocation[MAX_PATH];

    // Get the location of maya and convert the directory seperators
    strcpy(pcMayaLocation, getenv("MAYA_LOCATION"));
    MyiTexture::ReplaceChar(pcMayaLocation, '/', '\\');

    strcat(pcMayaLocation, "\\bin\\Plug-ins\\Gamebryo Scripts\\");

    for(int iLoop = VIEWER_DX8; iLoop <= VIEWER_XB0X; iLoop++)
    {
        NiScriptInfo* pkViewerScript = NULL;
        NiPlugin* pkViewerPlugin = NULL;
        NiString strFilePath(pcMayaLocation);
 
        
        switch(iLoop)
        {
        case VIEWER_DX8:
            if (pkManager->GetScript("Viewer_Script_DX8") == NULL)
            {
                pkViewerPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiSceneViewerDX8Plugin");
                pkViewerScript = new NiScriptInfo;
                pkViewerScript->SetName("Viewer_Script_DX8");
                strFilePath += "Viewer_Script_X8.script";
            }
            break;
        case VIEWER_DX9:
            if (pkManager->GetScript("Viewer_Script_DX9") == NULL)
            {
                pkViewerPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiSceneViewerDX9Plugin");
                pkViewerScript = new NiScriptInfo;
                pkViewerScript->SetName("Viewer_Script_DX9");
                strFilePath += "Viewer_Script_X9.script";
            }
            break;
        case VIEWER_KFMVIEWER:
            if (pkManager->GetScript("Viewer_Script_KFM") == NULL)
            {
                pkViewerPlugin = NiPluginManager::GetInstance()->GetPluginByClass("KFMViewerPlugin");
                pkViewerScript = new NiScriptInfo;
                pkViewerScript->SetName("Viewer_Script_KFM");
                strFilePath += "Viewer_Script_KFM.script";
            }
            break;
        case VIEWER_SCENEIMMERSE:
            if (pkManager->GetScript("Viewer_Script_Scene_Viewer") == NULL)
            {
                pkViewerPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NIFViewerPlugin");
                pkViewerScript = new NiScriptInfo;
                pkViewerScript->SetName("Viewer_Script_Scene_Viewer");
                strFilePath += "Viewer_Script_Scene_Viewer.script";
            }
            break;
        case VIEWER_PS2:
            if (pkManager->GetScript("Viewer_Script_PS2") == NULL)
            {
                pkViewerPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiPS2ViewerPlugin");
                pkViewerScript = new NiScriptInfo;
                pkViewerScript->SetName("Viewer_Script_PS2");
                strFilePath += "Viewer_Script_PS2.script";
            }
            break;
        case VIEWER_GAME_CUBE:
            if (pkManager->GetScript("Viewer_Script_GameCube") == NULL)
            {
                pkViewerPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiNGCViewerPlugin");
                pkViewerScript = new NiScriptInfo;
                pkViewerScript->SetName("Viewer_Script_GameCube");
                strFilePath += "Viewer_Script_GameCube.script";
            }
            break;
        case VIEWER_XB0X:
            if (pkManager->GetScript("Viewer_Script_XBox") == NULL)
            {
                pkViewerPlugin = NiPluginManager::GetInstance()->GetPluginByClass("NiXBoxViewerPlugin");
                pkViewerScript = new NiScriptInfo;
                pkViewerScript->SetName("Viewer_Script_XBox");
                strFilePath += "Viewer_Script_XBox.script";
            }
            break;
        default:
            assert(false);
            break;
        }
        
        if(pkViewerPlugin != NULL)
        {
            pkViewerScript->AddPluginInfo(pkViewerPlugin->GetDefaultPluginInfo());
        
            pkViewerScript->SetFile(strFilePath);
            pkViewerScript->SetType("VIEWER");
        
            pkManager->WriteScript(pkViewerScript, strFilePath, false);

            /// Add a script to the list of known scripts, 
            pkManager->AddScript(pkViewerScript, true, false);
        }
    }
}

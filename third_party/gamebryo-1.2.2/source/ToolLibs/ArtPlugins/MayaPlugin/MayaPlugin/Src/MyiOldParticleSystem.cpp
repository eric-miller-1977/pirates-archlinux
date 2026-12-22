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
MyiOldParticleSystem::MyiOldParticleSystem(int iEmitterID, int iParticlesID, 
    MyiMaterialManager* pkMaterialManager, 
    MyiTextureManager* pkTextureManager)
{
    m_fWorldTranslateX = 0.0f;
    m_fWorldTranslateY = 0.0f; 
    m_fWorldTranslateZ = 0.0f;
    m_fWorldRotateX = 0.0f;
    m_fWorldRotateY = 0.0f;
    m_fWorldRotateZ = 0.0f;

    m_bFail = false;

    m_pMDtEmitter = NULL;
    m_pMDtParticles = NULL;

    if( iEmitterID >= 0)
    {
        m_iPSystemEmitterID = iEmitterID;
        m_pMDtEmitter = gParticleSystemManager.GetEmitter( m_iPSystemEmitterID );
        
        assert(m_pMDtEmitter != NULL);
        
        m_iPSystemParticlesID = gParticleSystemManager.GetParticles(m_pMDtEmitter->m_MObjectParticles);

        // Check to see if we can't find particles
        if(m_iPSystemParticlesID < 0)
        {
            // Echo to the Output Window
            DtExt_Err("WARNING: Failed to Create Particle System. Emitter is not linked to particles. Emitter::%s\n", m_pMDtEmitter->m_szName);
            m_bFail = true;
            return;
        }
        
        m_pMDtParticles = gParticleSystemManager.GetParticles(m_iPSystemParticlesID);
    }
    else
    {
        m_iPSystemParticlesID = iParticlesID;
        m_pMDtParticles = gParticleSystemManager.GetParticles(m_iPSystemParticlesID);

        assert(m_pMDtParticles != NULL);

        m_iPSystemEmitterID = gParticleSystemManager.GetEmitter(m_pMDtParticles->m_MObjectEmitter);

        // Check to see if we can't find an Emitter
        if(m_iPSystemEmitterID < 0)
        {
            DtExt_Err("WARNING: Failed to Create Particle System. Particles is not linked to Emitter. Particles::%s\n", m_pMDtParticles->m_szName);
            m_bFail = true;
            return;
        }

        m_pMDtEmitter = gParticleSystemManager.GetEmitter( m_iPSystemEmitterID );
    }


    InitializeWorldVariables();

    //
    // Construct the particles.
    //
    int iNumParticles = (int)m_pMDtParticles->m_fMaxCount;

        // CHECK FOR INVALID NUMBER OF PARTICLES
    if(iNumParticles < 0)
    {
        DtExt_Err("Error:: Particles:%s has an invalid Max Count of %d using a default of 100\n", 
            m_pMDtParticles->m_szName, m_pMDtParticles->m_fMaxCount);

        iNumParticles = 100;
    }


        // CREATE A Controller
    m_pParticleSystemController = new NiParticleSystemController;

    // Create the Particles
    if(!CreateGeometryParticles(iNumParticles))
    {
        CreateAutoNormalParticles(iNumParticles);
    }

    // 
    // Set particle system data and properties
    //
    m_pParticleSystemController->SetTarget(m_pParticles);



    //
    // Start, end, and emit-stop times
    //
    SetControllerTimes();

    switch(m_pMDtParticles->m_lLifespanMode)
    {
    case kMDtParticles::LIVE_FOREVER:
        m_pParticleSystemController->SetLifeSpan(NI_INFINITY);
        break;

    case kMDtParticles::CONSTANT:
        m_pParticleSystemController->SetLifeSpan(m_pMDtParticles->m_fLifespan);
        break;

    case kMDtParticles::RANDOM_RANGE:
        m_pParticleSystemController->SetLifeSpan(m_pMDtParticles->m_fLifespan);
        m_pParticleSystemController->SetLifeSpanVar(m_pMDtParticles->m_fLifespanRandom);
        break;

    case kMDtParticles::LIFESPAN_PP_ONLY:
        DtExt_Err("Error:: Particles %s has Lifespan Mode Lifespan PP Only is unsupported\n", m_pMDtParticles->m_szName );
        m_pParticleSystemController->SetLifeSpan(NI_INFINITY);
        break;

    default:
        DtExt_Err("Error:: Particles %s has an invalid Lifespan Mode\n", m_pMDtParticles->m_szName );
        m_pParticleSystemController->SetLifeSpan(NI_INFINITY);
        break;
    }


    // Set the birth rate
    m_pParticleSystemController->SetBirthRate(m_pMDtEmitter->m_fParticlesPerSecond);
    m_pParticleSystemController->SetUseBirthRate(true);

    //
    // Initialize the emitter's diminsions
    //
    m_pParticleSystemController->SetEmitterHeight(0.0f); 
    m_pParticleSystemController->SetEmitterWidth(0.0f); 
    m_pParticleSystemController->SetEmitterDepth(0.0f); 


    switch(m_pMDtEmitter->m_lEmitterType)
    {
    case kMDtEmitter::DIRECTIONAL:
        CreateDirectional();
        break;
    case kMDtEmitter::OMNI:
        CreateOmni();
        break;
    case kMDtEmitter::CURVE:
        CreateSurface();
        break;
    case kMDtEmitter::SURFACE:
        CreateCurve();
        break;
    case kMDtEmitter::VOLUME:
        CreateVolume();
        break;
    default:
        DtExt_Err("Error:: Emitter %s has an invalid Emitter Type\n", m_pMDtEmitter->m_szName );
    }


    // Create the Material and Texture used by the particles
    CreateMaterialAndTexture(pkMaterialManager, pkTextureManager);



    // 
    // Set particle size
    //
    switch(m_pMDtParticles->m_lParticleRenderType)
    {
    case kMDtParticles::SPRITES:

        if((m_pMDtParticles->m_fSpriteScaleX == 0.0f) ||
           (m_pMDtParticles->m_fSpriteScaleY == 0.0f))
        {
            DtExt_Err("Error:: Particles %s has a Zero Sprite Scale. X:%d Y:%d  Sprite Scale is being defaulted to 1.0.\n",
                        m_pMDtParticles->m_szName, 
                        m_pMDtParticles->m_fSpriteScaleX, 
                        m_pMDtParticles->m_fSpriteScaleY );
    
            m_pMDtParticles->m_fSpriteScaleX = 1.0f;
            m_pMDtParticles->m_fSpriteScaleY = 1.0f;
        }

        m_pParticleSystemController->SetInitialSize(m_pMDtParticles->m_fSpriteScaleX * gExport.m_fLinearUnitMultiplier);


        if(m_pMDtParticles->m_fSpriteScaleX != m_pMDtParticles->m_fSpriteScaleY)
            DtExt_Err("Error:: Particles %s has different 'Sprite Scale X' and 'Sprite Scale Y'. NDL only supports uniform particle size.\n", m_pMDtParticles->m_szName );
        break;
    case kMDtParticles::POINTS:
    case kMDtParticles::MULTIPOINT:
    case kMDtParticles::MULTISTREAK:
    case kMDtParticles::NUMERIC:
    case kMDtParticles::SPHERES:
    case kMDtParticles::STREAK:
    case kMDtParticles::BLOBBY_SURFACE:
    case kMDtParticles::CLOUD:
    case kMDtParticles::TUBE:
        DtExt_Err("Error:: Particles %s has an Unsupported Particle Render Type within NDL. Only 'Sprites' are supported\n", m_pMDtParticles->m_szName );
        m_pParticleSystemController->SetInitialSize(1.0f);

        break;
    default:
        DtExt_Err("Error:: Particles %s has an invalid Render Type\n", m_pMDtParticles->m_szName );
        m_pParticleSystemController->SetInitialSize(1.0f);
        break;
    }



    //
    // Application will immediately start animation, 
    // which will loop continuously
    //
    m_pParticleSystemController->SetAnimType(NiTimeController::APP_INIT);
    m_pParticleSystemController->Start();


        // Create the Forces which act on this Particle sytsem
    CreateForces();


    CreateColliders();

    // Handle Particle Animations
    CheckForAnimatedColor();

    CheckForGrowFade();

    CheckForRotation();

    // Check for the updating per frame extra attribute
    
    bool bValue;
    MFnDagNode dgNode(m_pMDtEmitter->m_MObjectEmitter);

    if(GetExtraAttribute(dgNode, "Ni_ComputeDynamicBoundsPerFrame", true, bValue))
        m_pParticleSystemController->SetComputeDynamicBoundPerFrame(bValue);

    // Handle initializing the static bounds
    if(!m_pParticleSystemController->GetComputeDynamicBoundPerFrame())
        m_pParticleSystemController->ComputeStaticTargetBound();
}
//---------------------------------------------------------------------------
MyiOldParticleSystem::MyiOldParticleSystem()
{
    m_bFail = false;
    m_iPSystemEmitterID = -1;
    m_iPSystemParticlesID = -1;
}
//---------------------------------------------------------------------------
MyiOldParticleSystem::~MyiOldParticleSystem()
{
}
//---------------------------------------------------------------------------
int MyiOldParticleSystem::GetParticleSystemEmitterID()
{
    return m_iPSystemEmitterID;
}
//---------------------------------------------------------------------------
int MyiOldParticleSystem::GetParticleSystemParticlesID()
{
    return m_iPSystemParticlesID;
}
//---------------------------------------------------------------------------
NiParticleSystemController *MyiOldParticleSystem::GetParticleSystemController()
{
    return m_pParticleSystemController;
}
//---------------------------------------------------------------------------
NiParticles* MyiOldParticleSystem::GetParticles()
{
    return m_pParticles;
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateDirectional()
{
    // Set Particle Declination
    NiPoint3 Direction(m_pMDtEmitter->m_fDirectionX,
                       m_pMDtEmitter->m_fDirectionY,
                       m_pMDtEmitter->m_fDirectionZ);


    Direction.Unitize();

    float fDeclination = NiACos(Direction.Dot(NiPoint3(0.0f, 0.0f, 1.0f)));

    m_pParticleSystemController->SetDeclination(fDeclination);

    m_pParticleSystemController->SetDeclinationVar(m_pMDtEmitter->m_fSpread * NI_HALF_PI);

    // Set the Particle Planar Angle
    NiPoint3 XYProjection(Direction.x, Direction.y, 0.0f);

    XYProjection.Unitize();

    float fPlanar = NiACos(XYProjection.Dot(NiPoint3(1.0f, 0.0f, 0.0f)));

    if(XYProjection.y < 0.0)
        fPlanar = -fPlanar;

    m_pParticleSystemController->SetPlanarAngle(fPlanar);

    m_pParticleSystemController->SetPlanarAngleVar(m_pMDtEmitter->m_fSpread * NI_HALF_PI);

    // Set the particles speed
    m_pParticleSystemController->SetSpeed(
        m_pMDtEmitter->m_fSpeed * gExport.m_fLinearUnitMultiplier);

    m_pParticleSystemController->SetSpeedVar(m_pMDtEmitter->m_fSpeedRandom * 
        gExport.m_fLinearUnitMultiplier);

}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateOmni()
{
    // Set Particle direction

    m_pParticleSystemController->SetDeclination(0.0f);
    m_pParticleSystemController->SetDeclinationVar(NI_TWO_PI);

    m_pParticleSystemController->SetPlanarAngle(0.0f);
    m_pParticleSystemController->SetPlanarAngleVar(NI_TWO_PI);


    // Set the particles speed
    m_pParticleSystemController->SetSpeed(m_pMDtEmitter->m_fSpeed *
        gExport.m_fLinearUnitMultiplier);

    m_pParticleSystemController->SetSpeedVar(m_pMDtEmitter->m_fSpeedRandom *
        gExport.m_fLinearUnitMultiplier);
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateSurface()
{
    DtExt_Err("Error:: Emitter %s has an unsupported Emitter Type: CURVE\n", m_pMDtEmitter->m_szName );
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateCurve()
{
    DtExt_Err("Error:: Emitter %s has an unsupported Emitter Type: SURFACE\n", m_pMDtEmitter->m_szName );
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateVolume()
{
    //
    // Initialize the emitter's diminsions
    //
    m_pParticleSystemController->SetEmitterHeight(m_pMDtEmitter->m_fScaleY * 
        2.0f * gExport.m_fLinearUnitMultiplier); 
    m_pParticleSystemController->SetEmitterWidth(m_pMDtEmitter->m_fScaleX * 
        2.0f * gExport.m_fLinearUnitMultiplier); 
    m_pParticleSystemController->SetEmitterDepth(m_pMDtEmitter->m_fScaleZ * 
        2.0f * gExport.m_fLinearUnitMultiplier); 


    // Set Particle Declination
    NiPoint3 Direction(m_pMDtEmitter->m_fDirectionX,
                       m_pMDtEmitter->m_fDirectionY,
                       m_pMDtEmitter->m_fDirectionZ);


    Direction.Unitize();

    // The declination will be the Angular difference between the Direction vector
    // and the Z axis

    float fDeclination = NiACos(Direction.Dot(NiPoint3(0.0f, 0.0f, 1.0f)));

    m_pParticleSystemController->SetDeclination(fDeclination);

        // Set the Declination Variation Making sure we don't divide by zero
    if( (m_pMDtEmitter->m_fDirectionalSpeed <= 0.0f) ||
        (m_pMDtEmitter->m_fRandomDirection / m_pMDtEmitter->m_fDirectionalSpeed) >= NI_PI)
    {
        m_pParticleSystemController->SetDeclinationVar(NI_PI);
    }
    else
    {
        m_pParticleSystemController->SetDeclinationVar( m_pMDtEmitter->m_fRandomDirection / 
                                                        m_pMDtEmitter->m_fDirectionalSpeed );
    }

    // Set the Particle Planar Angle
    NiPoint3 XYProjection(Direction.x, Direction.y, 0.0f);

    XYProjection.Unitize();

    // The planar angle will be the difference between the Direction vector projectected
    // on the XY plane and X axis

    float fPlanar = NiACos(XYProjection.Dot(NiPoint3(1.0f, 0.0f, 0.0f)));

    // Since the planar calculation only indicates the angle and not it's direction we
    // need to see if the rotation is positive or negative. When the direction vector 
    // is below the XZ plane the rotation will be negative.

    if(XYProjection.y < 0.0)
        fPlanar = -fPlanar;

    m_pParticleSystemController->SetPlanarAngle(fPlanar);


        // Set the Planar Angle Variation Making sure we don't divide by zero
    if( (m_pMDtEmitter->m_fDirectionalSpeed <= 0.0f) ||
        (m_pMDtEmitter->m_fRandomDirection / m_pMDtEmitter->m_fDirectionalSpeed) >= NI_PI)
    {
        m_pParticleSystemController->SetPlanarAngleVar(NI_PI);
    }
    else
    {
        m_pParticleSystemController->SetPlanarAngleVar( m_pMDtEmitter->m_fRandomDirection / 
                                                        m_pMDtEmitter->m_fDirectionalSpeed );
    }

    // Set the particles speed
    m_pParticleSystemController->SetSpeed(m_pMDtEmitter->m_fDirectionalSpeed *
        gExport.m_fLinearUnitMultiplier);
    m_pParticleSystemController->SetSpeedVar(m_pMDtEmitter->m_fSpeedRandom *
        gExport.m_fLinearUnitMultiplier);

}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateForces()
{
    float fWorldTranslateX;
    float fWorldTranslateY;
    float fWorldTranslateZ;
    float fWorldRotateX;
    float fWorldRotateY;
    float fWorldRotateZ;

    int iComponentID = gMDtObjectFindComponentID(ETypeParticles, m_iPSystemEmitterID);
    gMDtObjectGetWorldTranslate(iComponentID, &fWorldTranslateX, &fWorldTranslateY, &fWorldTranslateZ);
    gMDtObjectGetWorldRotation(iComponentID, &fWorldRotateX, &fWorldRotateY, &fWorldRotateZ);

    for( int iLoop = 0; iLoop < m_pMDtParticles->GetNumFields(); iLoop++)
    {
        kMDtField Field;
        NiGravity* pGravity;

        // Create the Specific type of field
        kMDtGravityField GravityField;
        kMDtRadialField RadialField;

        Field.Load(m_pMDtParticles->GetField(iLoop));

        switch(Field.m_lFieldType)
        {
        case kMDtField::GravityType:
            {
                GravityField.Load(m_pMDtParticles->GetField(iLoop));

                GravityField.ScaleForLinearUnits(gExport.m_fLinearUnitMultiplier);
                
                // Create the Gravity controller and set the proper values
                pGravity = new NiGravity;
                
                pGravity->SetType(NiGravity::FORCE_PLANAR);
                
                
                
                NiPoint3 InitialDir(GravityField.m_fDirectionX, 
                                    GravityField.m_fDirectionY, 
                                    GravityField.m_fDirectionZ);
                NiPoint3 FinalDir;
                
                // Create the Rotations from Degrees
                NiMatrix3 XRotation = NiMatrix3::IDENTITY;
                XRotation.MakeXRotation(fWorldRotateX - GravityField.m_fWorldRotateX);
                
                NiMatrix3 YRotation = NiMatrix3::IDENTITY;
                YRotation.MakeYRotation(fWorldRotateY - GravityField.m_fWorldRotateY);
                
                NiMatrix3 ZRotation = NiMatrix3::IDENTITY;
                ZRotation.MakeZRotation(fWorldRotateZ - GravityField.m_fWorldRotateZ);
                
                // Create the Normal and the Constant
                NiMatrix3 FullRotation = (ZRotation * YRotation * XRotation);
                NiMatrix3::TransformVertices(FullRotation, NiPoint3::ZERO, 1, &InitialDir, &FinalDir);
                
                
                pGravity->SetDir(FinalDir);
                
                pGravity->SetStrength(GravityField.m_fMagnitude);
                
                pGravity->SetDecay(GravityField.m_fAttenuation);
                
                pGravity->AddToTarget(m_pParticleSystemController);
            }
            break;
        case kMDtField::RadialType:

            RadialField.Load(m_pMDtParticles->GetField(iLoop));

            RadialField.ScaleForLinearUnits(gExport.m_fLinearUnitMultiplier);

            // Create the Gravity controller and set the proper values
            pGravity = new NiGravity;

            pGravity->SetType(NiGravity::FORCE_SPHERICAL);

            pGravity->SetPos(NiPoint3(  RadialField.m_fWorldTranslateX - fWorldTranslateX,
                                        RadialField.m_fWorldTranslateY - fWorldTranslateY,
                                        RadialField.m_fWorldTranslateZ - fWorldTranslateZ));

            // Radial Magnitude points out and we are oppisite
            pGravity->SetStrength(-RadialField.m_fMagnitude);

            pGravity->SetDecay(RadialField.m_fAttenuation);

            pGravity->AddToTarget(m_pParticleSystemController);
            break;
        default:
            printf("Error:: Cannot Create Force for Field: %s the field is an unsupported type.\n",
                    Field.m_szName );
        }

    }


}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateColliders()
{
    
    for( int iLoop = 0; iLoop < m_pMDtParticles->GetNumColliders(); iLoop++)
    {
        kMDtCollider MDtCollider;

        if( MDtCollider.Load(m_pMDtParticles->m_MObjectParticles, iLoop) )
        {
            MDtCollider.ScaleForLinearUnits(gExport.m_fLinearUnitMultiplier);

            if(MDtCollider.m_fRadius > 0.0f)
            {
                CreateSphericalCollider(&MDtCollider);
            }
            else
            {
                CreatePlanarCollider(&MDtCollider);
            }
        }
    }
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateSphericalCollider(kMDtCollider* pCollider)
{
    // Find the location of the particles
    int iComponentID = gMDtObjectFindComponentID(ETypeParticles, m_iPSystemParticlesID);
    float fWorldTX;
    float fWorldTY;
    float fWorldTZ;

    float fWorldRX;
    float fWorldRY;
    float fWorldRZ;

    gMDtObjectGetWorldTranslate(iComponentID, &fWorldTX, &fWorldTY, &fWorldTZ);
    gMDtObjectGetWorldRotation(iComponentID, &fWorldRX, &fWorldRY, &fWorldRZ);

    // Create Specherical collider
    NiSphericalCollider* pNewCollider = new NiSphericalCollider;
                
    // Find the World Translation between the collider and the Emitter
    NiPoint3 WorldTranslate(pCollider->m_fWorldTranslateX - fWorldTX, 
                            pCollider->m_fWorldTranslateY - fWorldTY, 
                            pCollider->m_fWorldTranslateZ - fWorldTZ);


    // Convert the World Position into the Emitter space
    NiMatrix3 XRotation = NiMatrix3::IDENTITY;
    XRotation.MakeXRotation(fWorldRX);

    NiMatrix3 YRotation = NiMatrix3::IDENTITY;
    YRotation.MakeYRotation(fWorldRY);

    NiMatrix3 ZRotation = NiMatrix3::IDENTITY;
    ZRotation.MakeZRotation(fWorldRZ);

    // Create the Normal and the Constant
    NiMatrix3 FullRotation = (ZRotation * YRotation * XRotation);
    NiPoint3 LocalTranslate = FullRotation * WorldTranslate;

    pNewCollider->SetPos(LocalTranslate);
                
    pNewCollider->SetBounce(pCollider->m_fResilience);


    float fDelta = pCollider->m_fWorldScaleX * 0.001f;
    if (!NiOptimize::CloseTo(pCollider->m_fWorldScaleX, pCollider->m_fWorldScaleY, fDelta) ||
        !NiOptimize::CloseTo(pCollider->m_fWorldScaleY, pCollider->m_fWorldScaleZ, fDelta) ||
        !NiOptimize::CloseTo(pCollider->m_fWorldScaleX, pCollider->m_fWorldScaleZ, fDelta))
    {
        DtExt_Err("Error:: Spherical Colliders only support uniform scale. Object Name:: %s\n", pCollider->m_szName);
    }

    // Just use the X because we only support uniform scale
    pNewCollider->SetRadius(pCollider->m_fRadius * pCollider->m_fWorldScaleX);
                
    pNewCollider->AddToTarget(m_pParticleSystemController);
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreatePlanarCollider(kMDtCollider* pCollider)
{
    int iComponentID = gMDtObjectFindComponentID(ETypeParticles, m_iPSystemParticlesID);
    float fWorldTX;
    float fWorldTY;
    float fWorldTZ;

    float fWorldRX;
    float fWorldRY;
    float fWorldRZ;

    gMDtObjectGetWorldTranslate(iComponentID, &fWorldTX, &fWorldTY, &fWorldTZ);
    gMDtObjectGetWorldRotation(iComponentID, &fWorldRX, &fWorldRY, &fWorldRZ);

    // Create Planar Collider
    NiPlanarCollider* pNewCollider = new NiPlanarCollider;
            
    
    // Find the World Translation between the collider and the Emitter
    NiPoint3 kWorldOffset(pCollider->m_fWorldTranslateX - fWorldTX, 
                            pCollider->m_fWorldTranslateY - fWorldTY, 
                            pCollider->m_fWorldTranslateZ - fWorldTZ);


    // Convert the World Position into the Emitter space
    NiMatrix3 XRotation = NiMatrix3::IDENTITY;
    XRotation.MakeXRotation(fWorldRX);

    NiMatrix3 YRotation = NiMatrix3::IDENTITY;
    YRotation.MakeYRotation(fWorldRY);

    NiMatrix3 ZRotation = NiMatrix3::IDENTITY;
    ZRotation.MakeZRotation(fWorldRZ);

    // Create the Normal and the Constant
    NiMatrix3 kParticleWorldRotation = (ZRotation * YRotation * XRotation);


        // Create the Rotations 
    NiMatrix3 kColliderWorldRotation = pCollider->m_kWorldRotationMatrix;

    // Create the Normal and the Constant
    NiPoint3 LocalTranslate = kParticleWorldRotation * kWorldOffset;

    pNewCollider->SetPos(LocalTranslate);
                
    pNewCollider->SetWidth(pCollider->m_fWidth * pCollider->m_fWorldScaleX);
    pNewCollider->SetHeight(pCollider->m_fHeight * pCollider->m_fWorldScaleZ);
                
    pNewCollider->SetBounce(pCollider->m_fResilience);

    NiPoint3 XVector(1.0f, 0.0f, 0.0f);
    NiPoint3 YVector(0.0f, 1.0f, 0.0f);
    NiPoint3 ZVector(0.0f, 0.0f, 1.0f);

    // Planes Start with the normal pointing up the Y Axis
    NiPoint3 Normal(0.0f, 1.0f, 0.0f);

    Normal = kParticleWorldRotation * (kColliderWorldRotation.Inverse() * YVector);
    float fConstant = Normal * kWorldOffset;

    pNewCollider->SetPlane(Normal, fConstant);

    NiPoint3 RotatedX = kParticleWorldRotation * (kColliderWorldRotation.Inverse() * XVector);
    pNewCollider->SetXVec(RotatedX);

    NiPoint3 RotatedY = kParticleWorldRotation * (kColliderWorldRotation.Inverse() * ZVector);
    pNewCollider->SetYVec(RotatedY);


    pNewCollider->AddToTarget(m_pParticleSystemController);
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::InitializeWorldVariables()
{
    int iComponentID = gMDtObjectFindComponentID(ETypeEmitter, m_iPSystemEmitterID);

    gMDtObjectGetWorldTranslate(iComponentID, &m_fWorldTranslateX, &m_fWorldTranslateY, &m_fWorldTranslateZ);
    gMDtObjectGetWorldRotation(iComponentID, &m_fWorldRotateX, &m_fWorldRotateY, &m_fWorldRotateZ);

    m_fWorldTranslateX *= gExport.m_fLinearUnitMultiplier;
    m_fWorldTranslateY *= gExport.m_fLinearUnitMultiplier;
    m_fWorldTranslateZ *= gExport.m_fLinearUnitMultiplier;
}
//---------------------------------------------------------------------------
bool MyiOldParticleSystem::CreateMultiTexture(  int iMaterialID,
    MyiTextureManager* pkTextureManager,
    NiTexturingProperty *&pTexturingProperty,
    bool &bNeedsAlphaProperty)
{

    if (!DtExt_MtlHasTextuesByID(iMaterialID))
        return false;

    CreateMultiTextureForType(iMaterialID, pkTextureManager, 
        pTexturingProperty, "color", bNeedsAlphaProperty);

    CreateMultiTextureForType(iMaterialID,pkTextureManager, 
        pTexturingProperty, "DarkMap", bNeedsAlphaProperty);

    CreateMultiTextureForType(iMaterialID, pkTextureManager, 
        pTexturingProperty, "DetailMap", bNeedsAlphaProperty);

    CreateMultiTextureForType(iMaterialID, pkTextureManager,
        pTexturingProperty, "Decal1Map", bNeedsAlphaProperty);

    CreateMultiTextureForType(iMaterialID, pkTextureManager, 
        pTexturingProperty, "Decal2Map", bNeedsAlphaProperty);

    CreateMultiTextureForType(iMaterialID, pkTextureManager, 
        pTexturingProperty, "GlowMap", bNeedsAlphaProperty);

    CreateMultiTextureForType(iMaterialID, pkTextureManager, 
        pTexturingProperty, "GlossMap", bNeedsAlphaProperty);

    CreateMultiTextureForType(iMaterialID, pkTextureManager, 
        pTexturingProperty, "BumpMap", bNeedsAlphaProperty);

    return true;
}
//---------------------------------------------------------------------------
bool MyiOldParticleSystem::CreateMultiTextureForType(  int iMaterialID,
    MyiTextureManager* pkTextureManager,
    NiTexturingProperty *&pTexturingProperty,
    char *szType,
    bool &bNeedsAlphaProperty)
{
    int iTextureID;
    if (!DtTextureGetIDMulti( iMaterialID, szType, &iTextureID ))
    {
        assert(0);
        return false;
    }

    if (iTextureID < 0)
    {
        //? pMultiTextureProperty = NULL;
        return true;
    }

    char *pTextureName;
    if (!DtTextureGetNameID(iTextureID,&pTextureName))
    {
        assert(0);
        return false;
    }


    // Assign the Texture to our NiTexturingProperty;
    NiTexturingProperty::Map *pMap;
    
    if(strcmp(szType, "BumpMap") != 0)
        pMap = new NiTexturingProperty::Map();
    else
        pMap = (NiTexturingProperty::Map*)(new NiTexturingProperty::BumpMap());



    pMap->SetTexture( pkTextureManager->GetTexture( iTextureID ) );

    // If any of the textures have Alpha then we need and Alpha property
    bNeedsAlphaProperty |= pkTextureManager->NeedsAlphaProperty(iTextureID);

    if (pTexturingProperty == NULL)
        pTexturingProperty = new NiTexturingProperty;


    // Get the Repeat values (Does texture repeat or clamp?)
    // Check against DT_REPEAT, DT_CLAMP
    NiTexturingProperty::ClampMode eClampMode = GetClampMode(iTextureID);

    if (eClampMode != NiTexturingProperty::WRAP_S_WRAP_T)
    {
        pMap->SetClampMode(eClampMode);
    }

    // Always use the base texture UVs
    pMap->SetTextureIndex( 0 );



    // APPLY THE FILTER MODE AND L AND K VALUES FROM THE MATERIAL
    char cFilterMode;
    short sLValue;
    short sKValue;
    char cMap;


    // Assign the Filter Mode based on the global settings
    pMap->SetFilterMode( (NiTexturingProperty::FilterMode)gExport.m_FilterType );

    // Check for Material Properties
    if(DtTextureGetMaterialMapProperties(iMaterialID, szType, cFilterMode, 
            sLValue, sKValue, cMap))
    {
        // Only set the Filter mode if it's not the default value
        if(cFilterMode != -1)
            pMap->SetFilterMode((NiTexturingProperty::FilterMode)cFilterMode);

        pMap->SetL(sLValue);
        pMap->SetK(sKValue);
    }



    // APPLY THE Map AND check for L and K extra attributes
    char* pcMaterialName;
    DtMtlGetNameByID(iMaterialID, &pcMaterialName);
    int iL;
    int iK;
    
    if (strcmp(szType,"color")==0)
    {
        // Check for Extra Attributes
        if(DtGetLAndKForMaterial(pcMaterialName, "Base", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }
        pTexturingProperty->SetBaseMap(pMap);
    }
    else if (strcmp(szType,"DarkMap")==0)
    {
        if(DtGetLAndKForMaterial(pcMaterialName, "Dark", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }
        pTexturingProperty->SetDarkMap(pMap);
    }
    else if (strcmp(szType,"DetailMap")==0)
    {
        if(DtGetLAndKForMaterial(pcMaterialName, "Detail", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }
        pTexturingProperty->SetDetailMap(pMap);
    }
    else if (strcmp(szType,"Decal1Map")==0)
    {
        if(DtGetLAndKForMaterial(pcMaterialName, "Decal0", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }
        pTexturingProperty->SetDecalMap(0, pMap);
    }
    else if (strcmp(szType,"Decal2Map")==0)
    {
        if(DtGetLAndKForMaterial(pcMaterialName, "Decal1", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }
        pTexturingProperty->SetDecalMap(1, pMap);
    }
    else if (strcmp(szType,"GlowMap")==0)
    {
        if(DtGetLAndKForMaterial(pcMaterialName, "Glow", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }
        pTexturingProperty->SetGlowMap(pMap);
    }
    else if (strcmp(szType,"GlossMap")==0)
    {
        if(DtGetLAndKForMaterial(pcMaterialName, "Gloss", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }
        pTexturingProperty->SetGlossMap(pMap);
    }
    else if (strcmp(szType,"BumpMap")==0)
    {
        if(DtGetLAndKForMaterial(pcMaterialName, "Bump", &iL, &iK))
        {
            pMap->SetL(iL);
            pMap->SetK(iK);
        }

        float fBumpMapLuminaScale = 0.0f;
        float fBumpMapLuminaOffset = 0.0f;
        float fBumpMapMat00 = 0.0f;
        float fBumpMapMat01 = 0.0f;
        float fBumpMapMat10 = 0.0f;
        float fBumpMapMat11 = 0.0f;

        DtTextureGetMaterialBumpMapProperties( iMaterialID,
            fBumpMapLuminaScale, fBumpMapLuminaOffset, fBumpMapMat00, 
            fBumpMapMat01, fBumpMapMat10, fBumpMapMat11);

        ((NiTexturingProperty::BumpMap*)pMap)->SetLumaScale(fBumpMapLuminaScale);
        ((NiTexturingProperty::BumpMap*)pMap)->SetLumaOffset(fBumpMapLuminaOffset);
        ((NiTexturingProperty::BumpMap*)pMap)->SetBumpMat00(fBumpMapMat00);
        ((NiTexturingProperty::BumpMap*)pMap)->SetBumpMat01(fBumpMapMat01);
        ((NiTexturingProperty::BumpMap*)pMap)->SetBumpMat10(fBumpMapMat10);
        ((NiTexturingProperty::BumpMap*)pMap)->SetBumpMat11(fBumpMapMat11);

        pTexturingProperty->SetBumpMap((NiTexturingProperty::BumpMap*)pMap);
    }
    else
    {
        assert(0);
        return false;
    }


        // Create the Flip Book Properties for this texture
    CreateFlipBookProperty(iMaterialID, iTextureID, 
            szType, pkTextureManager, pMap, pTexturingProperty);

    return true;
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateMaterialAndTexture(MyiMaterialManager* pkMaterialManager, 
        MyiTextureManager* pkTextureManager)
{

    NiMaterialProperty *pMaterial = NULL;
    NiSpecularProperty *pSpecular = NULL;
    NiVertexColorProperty *pVertexColor = NULL;
    NiAlphaProperty *pAlpha = NULL;
    NiTexturingProperty* pTexturingProperty = NULL;
    NiZBufferProperty* pZBufferProperty = NULL;

        // If there is no Texture get the particle color
    if(!m_pMDtEmitter->m_MObjectTextureName.isNull())
    {

        // Create the Texturing Property
        pTexturingProperty = new NiTexturingProperty;
        NiTexturingProperty::Map* pNewMap = new NiTexturingProperty::Map;

        NiTexturePtr pTexture = pkTextureManager->GetTexture(m_pMDtEmitter->m_iTextureID);
        pNewMap->SetTexture(pTexture);
        pTexturingProperty->SetBaseMap(pNewMap);


        // Check for an alpha property
        if(pkTextureManager->NeedsAlphaProperty(m_pMDtEmitter->m_iTextureID))
        {
            pAlpha = new NiAlphaProperty;
            pAlpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA);
            pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            pAlpha->SetAlphaBlending(true);


            // Only Set the ZBuffer of NON Mesh Particles
            if(!NiIsKindOf(NiParticleMeshes, m_pParticles))
            {
                // Create a ZBuffer Property for the Particles so they Draw correctly
                // The ZBuffer property is only needed if the particles have Alpha and 
                // a Alpha accumulator will take care of sorting objects
                pZBufferProperty = new NiZBufferProperty();
                
                pZBufferProperty->SetZBufferTest(true);
                pZBufferProperty->SetZBufferWrite(false);
            }
        }

    }
    else
    {
        // There is no Shader attached to the Particles
        if (m_pMDtParticles->m_iMaterialID == -1)
            return;

        // Get all Materials;
        // Pass them into pMaterialManger so that they will get translated
        // into ni format.
        pkMaterialManager->GetMaterial(m_pMDtParticles->m_iMaterialID, 
                pMaterial, pSpecular, pVertexColor,pAlpha);
    
        // Create the Texturing property;
        bool bNeedsAlphaProperty;
        CreateMultiTexture( m_pMDtParticles->m_iMaterialID, pkTextureManager, pTexturingProperty,
            bNeedsAlphaProperty);

        if(bNeedsAlphaProperty)
        {
            if(pAlpha == NULL)
            {
                pAlpha = new NiAlphaProperty;
            }
            pAlpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA);
            pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            pAlpha->SetAlphaBlending(true);

            // Only Set the ZBuffer of NON Mesh Particles
            if(!NiIsKindOf(NiParticleMeshes, m_pParticles))
            {
                // Create a ZBuffer Property for the Particles so they Draw correctly
                // The ZBuffer property is only needed if the particles have Alpha and 
                // a Alpha accumulator will take care of sorting objects
                pZBufferProperty = new NiZBufferProperty();
                
                pZBufferProperty->SetZBufferTest(true);
                pZBufferProperty->SetZBufferWrite(false);
            }
        }

        if(pVertexColor == NULL)
        {
            pVertexColor = new NiVertexColorProperty;

            // Default Values
            pVertexColor->SetSourceMode(NiVertexColorProperty::SourceVertexMode::SOURCE_AMB_DIFF);
            pVertexColor->SetLightingMode(NiVertexColorProperty::LightingMode::LIGHTING_E_A_D);
            
            if(DtTextureGetMaterialVertexColorOverride(m_pMDtParticles->m_iMaterialID))
            {
                char cSrcMode;
                DtTextureGetMaterialVertexColorSrcMode(m_pMDtParticles->m_iMaterialID, cSrcMode);
                pVertexColor->SetSourceMode((NiVertexColorProperty::SourceVertexMode)cSrcMode);
                
                char cLightMode;
                DtTextureGetMaterialVertexColorLightMode(m_pMDtParticles->m_iMaterialID, cLightMode);
                pVertexColor->SetLightingMode((NiVertexColorProperty::LightingMode)cLightMode);
            }
        }

    }


    // Attach the properties
    if(pMaterial)
    {
        m_pParticles->AttachProperty(pMaterial);
    }

   
    if(pVertexColor)
    {
        m_pParticles->AttachProperty(pVertexColor);
    }
    
    if(pAlpha)
    {
        m_pParticles->AttachProperty(pAlpha);
    }
    
    if(pTexturingProperty)
    {
        m_pParticles->AttachProperty(pTexturingProperty);
    }
    
    if(pSpecular)
    {
        m_pParticles->AttachProperty((NiProperty*)pSpecular);
    }
    
    if(pZBufferProperty)
    {
        m_pParticles->AttachProperty(pZBufferProperty);
    }

}
//---------------------------------------------------------------------------
NiTexturingProperty::ClampMode MyiOldParticleSystem::GetClampMode(int iTextureID)
{
    char *pTextureName;
    if (!DtTextureGetNameID(iTextureID,&pTextureName))
    {
        assert(0);
        return NiTexturingProperty::CLAMP_S_CLAMP_T;
    }


    int iHorzRepeat, iVertRepeat;
    DtTextureGetWrap( pTextureName, &iHorzRepeat, &iVertRepeat );
    
    NiTexturingProperty::ClampMode eClampMode;
    
    if (iHorzRepeat == DT_REPEAT)
    {
        if (iVertRepeat == DT_REPEAT)
            eClampMode = NiTexturingProperty::WRAP_S_WRAP_T;
        else
            eClampMode = NiTexturingProperty::WRAP_S_CLAMP_T;
    }
    else
    {
        if (iVertRepeat == DT_REPEAT)
            eClampMode = NiTexturingProperty::CLAMP_S_WRAP_T;
        else
            eClampMode = NiTexturingProperty::CLAMP_S_CLAMP_T;
    }
    
    return eClampMode;
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateFlipBookProperty(int iMaterialID, 
        int iTextureID, char* szType, MyiTextureManager* pkTextureManager, 
        NiTexturingProperty::Map *pMap, NiTexturingProperty *pTexturingProperty)
{
    bool bFlipBook = false;
    short sStartFrame = 0;
    short sEndFrame = 0;
    float fFramesPerSecond = 0.0f;
    float fStartTime = 0.0f;
    char cCycleType = 0;


        // Check for a Flip Book Texture
    if(DtTextureGetMaterialMapFlipBookProperties( iMaterialID, szType, 
        bFlipBook, sStartFrame, sEndFrame, fFramesPerSecond, fStartTime, cCycleType))
    {
        NiFlipControllerPtr spFlip = new NiFlipController;
        
        spFlip->SetTarget(pTexturingProperty);
        spFlip->SetAffectedMap(pMap);
        spFlip->SetCycleType((NiTimeController::CycleType)cCycleType);
        
        
        // Attach in each of the Source Textures
        char *szFullPath = NULL;
        DtTextureGetFileNameID(iTextureID, &szFullPath);
        
        
        for(int iFrame = sStartFrame; iFrame <= sEndFrame; iFrame++)
        {
            char szFramePath[MAX_PATH];
            
            MyiTexture::CreateSequentialTexturePath(szFullPath, szFramePath, iFrame, '/');
            
            spFlip->AttachTexture( pkTextureManager->GetTexture(szFramePath), (iFrame-sStartFrame) );
        }
        
        // Determine when the first key starts
        float fFirstKeyTime = fStartTime / (float)gAnimControlGetFramesPerSecond();

        // Create the Keys
        NiLinFloatKey* pkKeys = new NiLinFloatKey[ sEndFrame - sStartFrame + 1 ];
        for (int iLoop = 0; iLoop <=  sEndFrame - sStartFrame; iLoop++)
        {
            pkKeys[iLoop].SetValue((float)iLoop);
            pkKeys[iLoop].SetTime(fFirstKeyTime + ((float)iLoop * (1.0f / fFramesPerSecond)));
        }
        
        // Create the Data
        NiFloatData* pkData = new NiFloatData();
        pkData->ReplaceAnim(pkKeys, sEndFrame - sStartFrame + 1, NiFloatKey::LINKEY);

        // Create the Interpolator
        NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkData);
        pkInterp->Collapse();

        // Assign the Interpolator
        spFlip->SetInterpolator(pkInterp);
        spFlip->ResetTimeExtrema();
        
    }
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CheckForAnimatedColor()
{
    MObject MParticleShape = m_pMDtParticles->m_MObjectParticles;

    MStatus kStatus;

    // get place2dTexture object for this texture
    MFnDependencyNode kShape(MParticleShape, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kPlugColorR = kShape.findPlug("Ni_ParticleVertexColorR", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kPlugColorG = kShape.findPlug("Ni_ParticleVertexColorG", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kPlugColorB = kShape.findPlug("Ni_ParticleVertexColorB", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kPlugColorA = kShape.findPlug("Ni_ParticleVertexColorAlpha", &kStatus);
    if(kStatus != MS::kSuccess) return;

    if (!kPlugColorR.isConnected() && 
        !kPlugColorG.isConnected() && 
        !kPlugColorB.isConnected() && 
        !kPlugColorA.isConnected() )
    {
        return;
    }



    unsigned int uiNumKeys;
    NiColorKey* pkKeys;
    NiAnimationKey::KeyType eType;
    if( ConvertColorAlphaAnim(kPlugColorR, kPlugColorG, kPlugColorB, kPlugColorA, uiNumKeys, 
        pkKeys, eType) == MS::kFailure)
    {
        return;
    }

    // Normalize the Keys to run from 0-1
    float fKeyTimeOffset = 0.0f;
    float fKeyTimeScale = 1.0f;

    switch(eType)
    {
    case NiAnimationKey::LINKEY:
        fKeyTimeOffset = ((NiLinColorKey*)pkKeys)[0].GetTime();
        fKeyTimeScale = ((NiLinColorKey*)pkKeys)[uiNumKeys-1].GetTime() - 
                ((NiLinColorKey*)pkKeys)[0].GetTime();
        break;
    default:
        assert(0);
    }

    unsigned int uiKLoop=0;

    switch(eType)
    {
    case NiAnimationKey::LINKEY:
        for(uiKLoop = 0; uiKLoop < uiNumKeys; uiKLoop++)
        {
            float fTime = (((NiLinColorKey*)pkKeys)[uiKLoop].GetTime() - fKeyTimeOffset) * fKeyTimeScale;
            ((NiLinColorKey*)pkKeys)[uiKLoop].SetTime(fTime);
        }
        break;
    default:
        assert(0);
    }

    NiColorDataPtr pkData = new NiColorData;
    pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    NiParticleColorModifierPtr spController = new NiParticleColorModifier;

    spController->SetColorData(pkData);
    spController->SetTarget(m_pParticleSystemController);



    // Check for and Alpha Property
    if(m_pParticles->GetProperty(NiProperty::ALPHA) == NULL)
    {
        NiAlphaProperty* pAlpha = new NiAlphaProperty;
        pAlpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA);
        pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
        pAlpha->SetAlphaBlending(true);
        m_pParticles->AttachProperty(pAlpha);
    }

}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CheckForGrowFade()
{
    MObject MParticleShape = m_pMDtParticles->m_MObjectParticles;

    MStatus kStatus;

    MFnDependencyNode kShape(MParticleShape, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kGrow = kShape.findPlug("Ni_ParticleGrowFrames", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kFade = kShape.findPlug("Ni_ParticleShrinkFrames", &kStatus);
    if(kStatus != MS::kSuccess) return;

    float fGrow;
    float fFade;
    
    if(kGrow.getValue(fGrow) != MS::kSuccess)
        return;

    if(kFade.getValue(fFade) != MS::kSuccess)
        return;

    // Check for Zero Grow and Fade
    if( NiOptimize::CloseTo(fGrow, 0.0f, 0.001f) &&
        NiOptimize::CloseTo(fFade, 0.0f, 0.001f))
        return;

    // Create the Controller
    NiParticleGrowFadePtr spController = new NiParticleGrowFade;
    spController->SetGrowFor(fGrow / (float)gAnimControlGetFramesPerSecond());
    spController->SetFadeFor(fFade / (float)gAnimControlGetFramesPerSecond());
    spController->SetTarget(m_pParticleSystemController);
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CheckForRotation()
{
    // Only Rotate with geometry particles
    if(!NiIsKindOf(NiParticleMeshes, m_pParticles))
        return;

    MObject MParticleShape = m_pMDtParticles->m_MObjectParticles;

    MStatus kStatus;

    MFnDependencyNode kShape(MParticleShape, &kStatus);
    assert(kStatus == MS::kSuccess);

    // examine animatable parameters to see if they're animated
    MPlug kRandomAxis = kShape.findPlug("Ni_ParticleRotateRandomAxis", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kAxisX = kShape.findPlug("Ni_ParticleRotateAxisX", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kAxisY = kShape.findPlug("Ni_ParticleRotateAxisY", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kAxisZ = kShape.findPlug("Ni_ParticleRotateAxisZ", &kStatus);
    if(kStatus != MS::kSuccess) return;

    MPlug kRotationSpeed = kShape.findPlug("Ni_ParticleRotateSpeedDegrees", &kStatus);
    if(kStatus != MS::kSuccess) return;

    bool bRandomAxis;
    float fAxisX;
    float fAxisY;
    float fAxisZ;
    float fRotationSpeed;

    if(kRandomAxis.getValue(bRandomAxis) != MS::kSuccess)
        return;

    if(kAxisX.getValue(fAxisX) != MS::kSuccess)
        return;

    if(kAxisY.getValue(fAxisY) != MS::kSuccess)
        return;

    if(kAxisZ.getValue(fAxisZ) != MS::kSuccess)
        return;

    if(kRotationSpeed.getValue(fRotationSpeed) != MS::kSuccess)
        return;

    // Check for Rotations near Zero
    if(NiOptimize::CloseTo(fRotationSpeed, 0.0f, 0.001f))
        return;

    // Create the RotationAxis Vector
    NiPoint3 kRotateAxis(fAxisX, fAxisY, fAxisZ);

    // Check for an Invalid Rotation Axis
    if(NiOptimize::Point3CloseTo(kRotateAxis, NiPoint3::ZERO, 0.001f))
    {
        kRotateAxis = NiPoint3::UNIT_X;
        bRandomAxis = true;
    }

    // Unitize the Rotate Axis
    kRotateAxis.Unitize();

    // Create the Controller
    NiParticleRotationPtr spController = new NiParticleRotation;
    spController->SetRandomInitialAxis(bRandomAxis);
    spController->SetInitialAxis(kRotateAxis);
    spController->SetRotationSpeed((fRotationSpeed * NI_PI) / 180.0f);
    spController->SetTarget(m_pParticleSystemController);
}
//---------------------------------------------------------------------------
bool MyiOldParticleSystem::CreateGeometryParticles(int iNumParticles)
{

       // Get the Particle Shape
    MStatus kStatus;
    MObject MParticleShape = m_pMDtParticles->m_MObjectParticles;

    MObjectArray kParticleMeshObjects;


    // Look for an Instancer attached to the Particles
    MFnDependencyNode kShape(MParticleShape, &kStatus);
    assert(kStatus == MS::kSuccess);

    MPlug kInstanceData = kShape.findPlug("instanceData", &kStatus);
    if(kStatus != MS::kSuccess) return false;

    unsigned int uiNumInstancers = kInstanceData.numElements(&kStatus);
    assert(kStatus == MS::kSuccess);

    // Loop through the Instance Data connections
    unsigned int uiLoop;
    for(uiLoop = 0; uiLoop < uiNumInstancers; uiLoop++)
    {
        MPlug kInstancePlug = kInstanceData.elementByLogicalIndex(uiLoop, &kStatus);
        assert(kStatus == MS::kSuccess);

        // Look in the point data plug to find the instancers it is connected with.
        MPlug kInstancePointData = kInstancePlug.child(1, &kStatus);
        assert(kStatus == MS::kSuccess);

        MPlugArray kConnections;
        
        kInstancePointData.connectedTo(kConnections, false, true, &kStatus);
        assert(kStatus == MS::kSuccess);

        // Follow the connections to the Instancer nodes
        for(unsigned int uiConnection = 0; uiConnection < kConnections.length(); uiConnection++)
        {
            MObject kInstancerObject = kConnections[uiConnection].node(&kStatus);
            assert(kStatus == MS::kSuccess);

            MFnDependencyNode kInstancer(kInstancerObject, &kStatus);
            assert(kStatus == MS::kSuccess);

            MPlug kInputHierarchyArray = kInstancer.findPlug(MString("inputHierarchy"), &kStatus);
            assert(kStatus == MS::kSuccess);
            assert(kInputHierarchyArray.isArray(&kStatus) == true);
            
            for(unsigned int uiPLoop = 0; uiPLoop < kInputHierarchyArray.numElements(&kStatus); uiPLoop++)
            {
                MPlug kInputHierarchy = kInputHierarchyArray.elementByLogicalIndex(uiPLoop, &kStatus);
                assert(kStatus == MS::kSuccess);
                
                MPlugArray kConnectedObjects;
                
                kInputHierarchy.connectedTo(kConnectedObjects, true, false, &kStatus);
                assert(kStatus == MS::kSuccess);
                
                // Follow the connections to the Instancer nodes
                for(unsigned int uiOLoop = 0; uiOLoop < kConnectedObjects.length(); uiOLoop++)
                {
                    MObject kParticleMeshObject = kConnectedObjects[uiOLoop].node(&kStatus);
                    assert(kStatus == MS::kSuccess);
                    
                    // Append this object to the list of particle objects
                    kParticleMeshObjects.append(kParticleMeshObject);
                }
            }
        }
    }


    if(kParticleMeshObjects.length() == 0)
        return false;


    // Create the Particle Meshes

    // GET THE PARTICLE COLOR
    NiColorA ParticleColor = NiColorA::WHITE;

    // If there is no Texture get the particle color
    if( m_pMDtEmitter->m_MObjectTextureName.isNull() )
    {
        ParticleColor.r = m_pMDtEmitter->m_fParticleColorR;
        ParticleColor.g = m_pMDtEmitter->m_fParticleColorG;
        ParticleColor.b = m_pMDtEmitter->m_fParticleColorB;
    }

    // CREATE THE PARTICLES

    NiPoint3* pPts = new NiPoint3[iNumParticles]; 
    NiPoint3* pNormals = new NiPoint3[iNumParticles]; 
    NiColorA* pColors = new NiColorA[iNumParticles];
    NiQuaternion* pRots = new NiQuaternion[iNumParticles];

    for (int i = 0; i < iNumParticles; i++)
    {
        pPts[i] = NiPoint3::ZERO;
        pColors[i] = ParticleColor;
        pNormals[i] = NiPoint3::UNIT_X;
        pRots[i] = NiQuaternion::IDENTITY;
    }

    m_pParticles = (NiParticles*)
        new NiParticleMeshes(iNumParticles, pPts, pNormals, pColors, pRots);


    // Create the Particle Mesh Modifier
    NiParticleMeshModifier* pModifier = new NiParticleMeshModifier;

    for(uiLoop = 0; uiLoop < kParticleMeshObjects.length(); uiLoop++)
    {
        pModifier->SetMeshAt(uiLoop, gUserData.GetNode(kParticleMeshObjects[uiLoop]));
    }

    pModifier->SetTarget(m_pParticleSystemController);

    return true;
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::CreateAutoNormalParticles(int iNumParticles)
{
    // GET THE PARTICLE COLOR
    NiColorA ParticleColor = NiColorA::WHITE;


    // If there is no Texture get the particle color
    if( m_pMDtEmitter->m_MObjectTextureName.isNull() )
    {
        ParticleColor.r = m_pMDtEmitter->m_fParticleColorR;
        ParticleColor.g = m_pMDtEmitter->m_fParticleColorG;
        ParticleColor.b = m_pMDtEmitter->m_fParticleColorB;
    }

    // CREATE THE PARTICLES

    NiPoint3* pPts = new NiPoint3[iNumParticles]; 
    NiColorA* pColors = new NiColorA[iNumParticles];
    NiPoint3* pNormals = new NiPoint3[iNumParticles]; 


    for (int i = 0; i < iNumParticles; i++)
    {
        pPts[i] = NiPoint3::ZERO;
        pColors[i] = ParticleColor;
        pNormals[i] = NiPoint3::UNIT_Y;
    }

    m_pParticles = new NiParticles(iNumParticles, pPts, pNormals, pColors);
}
//---------------------------------------------------------------------------
void MyiOldParticleSystem::SetControllerTimes()
{
    m_pParticleSystemController->SetBeginKeyTime(m_pMDtParticles->m_fStartTime);
    m_pParticleSystemController->SetEmitStart(m_pMDtParticles->m_fStartTime);
    m_pParticleSystemController->SetEmitStop((float)gAnimControlGetMaxTime());
    m_pParticleSystemController->SetCycleType(NiTimeController::LOOP);
    m_pParticleSystemController->SetEndKeyTime((float)gAnimControlGetMaxTime() / (float)gExport.m_fFramesPerSecond);
    m_pParticleSystemController->SetResetParticleSystem(false);
    m_pParticleSystemController->SetNumSpawnGenerations(0);

    MFnDagNode dgNode(m_pMDtParticles->m_MObjectEmitter);

    float fValue;
    if(GetExtraAttribute(dgNode, "Ni_EmitterBeginKeyFrame", true, fValue))
    {
        m_pParticleSystemController->SetBeginKeyTime(fValue / gExport.m_fFramesPerSecond);    
    }

    if(GetExtraAttribute(dgNode, "Ni_EmitterEndKeyFrame", true, fValue))
    {
        m_pParticleSystemController->SetEndKeyTime(fValue / gExport.m_fFramesPerSecond);    
    }

    if(GetExtraAttribute(dgNode, "Ni_EmitterEmitterStartFrame", true, fValue))
    {
        m_pParticleSystemController->SetEmitStart(fValue / gExport.m_fFramesPerSecond);    
    }

    if(GetExtraAttribute(dgNode, "Ni_EmitterEmitterStopFrame", true, fValue))
    {
        m_pParticleSystemController->SetEmitStop(fValue / gExport.m_fFramesPerSecond);    
    }

    int iLoopingType;
    if(GetExtraAttribute(dgNode, "Ni_EmitterLoopingType", true, iLoopingType))
    {
        switch(iLoopingType)
        {
        case 0:
            m_pParticleSystemController->SetCycleType(NiTimeController::LOOP);
            break;
        case 1:
            m_pParticleSystemController->SetCycleType(NiTimeController::CLAMP);
            break;
        }
    }
}
//---------------------------------------------------------------------------

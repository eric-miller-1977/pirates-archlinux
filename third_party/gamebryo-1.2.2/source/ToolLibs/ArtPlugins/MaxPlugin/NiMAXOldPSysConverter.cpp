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

#include "MaxImmerse.h"
#include "NiMAXOldPSysConverter.h"
#include "NiMAXHierConverter.h"
#include "NiMAXMaterialConverter.h"
#include "NiMAXMeshConverter.h"
#include "NiUtils.h"

static float sfTimeFactor = 1.0f / 4800.0f;

NiTPointerList<NiMAXOldPSysConverter::ParticleEmitterInfo *>
    NiMAXOldPSysConverter::ms_kEmitterList;

//---------------------------------------------------------------------------
NiMAXOldPSysConverter::NiMAXOldPSysConverter(TimeValue kAnimStart, 
    TimeValue kAnimEnd)
{
    Interface* pIntf = GetCOREInterface();
    m_kAnimStart = pIntf->GetAnimRange().Start();
    m_kAnimEnd = pIntf->GetAnimRange().End();
}
//---------------------------------------------------------------------------
bool NiMAXOldPSysConverter::IsPSys(INode* pkMaxNode)
{
    Class_ID eID = pkMaxNode->GetObjectRef()->ClassID();

    return ((eID == Class_ID(RAIN_CLASS_ID, 0) ||
        eID == Class_ID(SNOW_CLASS_ID, 0) ||
        eID == PCLOUD_CLASS_ID ||
        eID == SUPRSPRAY_CLASS_ID ||
        eID == BLIZZARD_CLASS_ID ||
        eID == PArray_CLASS_ID));
}
//---------------------------------------------------------------------------
// When using instanced geometry we need to remove the root transform
// of the subtree. To do so we create a new root and copy all the
// data to it.
static int ReplaceRoot(NiNodePtr* pspRoot)
{
    CHECK_MEMORY();
    NiNode* pkNewRoot;
    if (NiIsExactKindOf(NiBillboardNode, (*pspRoot)))
    {
        NiBillboardNode* pkBB;

        pkNewRoot = pkBB = new NiBillboardNode;
        pkBB->SetMode(NiBillboardNode::ALWAYS_FACE_CAMERA);
    }
    else
    {
        pkNewRoot = new NiNode;
    }
    if (pkNewRoot == NULL)
        return(W3D_STAT_NO_MEMORY);

    pkNewRoot->SetName("NewRoot");

    NiAVObject* pkChild;
    for (unsigned int i = 0; i < (*pspRoot)->GetArrayCount(); i++)
    {
        pkChild = (*pspRoot)->GetAt(i);
        if (pkChild)
            pkNewRoot->AttachChild((NiAVObject*) pkChild->Clone());
    }

    NiPropertyList* pkPropList = &((*pspRoot)->GetPropertyList());
    NiTListIterator kIter = pkPropList->GetHeadPos();
    while (kIter)
    {
        NiProperty* pkProperty = pkPropList->GetNext(kIter);

        if(pkProperty)
            pkNewRoot->AttachProperty(pkProperty);
   }

    *pspRoot = pkNewRoot;

    // don't cleanup or remove pOldRoot because it is in the 
    // Node Hash table and messing w/ it could cause trouble
    // elsewhere. It will get removed when the hash table is 
    // freed

    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
void NiMAXOldPSysConverter::InitPSys(NiPSysDesc* pkDesc)
{
    CHECK_MEMORY();
    pkDesc->m_fSpeed = 0.0f;
    pkDesc->m_fSpeedVar = 0.0f;
    pkDesc->m_fDirDeclination = 0.0f;
    pkDesc->m_fDirDeclinationVar = 0.0f;
    pkDesc->m_fDirPlanarAngle = 0.0f;
    pkDesc->m_fDirPlanarAngleVar = 0.0f;

    pkDesc->m_fSize = 0.0f;
    pkDesc->m_fSizeVar = 0.0f;

    pkDesc->m_fEmitStart = 0.0f;
    pkDesc->m_fEmitStop = 0.0f;

    pkDesc->m_fBirthRate = 0.0f;
    pkDesc->m_fLifeSpan = 0.0f;
    pkDesc->m_fLifeSpanVar = 0.0f;
    pkDesc->m_bUseBirthRate = false;
    pkDesc->m_bSpawnOnDeath = false;

    pkDesc->m_fEmitterWidth = 0.0f;
    pkDesc->m_fEmitterHeight = 0.0f;
    pkDesc->m_fEmitterDepth = 0.0f;

    pkDesc->m_pkEmitter = 0;

    pkDesc->m_bDieOnCollide = false;
    pkDesc->m_bSpawnOnCollide = false;
    pkDesc->m_usNumGenerations = 0;
    pkDesc->m_fPercentageSpawned = 0.0f;
    pkDesc->m_usMultiplier = 0;
    pkDesc->m_fSpeedChaos = 0.0f;
    pkDesc->m_fDirChaos = 0.0f;

    pkDesc->m_usNumParticles = 0;

    pkDesc->m_fGrowFor = 0.0f;
    pkDesc->m_fFadeFor = 0.0f;
   
    pkDesc->m_uiNumColorKeys = 0;
    pkDesc->m_bColorAges = false;

    pkDesc->m_usNumMeshes = 0;
    pkDesc->m_pspMeshes = NULL;

    pkDesc->m_fSpinTime = 0.0f;
    pkDesc->m_fSpinTimeVar = 0.0f;
    pkDesc->m_bRandomSpinAxis = false;
    pkDesc->m_kSpinAxis = NiPoint3::ZERO;
    pkDesc->m_fSpinAxisVar = 0.0f;

    pkDesc->m_fSpinPhase = 0.0f;
    pkDesc->m_fSpinPhaseVar = 0.0f;

    pkDesc->m_usNumFrags = 0;
    pkDesc->m_pkPos = 0;
    pkDesc->m_pkVel = 0;
    pkDesc->m_pspFrag = NULL;
}
//---------------------------------------------------------------------------
void NiMAXOldPSysConverter::FreeDesc(NiPSysDesc* pkDesc)
{
    CHECK_MEMORY();
    unsigned short i;
    for (i = 0; i < pkDesc->m_usNumMeshes; i++)
    {
        pkDesc->m_pspMeshes[i] = 0;
    }
    delete[] pkDesc->m_pspMeshes;

    for (i = 0; i < pkDesc->m_usNumFrags; i++)
    {
        pkDesc->m_pspFrag[i] = 0;
    }
    delete[] pkDesc->m_pkPos;
    delete[] pkDesc->m_pkVel;
    delete[] pkDesc->m_pspFrag;
}
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::ExtractSuperSpray(Interface* pkIntf, 
    SimpleParticle* pkPart, NiPSysDesc* pkDesc, ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    CommonParticle* pkCommon = (CommonParticle*) pkPart;
    IParamBlock* pkPBlock = pkPart->pblock;
    Class_ID eID = pkPart->ClassID();

    // Basic Parameters Rollout
    float fDirDeclination, fDirDeclinationVar;
    pkPBlock->GetValue(PBBLIZ_OFFAXIS, 0, fDirDeclination, FOREVER);
    pkPBlock->GetValue(PBBLIZ_AXISSPREAD, 0, fDirDeclinationVar, FOREVER);
    float fDirPlanarAngle, fDirPlanarAngleVar;
    pkPBlock->GetValue(PBBLIZ_OFFPLANE, 0, fDirPlanarAngle, FOREVER);
    pkPBlock->GetValue(PBBLIZ_PLANESPREAD, 0, fDirPlanarAngleVar, FOREVER);
    float fWidth;
    pkPBlock->GetValue(PBBLIZ_EMITRWID, 0, fWidth, FOREVER);
    int iShowEmitter, iViewportDisplayType;
    pkPBlock->GetValue(PBBLIZ_EMITRHID, 0, iShowEmitter, FOREVER);
    pkPBlock->GetValue(PBBLIZ_VIEWPORTSHOWS, 0, iViewportDisplayType, FOREVER);
    float fPercentageShown;
    pkPBlock->GetValue(PBBLIZ_DISPLAYPORTION, 0, fPercentageShown, FOREVER);
                        
    // Particle Generation Rollout
    int iLimitUsingTotal, iBirthRate, iTotalParticles;
    pkPBlock->GetValue(PBBLIZ_BIRTHMETHOD, 0, iLimitUsingTotal, FOREVER);
    pkPBlock->GetValue(PBBLIZ_PBIRTHRATE, 0, iBirthRate, FOREVER);
    pkPBlock->GetValue(PBBLIZ_PTOTALNUMBER, 0, iTotalParticles, FOREVER);
    float fSpeed, fSpeedVar;
    pkPBlock->GetValue(PBBLIZ_SPEED, 0, fSpeed, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPEEDVAR, 0, fSpeedVar, FOREVER);
    TimeValue kEmitStart, kEmitStop;
    pkPBlock->GetValue(PBBLIZ_EMITSTART, 0, kEmitStart, FOREVER);
    pkPBlock->GetValue(PBBLIZ_EMITSTOP, 0, kEmitStop, FOREVER);
    TimeValue kDisplayUntil, kLifeSpan, kLifeSpanVar;
    pkPBlock->GetValue(PBBLIZ_DISPUNTIL, 0, kDisplayUntil, FOREVER);
    pkPBlock->GetValue(PBBLIZ_LIFE, 0, kLifeSpan, FOREVER);
    pkPBlock->GetValue(PBBLIZ_LIFEVAR, 0, kLifeSpanVar, FOREVER);
    int iSubFrameTime, iSubFrameTrans, iSubFrameRot;
    pkPBlock->GetValue(PBBLIZ_SUBFRAMETIME, 0, iSubFrameTime, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SUBFRAMEMOVE, 0, iSubFrameTrans, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SUBFRAMEROT, 0, iSubFrameRot, FOREVER);
    float fSize, fSizeVar;
    pkPBlock->GetValue(PBBLIZ_SIZE, 0, fSize, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SIZEVAR, 0, fSizeVar, FOREVER);
    TimeValue kGrowFor, kFadeFor;
    pkPBlock->GetValue(PBBLIZ_GROWTIME, 0, kGrowFor, FOREVER);
    pkPBlock->GetValue(PBBLIZ_FADETIME, 0, kFadeFor, FOREVER);
    int iRandSeed;
    pkPBlock->GetValue(PBBLIZ_RNDSEED, 0, iRandSeed, FOREVER);

    // Particle Type Rollout
    int iParticleType, iStandardParticleType;
    pkPBlock->GetValue(PBBLIZ_PARTICLECLASS, 0, iParticleType, FOREVER);
    pkPBlock->GetValue(PBBLIZ_PARTICLETYPE, 0, iStandardParticleType, 
        FOREVER);
    float fMetaTension, fMetaTensionVar;
    pkPBlock->GetValue(PBBLIZ_METATENSION, 0, fMetaTension, FOREVER);
    pkPBlock->GetValue(PBBLIZ_METATENSIONVAR, 0, fMetaTensionVar, FOREVER);
    float fMetaCourseness, fMetaViewportCourseness;
    pkPBlock->GetValue(PBBLIZ_METACOURSE, 0, fMetaCourseness, FOREVER);
    pkPBlock->GetValue(PBBLIZ_METACOURSEV, 0, fMetaViewportCourseness, 
        FOREVER);
    int iMetaAutoCoarseness;
    pkPBlock->GetValue(PBBLIZ_METAAUTOCOARSE, 0, iMetaAutoCoarseness, 
        FOREVER);
    int iInstancedSubtree;
    pkPBlock->GetValue(PBBLIZ_USESUBTREE, 0, iInstancedSubtree, FOREVER);
    int iInstancedOffsetType;
    pkPBlock->GetValue(PBBLIZ_ANIMATIONOFFSET, 0, iInstancedOffsetType, 
        FOREVER);
    float fInstancedOffsetAmount;
    pkPBlock->GetValue(PBBLIZ_OFFSETAMOUNT, 0, fInstancedOffsetAmount, 
        FOREVER);
    int iMaterialMappingType;
    pkPBlock->GetValue(PBBLIZ_MAPPINGTYPE, 0, iMaterialMappingType, FOREVER);
    TimeValue kMappingTime;
    pkPBlock->GetValue(PBBLIZ_MAPPINGTIME, 0, kMappingTime, FOREVER);
    float fMappingDistance;
    pkPBlock->GetValue(PBBLIZ_MAPPINGDIST, 0, fMappingDistance, FOREVER);

    // Rotation And Collision Rollout
    TimeValue kSpinTime;
    pkPBlock->GetValue(PBBLIZ_SPINTIME, 0, kSpinTime, FOREVER);
    float fSpinTimeVar;
    pkPBlock->GetValue(PBBLIZ_SPINTIMEVAR, 0, fSpinTimeVar, FOREVER);
    float fSpinPhase, fSpinPhaseVar;
    pkPBlock->GetValue(PBBLIZ_SPINPHASE, 0, fSpinPhase, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPINPHASEVAR, 0, fSpinPhaseVar, FOREVER);
    int iSpinAxisType;
    pkPBlock->GetValue(PBBLIZ_SPINAXISTYPE, 0, iSpinAxisType, FOREVER);
    float fSpinStretch;
    pkPBlock->GetValue(PBBLIZ_STRETCH, 0, fSpinStretch, FOREVER);
    NiPoint3 kSpinAxis;
    pkPBlock->GetValue(PBBLIZ_SPINAXISX, 0, kSpinAxis.x, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPINAXISY, 0, kSpinAxis.y, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPINAXISZ, 0, kSpinAxis.z, FOREVER);
    float fSpinAxisVar;
    pkPBlock->GetValue(PBBLIZ_SPINAXISVAR, 0, fSpinAxisVar, FOREVER);
    int iParticleCollisionOn;
    pkPBlock->GetValue(PBBLIZ_IPCOLLIDE_ON, 0, iParticleCollisionOn, 
        FOREVER);
    int iParticleCollisionSteps;
    pkPBlock->GetValue(PBBLIZ_IPCOLLIDE_STEPS, 0, iParticleCollisionSteps, 
        FOREVER);
    float fParticleCollisionBounce, fParticleCollisionBounceVar;
    pkPBlock->GetValue(PBBLIZ_IPCOLLIDE_BOUNCE, 0, fParticleCollisionBounce, 
        FOREVER);
    pkPBlock->GetValue(PBBLIZ_IPCOLLIDE_BOUNCEVAR, 0, 
        fParticleCollisionBounceVar, FOREVER);

    // Object Motion Inheritance Rollout
    float fOMIInfluence, fOMIMultiplier, fOMIMultiplierVar;
    pkPBlock->GetValue(PBBLIZ_EMITVINFL, 0, fOMIInfluence, FOREVER);
    pkPBlock->GetValue(PBBLIZ_EMITVMULT, 0, fOMIMultiplier, FOREVER);
    pkPBlock->GetValue(PBBLIZ_EMITVMULTVAR, 0, fOMIMultiplierVar, FOREVER);

    // Bubble Motion Rollout
    float fBubbleAmp, fBubbleAmpVar;
    pkPBlock->GetValue(PBBLIZ_BUBLAMP, 0, fBubbleAmp, FOREVER);
    pkPBlock->GetValue(PBBLIZ_BUBLAMPVAR, 0, fBubbleAmpVar, FOREVER);
    TimeValue kBubblePeriod;
    pkPBlock->GetValue(PBBLIZ_BUBLPER, 0, kBubblePeriod, FOREVER);
    float fBubblePeriodVar;
    pkPBlock->GetValue(PBBLIZ_BUBLPERVAR, 0, fBubblePeriodVar, FOREVER);
    float fBubblePhase, fBubblePhaseVar;
    pkPBlock->GetValue(PBBLIZ_BUBLPHAS, 0, fBubblePhase, FOREVER);
    pkPBlock->GetValue(PBBLIZ_BUBLPHASVAR, 0, fBubblePhaseVar, FOREVER);

    // Particle Spawn Rollout
    int iSpawnType;
    pkPBlock->GetValue(PBBLIZ_SPAWNTYPE, 0, iSpawnType, FOREVER);
    TimeValue kPersist;
    pkPBlock->GetValue(PBBLIZ_SSSPAWNDIEAFTER, 0, kPersist, FOREVER);
    float fPersistVar;
    pkPBlock->GetValue(PBBLIZ_SSSPAWNDIEAFTERVAR, 0, fPersistVar, FOREVER);
    int iNumSpawns;
    pkPBlock->GetValue(PBBLIZ_SPAWNGENS, 0, iNumSpawns, FOREVER);
    int iSpawnPercent;
    pkPBlock->GetValue(PBBLIZ_SPAWNPERCENT, 0, iSpawnPercent, FOREVER);
    int iSpawnMultiplier;
    pkPBlock->GetValue(PBBLIZ_SPAWNCOUNT, 0, iSpawnMultiplier, FOREVER);
    float fSpawnMultiplierVar;
    pkPBlock->GetValue(PBBLIZ_SPAWNMULTVAR, 0, fSpawnMultiplierVar, FOREVER);
    float fSpawnDirChaos;
    pkPBlock->GetValue(PBBLIZ_SPAWNDIRCHAOS, 0, fSpawnDirChaos, FOREVER);
    float fSpawnSpeedChaos;
    pkPBlock->GetValue(PBBLIZ_SPAWNSPEEDCHAOS, 0, fSpawnSpeedChaos, FOREVER);
    int iSpawnSpeedSign;
    pkPBlock->GetValue(PBBLIZ_SPAWNSPEEDSIGN, 0, iSpawnSpeedSign, FOREVER);
    int iSpawnInheritSpeed;
    pkPBlock->GetValue(PBBLIZ_SPAWNINHERITV, 0, iSpawnInheritSpeed, FOREVER);
    int iSpawnFixedSpeed;
    pkPBlock->GetValue(PBBLIZ_SPAWNSPEEDFIXED, 0, iSpawnFixedSpeed, FOREVER);
    float fSpawnScaleChaos;
    pkPBlock->GetValue(PBBLIZ_SPAWNSCALECHAOS, 0, fSpawnScaleChaos, FOREVER);
    int iSpawnScaleSign;
    pkPBlock->GetValue(PBBLIZ_SPAWNSCALESIGN, 0, iSpawnScaleSign, FOREVER);
    int iSpawnFixedScale;
    pkPBlock->GetValue(PBBLIZ_SPAWNSCALEFIXED, 0, iSpawnFixedScale, FOREVER);
    TimeValue kSpawnLifeValue;
    pkPBlock->GetValue(PBBLIZ_SPAWNLIFEVLUE, 0, kSpawnLifeValue, FOREVER);

    // Unknown
    int iCustomMtl, iPCNotDraft;
    pkPBlock->GetValue(PBBLIZ_CUSTOMMTL, 0, iCustomMtl, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SSNOTDRAFT, 0, iPCNotDraft, FOREVER);

    // Set up parameters
    pkDesc->m_fSpeed = fSpeed * GetFrameRate();
    pkDesc->m_fSpeedVar = fSpeedVar * pkDesc->m_fSpeed;

    pkDesc->m_fDirDeclination = fDirDeclination;
    pkDesc->m_fDirDeclinationVar = fDirDeclinationVar;
    pkDesc->m_fDirPlanarAngle = fDirPlanarAngle;
    pkDesc->m_fDirPlanarAngleVar = fDirPlanarAngleVar;

    pkDesc->m_fSize = fSize;
    pkDesc->m_fSizeVar = fSizeVar;

    pkDesc->m_fEmitStart = kEmitStart * sfTimeFactor;
    pkDesc->m_fEmitStop = kEmitStop * sfTimeFactor;

    pkDesc->m_fBirthRate = fPercentageShown * iBirthRate * GetFrameRate();
    pkDesc->m_fLifeSpan = kLifeSpan * sfTimeFactor;
    pkDesc->m_fLifeSpanVar = kLifeSpanVar * sfTimeFactor;
    pkDesc->m_bUseBirthRate = (iLimitUsingTotal == 0);
    pkDesc->m_bSpawnOnDeath = (iSpawnType == 3);

    if (IsTrue(NiMAXOptions::GetValue(NI_USEAREASUPERSPRAY)))
    {
        pkDesc->m_fEmitterWidth = fWidth;
        pkDesc->m_fEmitterHeight = fWidth;
    }
    else
    {
        pkDesc->m_fEmitterWidth = 0.0f;
        pkDesc->m_fEmitterHeight = 0.0f;
    }

    pkDesc->m_fEmitterDepth = 0.0f;

    pkDesc->m_bDieOnCollide = (iSpawnType == 1 || iSpawnType == 2);
    pkDesc->m_bSpawnOnCollide = (iSpawnType == 2);
    pkDesc->m_usNumGenerations = (iSpawnType == 0 ? 0 : iNumSpawns);
    pkDesc->m_fPercentageSpawned = (float)iSpawnPercent * 0.01f;
    pkDesc->m_usMultiplier = iSpawnMultiplier;
    pkDesc->m_fSpeedChaos = fSpawnSpeedChaos * 0.01f;
    pkDesc->m_fDirChaos = fSpawnDirChaos;

    pkDesc->m_usNumParticles = (unsigned short)
        (fPercentageShown * iTotalParticles);

    pkDesc->m_fGrowFor = kGrowFor * sfTimeFactor;
    pkDesc->m_fFadeFor = kFadeFor * sfTimeFactor;

    pkDesc->m_fSpinTime = kSpinTime * sfTimeFactor;
    pkDesc->m_fSpinTimeVar = fSpinTimeVar;
    pkDesc->m_bRandomSpinAxis = (iSpinAxisType != 2);
    pkDesc->m_kSpinAxis = kSpinAxis;
    pkDesc->m_fSpinAxisVar = fSpinAxisVar;
    pkDesc->m_fSpinPhase = fSpinPhase;
    pkDesc->m_fSpinPhaseVar = fSpinPhaseVar;

    if (iParticleType == 2 && pkCommon->custnode)
    {
        // Instanced particles
        NiMAXHierConverter kHier(m_kAnimStart, m_kAnimEnd);

        unsigned int uiNumMutations = pkCommon->nlist.Count();

        pkDesc->m_usNumMeshes = uiNumMutations + 1;

        pkDesc->m_pspMeshes = new NiAVObjectPtr[uiNumMutations + 1];

        NiNodePtr spResult;
        for (unsigned int i = 0; i < uiNumMutations; i++)
        {
            int iStatus = kHier.BuildNode(pkIntf, pkCommon->nlist[i], 
                &spResult, pkParentScale, false, false);
            ReplaceRoot(&spResult);
            pkDesc->m_pspMeshes[i + 1] = spResult;
        }

        int iStatus = kHier.BuildNode(pkIntf, pkCommon->custnode, &spResult, 
            pkParentScale, false, false);
        ReplaceRoot(&spResult);
        pkDesc->m_pspMeshes[0] = spResult;
    }

    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::ExtractBlizzard(Interface* pkIntf, 
    SimpleParticle* pkPart, NiPSysDesc* pkDesc, ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    CommonParticle* pkCommon = (CommonParticle*) pkPart;
    IParamBlock* pkPBlock = pkPart->pblock;
    Class_ID eID = pkPart->ClassID();

    // Basic Parameters Rollout
    float fTumble, fTumbleRate;
    pkPBlock->GetValue(PBBLIZ_TUMBLE, 0, fTumble, FOREVER);
    pkPBlock->GetValue(PBBLIZ_TUMBLERATE, 0, fTumbleRate, FOREVER);
    float fWidth, fHeight;
    pkPBlock->GetValue(PBBLIZ_EMITRWID, 0, fWidth, FOREVER);
    pkPBlock->GetValue(PBBLIZ_EMITRLENGTH, 0, fHeight, FOREVER);
    int iShowEmitter, iViewportDisplayType;
    pkPBlock->GetValue(PBBLIZ_EMITRHID, 0, iShowEmitter, FOREVER);
    pkPBlock->GetValue(PBBLIZ_VIEWPORTSHOWS, 0, iViewportDisplayType, FOREVER);
    float fPercentageShown;
    pkPBlock->GetValue(PBBLIZ_DISPLAYPORTION, 0, fPercentageShown, FOREVER);
                        
    // Particle Generation Rollout
    int iLimitUsingTotal, iBirthRate, iTotalParticles;
    pkPBlock->GetValue(PBBLIZ_BIRTHMETHOD, 0, iLimitUsingTotal, FOREVER);
    pkPBlock->GetValue(PBBLIZ_PBIRTHRATE, 0, iBirthRate, FOREVER);
    pkPBlock->GetValue(PBBLIZ_PTOTALNUMBER, 0, iTotalParticles, FOREVER);
    float fSpeed, fSpeedVar;
    pkPBlock->GetValue(PBBLIZ_SPEED, 0, fSpeed, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPEEDVAR, 0, fSpeedVar, FOREVER);
    TimeValue kEmitStart, kEmitStop;
    pkPBlock->GetValue(PBBLIZ_EMITSTART, 0, kEmitStart, FOREVER);
    pkPBlock->GetValue(PBBLIZ_EMITSTOP, 0, kEmitStop, FOREVER);
    TimeValue kDisplayUntil, kLifeSpan, kLifeSpanVar;
    pkPBlock->GetValue(PBBLIZ_DISPUNTIL, 0, kDisplayUntil, FOREVER);
    pkPBlock->GetValue(PBBLIZ_LIFE, 0, kLifeSpan, FOREVER);
    pkPBlock->GetValue(PBBLIZ_LIFEVAR, 0, kLifeSpanVar, FOREVER);
    int iSubFrameTime, iSubFrameTrans, iSubFrameRot;
    pkPBlock->GetValue(PBBLIZ_SUBFRAMETIME, 0, iSubFrameTime, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SUBFRAMEMOVE, 0, iSubFrameTrans, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SUBFRAMEROT2, 0, iSubFrameRot, FOREVER);
    float fSize, fSizeVar;
    pkPBlock->GetValue(PBBLIZ_SIZE, 0, fSize, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SIZEVAR, 0, fSizeVar, FOREVER);
    TimeValue kGrowFor, kFadeFor;
    pkPBlock->GetValue(PBBLIZ_GROWTIME, 0, kGrowFor, FOREVER);
    pkPBlock->GetValue(PBBLIZ_FADETIME, 0, kFadeFor, FOREVER);
    int iRandSeed;
    pkPBlock->GetValue(PBBLIZ_RNDSEED, 0, iRandSeed, FOREVER);

    // Particle Type Rollout
    int iParticleType, iStandardParticleType;
    pkPBlock->GetValue(PBBLIZ_PARTICLECLASS, 0, iParticleType, FOREVER);
    pkPBlock->GetValue(PBBLIZ_PARTICLETYPE, 0, iStandardParticleType, 
        FOREVER);
    float fMetaTension, fMetaTensionVar;
    pkPBlock->GetValue(PBBLIZ_METATENSION, 0, fMetaTension, FOREVER);
    pkPBlock->GetValue(PBBLIZ_METATENSIONVAR, 0, fMetaTensionVar, FOREVER);
    float fMetaCourseness, fMetaViewportCourseness;
    pkPBlock->GetValue(PBBLIZ_METACOURSE, 0, fMetaCourseness, FOREVER);
    pkPBlock->GetValue(PBBLIZ_METACOURSEVB, 0, fMetaViewportCourseness, 
        FOREVER);
    int iMetaAutoCoarseness;
    pkPBlock->GetValue(PBBLIZ_METAAUTOCOARSE, 0, iMetaAutoCoarseness, 
        FOREVER);
    int iInstancedSubtree;
    pkPBlock->GetValue(PBBLIZ_USESUBTREE, 0, iInstancedSubtree, FOREVER);
    int iInstancedOffsetType;
    pkPBlock->GetValue(PBBLIZ_ANIMATIONOFFSET, 0, iInstancedOffsetType, 
        FOREVER);
    float fInstancedOffsetAmount;
    pkPBlock->GetValue(PBBLIZ_OFFSETAMOUNT, 0, fInstancedOffsetAmount, 
        FOREVER);
    int iEmitterFitPlanar;
    pkPBlock->GetValue(PBBLIZ_EMITMAP, 0, iEmitterFitPlanar, FOREVER);
    int iMaterialMappingType;
    pkPBlock->GetValue(PBBLIZ_MAPPINGTYPE, 0, iMaterialMappingType, FOREVER);
    TimeValue kMappingTime;
    pkPBlock->GetValue(PBBLIZ_MAPPINGTIME, 0, kMappingTime, FOREVER);
    float fMappingDistance;
    pkPBlock->GetValue(PBBLIZ_MAPPINGDIST, 0, fMappingDistance, FOREVER);

    // Rotation And Collision Rollout
    TimeValue kSpinTime;
    pkPBlock->GetValue(PBBLIZ_SPINTIME, 0, kSpinTime, FOREVER);
    float fSpinTimeVar;
    pkPBlock->GetValue(PBBLIZ_SPINTIMEVAR, 0, fSpinTimeVar, FOREVER);
    float fSpinPhase, fSpinPhaseVar;
    pkPBlock->GetValue(PBBLIZ_SPINPHASE, 0, fSpinPhase, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPINPHASEVAR, 0, fSpinPhaseVar, FOREVER);
    int iSpinAxisType;
    pkPBlock->GetValue(PBBLIZ_SPINAXISTYPE, 0, iSpinAxisType, FOREVER);
    float fSpinStretch;
    pkPBlock->GetValue(PBBLIZ_STRETCH, 0, fSpinStretch, FOREVER);
    NiPoint3 kSpinAxis;
    pkPBlock->GetValue(PBBLIZ_SPINAXISX, 0, kSpinAxis.x, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPINAXISY, 0, kSpinAxis.y, FOREVER);
    pkPBlock->GetValue(PBBLIZ_SPINAXISZ, 0, kSpinAxis.z, FOREVER);
    float fSpinAxisVar;
    pkPBlock->GetValue(PBBLIZ_SPINAXISVAR, 0, fSpinAxisVar, FOREVER);
    int iParticleCollisionOn;
    pkPBlock->GetValue(PBBLIZ_BLIPCOLLIDE_ON, 0, iParticleCollisionOn, 
        FOREVER);
    int iParticleCollisionSteps;
    pkPBlock->GetValue(PBBLIZ_BLIPCOLLIDE_STEPS, 0, iParticleCollisionSteps, 
        FOREVER);
    float fParticleCollisionBounce, fParticleCollisionBounceVar;
    pkPBlock->GetValue(PBBLIZ_BLIPCOLLIDE_BOUNCE, 0, fParticleCollisionBounce, 
        FOREVER);
    pkPBlock->GetValue(PBBLIZ_BLIPCOLLIDE_BOUNCEVAR, 0, 
        fParticleCollisionBounceVar, FOREVER);

    // Object Motion Inheritance Rollout
    float fOMIInfluence, fOMIMultiplier, fOMIMultiplierVar;
    pkPBlock->GetValue(PBBLIZ_EMITVINFL, 0, fOMIInfluence, FOREVER);
    pkPBlock->GetValue(PBBLIZ_EMITVMULT, 0, fOMIMultiplier, FOREVER);
    pkPBlock->GetValue(PBBLIZ_EMITVMULTVAR, 0, fOMIMultiplierVar, FOREVER);

    // Particle Spawn Rollout
    int iSpawnType;
    pkPBlock->GetValue(PBBLIZ_SPAWNTYPE, 0, iSpawnType, FOREVER);
    TimeValue kPersist;
    pkPBlock->GetValue(PBBLIZ_BLSPAWNDIEAFTER, 0, kPersist, FOREVER);
    float fPersistVar;
    pkPBlock->GetValue(PBBLIZ_BLSPAWNDIEAFTERVAR, 0, fPersistVar, FOREVER);
    int iNumSpawns;
    pkPBlock->GetValue(PBBLIZ_SPAWNGENS, 0, iNumSpawns, FOREVER);
    int iSpawnPercent;
    pkPBlock->GetValue(PBBLIZ_SPAWNPERCENT2, 0, iSpawnPercent, FOREVER);
    int iSpawnMultiplier;
    pkPBlock->GetValue(PBBLIZ_SPAWNCOUNT, 0, iSpawnMultiplier, FOREVER);
    float fSpawnMultiplierVar;
    pkPBlock->GetValue(PBBLIZ_SPAWNMULTVAR2, 0, fSpawnMultiplierVar, FOREVER);
    float fSpawnDirChaos;
    pkPBlock->GetValue(PBBLIZ_SPAWNDIRCHAOS, 0, fSpawnDirChaos, FOREVER);
    float fSpawnSpeedChaos;
    pkPBlock->GetValue(PBBLIZ_SPAWNSPEEDCHAOS, 0, fSpawnSpeedChaos, FOREVER);
    int iSpawnSpeedSign;
    pkPBlock->GetValue(PBBLIZ_SPAWNSPEEDSIGN, 0, iSpawnSpeedSign, FOREVER);
    int iSpawnInheritSpeed;
    pkPBlock->GetValue(PBBLIZ_SPAWNINHERITV, 0, iSpawnInheritSpeed, FOREVER);
    int iSpawnFixedSpeed;
    pkPBlock->GetValue(PBBLIZ_SPAWNSPEEDFIXED, 0, iSpawnFixedSpeed, FOREVER);
    float fSpawnScaleChaos;
    pkPBlock->GetValue(PBBLIZ_SPAWNSCALECHAOS, 0, fSpawnScaleChaos, FOREVER);
    int iSpawnScaleSign;
    pkPBlock->GetValue(PBBLIZ_SPAWNSCALESIGN, 0, iSpawnScaleSign, FOREVER);
    int iSpawnFixedScale;
    pkPBlock->GetValue(PBBLIZ_SPAWNSCALEFIXED, 0, iSpawnFixedScale, FOREVER);
    TimeValue kSpawnLifeValue;
    pkPBlock->GetValue(PBBLIZ_SPAWNLIFEVLUE, 0, kSpawnLifeValue, FOREVER);

    // Unknown
    int iCustomMtl, iBLNotDraft;
    pkPBlock->GetValue(PBBLIZ_CUSTOMMTL2, 0, iCustomMtl, FOREVER);
    pkPBlock->GetValue(PBBLIZ_BLNOTDRAFT, 0, iBLNotDraft, FOREVER);

    // Set up parameters
    pkDesc->m_fSpeed = fSpeed * GetFrameRate();
    pkDesc->m_fSpeedVar = fSpeedVar * pkDesc->m_fSpeed;

    pkDesc->m_fDirDeclination = NI_PI;
    pkDesc->m_fDirDeclinationVar = 0.0f;
    pkDesc->m_fDirPlanarAngle = 0.0f;
    pkDesc->m_fDirPlanarAngleVar = 0.0f;

    pkDesc->m_fSize = fSize;
    pkDesc->m_fSizeVar = fSizeVar;

    pkDesc->m_fEmitStart = kEmitStart * sfTimeFactor;
    pkDesc->m_fEmitStop = kEmitStop * sfTimeFactor;

    pkDesc->m_fBirthRate = fPercentageShown * iBirthRate * GetFrameRate();
    pkDesc->m_fLifeSpan = kLifeSpan * sfTimeFactor;
    pkDesc->m_fLifeSpanVar = kLifeSpanVar * sfTimeFactor;
    pkDesc->m_bUseBirthRate = (iLimitUsingTotal == 0);
    pkDesc->m_bSpawnOnDeath = (iSpawnType == 3);

    pkDesc->m_fEmitterWidth = fWidth;
    pkDesc->m_fEmitterHeight = fHeight;
    pkDesc->m_fEmitterDepth = 0.0f;

    pkDesc->m_bDieOnCollide = (iSpawnType == 1 || iSpawnType == 2);
    pkDesc->m_bSpawnOnCollide = (iSpawnType == 2);
    pkDesc->m_usNumGenerations = (iSpawnType == 0 ? 0 : iNumSpawns);
    pkDesc->m_fPercentageSpawned = (float)iSpawnPercent * 0.01f;
    pkDesc->m_usMultiplier = iSpawnMultiplier;
    pkDesc->m_fSpeedChaos = fSpawnSpeedChaos * 0.01f;
    pkDesc->m_fDirChaos = fSpawnDirChaos;

    pkDesc->m_usNumParticles = (unsigned short)
        (fPercentageShown * iTotalParticles);

    pkDesc->m_fGrowFor = kGrowFor * sfTimeFactor;
    pkDesc->m_fFadeFor = kFadeFor * sfTimeFactor;

    pkDesc->m_fSpinTime = kSpinTime * sfTimeFactor;
    pkDesc->m_fSpinTimeVar = fSpinTimeVar;
    pkDesc->m_bRandomSpinAxis = (iSpinAxisType != 2);
    pkDesc->m_kSpinAxis = kSpinAxis;
    pkDesc->m_fSpinAxisVar = fSpinAxisVar;
    pkDesc->m_fSpinPhase = fSpinPhase;
    pkDesc->m_fSpinPhaseVar = fSpinPhaseVar;

    if (iParticleType == 2 && pkCommon->custnode)
    {
        // Instanced particles
        NiMAXHierConverter kHier(m_kAnimStart, m_kAnimEnd);

        unsigned int uiNumMutations = pkCommon->nlist.Count();

        pkDesc->m_usNumMeshes = uiNumMutations + 1;

        pkDesc->m_pspMeshes = new NiAVObjectPtr[uiNumMutations + 1];

        NiNodePtr spResult;
        for (unsigned int i = 0; i < uiNumMutations; i++)
        {
            int iStatus = kHier.BuildNode(pkIntf, pkCommon->nlist[i], 
                &spResult, pkParentScale, false, false);
            ReplaceRoot(&spResult);
            pkDesc->m_pspMeshes[i + 1] = spResult;
        }

        int iStatus = kHier.BuildNode(pkIntf, pkCommon->custnode, &spResult, 
            pkParentScale, false, false);
        ReplaceRoot(&spResult);
        pkDesc->m_pspMeshes[0] = spResult;
    }
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::ExtractPArray(INode* pkMaxNode, NiNode* pkNode,
    Interface* pkIntf, SimpleParticle* pkPart, NiPSysDesc* pkDesc, 
    ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    PArrayParticle* pkPArray = (PArrayParticle*) pkPart;
    IParamBlock* pkPBlock = pkPart->pblock;
    
    // Emitter
    pkDesc->m_pkEmitter = pkPArray->distnode;

    // Basic Parameters Rollout
    int iParticleFormation;
    pkPBlock->GetValue(PBPARR_DISTRIBUTION, 0, iParticleFormation, FOREVER);
    int iDistinctPoints;
    pkPBlock->GetValue(PBPARR_EMITTERCOUNT, 0, iDistinctPoints, FOREVER);
    int iUseSelectedSubobjects;
    pkPBlock->GetValue(PBPARR_USESELECTED, 0, iUseSelectedSubobjects, FOREVER);
    float fWidth;
    pkPBlock->GetValue(PBPARR_EMITRWID, 0, fWidth, FOREVER);
    int iShowEmitter, iViewportDisplayType;
    pkPBlock->GetValue(PBPARR_EMITRHID, 0, iShowEmitter, FOREVER);
    pkPBlock->GetValue(PBPARR_VIEWPORTSHOWS, 0, iViewportDisplayType, FOREVER);
    float fPercentageShown;
    pkPBlock->GetValue(PBPARR_DISPLAYPORTION, 0, fPercentageShown, FOREVER);

    // Particle Generation Rollout
    int iLimitUsingTotal, iBirthRate, iTotalParticles;
    pkPBlock->GetValue(PBPARR_BIRTHMETHOD, 0, iLimitUsingTotal, FOREVER);
    pkPBlock->GetValue(PBPARR_PBIRTHRATE, 0, iBirthRate, FOREVER);
    pkPBlock->GetValue(PBPARR_PTOTALNUMBER, 0, iTotalParticles, FOREVER);
    float fSpeed, fSpeedVar;
    pkPBlock->GetValue(PBPARR_SPEED, 0, fSpeed, FOREVER);
    pkPBlock->GetValue(PBPARR_SPEEDVAR, 0, fSpeedVar, FOREVER);
    float fDivergence;
    pkPBlock->GetValue(PBPARR_ANGLEDIV, 0, fDivergence, FOREVER);
    TimeValue kEmitStart, kEmitStop;
    pkPBlock->GetValue(PBPARR_EMITSTART, 0, kEmitStart, FOREVER);
    pkPBlock->GetValue(PBPARR_EMITSTOP, 0, kEmitStop, FOREVER);
    TimeValue kDisplayUntil, kLifeSpan, kLifeSpanVar;
    pkPBlock->GetValue(PBPARR_DISPUNTIL, 0, kDisplayUntil, FOREVER);
    pkPBlock->GetValue(PBPARR_LIFE, 0, kLifeSpan, FOREVER);
    pkPBlock->GetValue(PBPARR_LIFEVAR, 0, kLifeSpanVar, FOREVER);
    int iSubFrameTime, iSubFrameTrans, iSubFrameRot;
    pkPBlock->GetValue(PBPARR_SUBFRAMETIME, 0, iSubFrameTime, FOREVER);
    pkPBlock->GetValue(PBPARR_SUBFRAMEMOVE, 0, iSubFrameTrans, FOREVER);
    pkPBlock->GetValue(PBPARR_SUBFRAMEROT, 0, iSubFrameRot, FOREVER);
    float fSize, fSizeVar;
    pkPBlock->GetValue(PBPARR_SIZE, 0, fSize, FOREVER);
    pkPBlock->GetValue(PBPARR_SIZEVAR, 0, fSizeVar, FOREVER);
    TimeValue kGrowFor, kFadeFor;
    pkPBlock->GetValue(PBPARR_GROWTIME, 0, kGrowFor, FOREVER);
    pkPBlock->GetValue(PBPARR_FADETIME, 0, kFadeFor, FOREVER);
    int iRandSeed;
    pkPBlock->GetValue(PBPARR_RNDSEED, 0, iRandSeed, FOREVER);

    // Particle Type Rollout
    int iParticleType, iStandardParticleType;
    pkPBlock->GetValue(PBPARR_PARTICLECLASS, 0, iParticleType, FOREVER);
    pkPBlock->GetValue(PBPARR_PARTICLETYPE, 0, iStandardParticleType, 
        FOREVER);
    float fMetaTension, fMetaTensionVar;
    pkPBlock->GetValue(PBPARR_METATENSION, 0, fMetaTension, FOREVER);
    pkPBlock->GetValue(PBPARR_METATENSIONVAR, 0, fMetaTensionVar, FOREVER);
    float fMetaCourseness, fMetaViewportCourseness;
    pkPBlock->GetValue(PBPARR_METACOURSE, 0, fMetaCourseness, FOREVER);
    pkPBlock->GetValue(PBPARR_METACOURSEV, 0, fMetaViewportCourseness, 
        FOREVER);
    int iMetaAutoCoarseness;
    pkPBlock->GetValue(PBPARR_METAAUTOCOARSE, 0, iMetaAutoCoarseness, 
        FOREVER);
    float fFragThickness;
    pkPBlock->GetValue(PBPARR_FRAGTHICKNESS, 0, fFragThickness, FOREVER);
    int iFragMethod, iFragCount;
    pkPBlock->GetValue(PBPARR_FRAGMETHOD, 0, iFragMethod, FOREVER);
    pkPBlock->GetValue(PBPARR_FRAGCOUNT, 0, iFragCount, FOREVER);
    float fFragSmoothingAngle;
    pkPBlock->GetValue(PBPARR_SMOOTHANG, 0, fFragSmoothingAngle, FOREVER);
    int iInstancedSubtree;
    pkPBlock->GetValue(PBPARR_USESUBTREE, 0, iInstancedSubtree, FOREVER);
    int iInstancedOffsetType;
    pkPBlock->GetValue(PBPARR_ANIMATIONOFFSET, 0, iInstancedOffsetType, 
        FOREVER);
    float fInstancedOffsetAmount;
    pkPBlock->GetValue(PBPARR_OFFSETAMOUNT, 0, fInstancedOffsetAmount, 
        FOREVER);
    int iMaterialMappingType;
    pkPBlock->GetValue(PBPARR_MAPPINGTYPE, 0, iMaterialMappingType, FOREVER);
    TimeValue kMappingTime;
    pkPBlock->GetValue(PBPARR_MAPPINGTIME, 0, kMappingTime, FOREVER);
    float fMappingDistance;
    pkPBlock->GetValue(PBPARR_MAPPINGDIST, 0, fMappingDistance, FOREVER);
    
    int iOutsideMat, iEdgeMat, iBacksideMat;
    pkPBlock->GetValue(PBPARR_FMAT, 0, iOutsideMat, FOREVER);
    pkPBlock->GetValue(PBPARR_EMAT, 0, iEdgeMat, FOREVER);
    pkPBlock->GetValue(PBPARR_BMAT, 0, iBacksideMat, FOREVER);

    // Rotation And Collision Rollout
    TimeValue kSpinTime;
    pkPBlock->GetValue(PBPARR_SPINTIME, 0, kSpinTime, FOREVER);
    float fSpinTimeVar;
    pkPBlock->GetValue(PBPARR_SPINTIMEVAR, 0, fSpinTimeVar, FOREVER);
    float fSpinPhase, fSpinPhaseVar;
    pkPBlock->GetValue(PBPARR_SPINPHASE, 0, fSpinPhase, FOREVER);
    pkPBlock->GetValue(PBPARR_SPINPHASEVAR, 0, fSpinPhaseVar, FOREVER);
    int iSpinAxisType;
    pkPBlock->GetValue(PBPARR_SPINAXISTYPE, 0, iSpinAxisType, FOREVER);
    float fSpinStretch;
    pkPBlock->GetValue(PBPARR_STRETCH, 0, fSpinStretch, FOREVER);
    NiPoint3 kSpinAxis;
    pkPBlock->GetValue(PBPARR_SPINAXISX, 0, kSpinAxis.x, FOREVER);
    pkPBlock->GetValue(PBPARR_SPINAXISY, 0, kSpinAxis.y, FOREVER);
    pkPBlock->GetValue(PBPARR_SPINAXISZ, 0, kSpinAxis.z, FOREVER);
    float fSpinAxisVar;
    pkPBlock->GetValue(PBPARR_SPINAXISVAR, 0, fSpinAxisVar, FOREVER);
    int iParticleCollisionOn;
    pkPBlock->GetValue(PBPARR_PAIPCOLLIDE_ON, 0, iParticleCollisionOn, 
        FOREVER);
    int iParticleCollisionSteps;
    pkPBlock->GetValue(PBPARR_PAIPCOLLIDE_STEPS, 0, iParticleCollisionSteps, 
        FOREVER);
    float fParticleCollisionBounce, fParticleCollisionBounceVar;
    pkPBlock->GetValue(PBPARR_PAIPCOLLIDE_BOUNCE, 0, fParticleCollisionBounce, 
        FOREVER);
    pkPBlock->GetValue(PBPARR_PAIPCOLLIDE_BOUNCEVAR, 0, 
        fParticleCollisionBounceVar, FOREVER);

    // Object Motion Inheritance Rollout
    float fOMIInfluence, fOMIMultiplier, fOMIMultiplierVar;
    pkPBlock->GetValue(PBPARR_EMITVINFL, 0, fOMIInfluence, FOREVER);
    pkPBlock->GetValue(PBPARR_EMITVMULT, 0, fOMIMultiplier, FOREVER);
    pkPBlock->GetValue(PBPARR_EMITVMULTVAR, 0, fOMIMultiplierVar, FOREVER);

    // Bubble Motion Rollout
    float fBubbleAmp, fBubbleAmpVar;
    pkPBlock->GetValue(PBPARR_BUBLAMP, 0, fBubbleAmp, FOREVER);
    pkPBlock->GetValue(PBPARR_BUBLAMPVAR, 0, fBubbleAmpVar, FOREVER);
    TimeValue kBubblePeriod;
    pkPBlock->GetValue(PBPARR_BUBLPER, 0, kBubblePeriod, FOREVER);
    float fBubblePeriodVar;
    pkPBlock->GetValue(PBPARR_BUBLPERVAR, 0, fBubblePeriodVar, FOREVER);
    float fBubblePhase, fBubblePhaseVar;
    pkPBlock->GetValue(PBPARR_BUBLPHAS, 0, fBubblePhase, FOREVER);
    pkPBlock->GetValue(PBPARR_BUBLPHASVAR, 0, fBubblePhaseVar, FOREVER);

    // Particle Spawn Rollout
    int iSpawnType;
    pkPBlock->GetValue(PBPARR_SPAWNTYPE, 0, iSpawnType, FOREVER);
    TimeValue kPersist;
    pkPBlock->GetValue(PBPARR_PASPAWNDIEAFTER, 0, kPersist, FOREVER);
    float fPersistVar;
    pkPBlock->GetValue(PBPARR_PASPAWNDIEAFTERVAR, 0, fPersistVar, FOREVER);
    int iNumSpawns;
    pkPBlock->GetValue(PBPARR_SPAWNGENS, 0, iNumSpawns, FOREVER);
    int iSpawnPercent;
    pkPBlock->GetValue(PBPARR_SPAWNPERCENT, 0, iSpawnPercent, FOREVER);
    int iSpawnMultiplier;
    pkPBlock->GetValue(PBPARR_SPAWNCOUNT, 0, iSpawnMultiplier, FOREVER);
    float fSpawnMultiplierVar;
    pkPBlock->GetValue(PBPARR_SPAWNMULTVAR, 0, fSpawnMultiplierVar, FOREVER);
    float fSpawnDirChaos;
    pkPBlock->GetValue(PBPARR_SPAWNDIRCHAOS, 0, fSpawnDirChaos, FOREVER);
    float fSpawnSpeedChaos;
    pkPBlock->GetValue(PBPARR_SPAWNSPEEDCHAOS, 0, fSpawnSpeedChaos, FOREVER);
    int iSpawnSpeedSign;
    pkPBlock->GetValue(PBPARR_SPAWNSPEEDSIGN, 0, iSpawnSpeedSign, FOREVER);
    int iSpawnInheritSpeed;
    pkPBlock->GetValue(PBPARR_SPAWNINHERITV, 0, iSpawnInheritSpeed, FOREVER);
    int iSpawnFixedSpeed;
    pkPBlock->GetValue(PBPARR_SPAWNSPEEDFIXED, 0, iSpawnFixedSpeed, FOREVER);
    float fSpawnScaleChaos;
    pkPBlock->GetValue(PBPARR_SPAWNSCALECHAOS, 0, fSpawnScaleChaos, FOREVER);
    int iSpawnScaleSign;
    pkPBlock->GetValue(PBPARR_SPAWNSCALESIGN, 0, iSpawnScaleSign, FOREVER);
    int iSpawnFixedScale;
    pkPBlock->GetValue(PBPARR_SPAWNSCALEFIXED, 0, iSpawnFixedScale, FOREVER);
    TimeValue kSpawnLifeValue;
    pkPBlock->GetValue(PBPARR_SPAWNLIFEVLUE, 0, kSpawnLifeValue, FOREVER);

    // Unknown
    int iCustomMtl, iPANotDraft;
    pkPBlock->GetValue(PBPARR_CUSTOMMATERIAL, 0, iCustomMtl, FOREVER);
    pkPBlock->GetValue(PBPARR_PANOTDRAFT, 0, iPANotDraft, FOREVER);

    // Set up parameters
    pkDesc->m_fSpeed = fSpeed * GetFrameRate();
    pkDesc->m_fSpeedVar = fSpeedVar * pkDesc->m_fSpeed;

    pkDesc->m_fDirDeclination = 0.0f;
    pkDesc->m_fDirDeclinationVar = fDivergence * 0.5f;
    pkDesc->m_fDirPlanarAngle = 0.0f;
    pkDesc->m_fDirPlanarAngleVar = fDivergence * 0.5f;

    pkDesc->m_fSize = fSize;
    pkDesc->m_fSizeVar = fSizeVar;

    pkDesc->m_fEmitStart = kEmitStart * sfTimeFactor;
    pkDesc->m_fEmitStop = kEmitStop * sfTimeFactor;

    pkDesc->m_fBirthRate = fPercentageShown * iBirthRate * GetFrameRate();
    pkDesc->m_fLifeSpan = kLifeSpan * sfTimeFactor;
    pkDesc->m_fLifeSpanVar = kLifeSpanVar * sfTimeFactor;
    pkDesc->m_bUseBirthRate = (iLimitUsingTotal == 0);
    pkDesc->m_bSpawnOnDeath = (iSpawnType == 3);

    pkDesc->m_fEmitterWidth = 0.0f;
    pkDesc->m_fEmitterHeight = 0.0f;
    pkDesc->m_fEmitterDepth = 0.0f;

    pkDesc->m_bDieOnCollide = (iSpawnType == 1 || iSpawnType == 2);
    pkDesc->m_bSpawnOnCollide = (iSpawnType == 2);
    pkDesc->m_usNumGenerations = (iSpawnType == 0 ? 0 : iNumSpawns);
    pkDesc->m_fPercentageSpawned = (float)iSpawnPercent * 0.01f;
    pkDesc->m_usMultiplier = iSpawnMultiplier;
    pkDesc->m_fSpeedChaos = fSpawnSpeedChaos * 0.01f;
    pkDesc->m_fDirChaos = fSpawnDirChaos;

    pkDesc->m_usNumParticles = (unsigned short)
        (fPercentageShown * iTotalParticles);

    pkDesc->m_fGrowFor = kGrowFor * sfTimeFactor;
    pkDesc->m_fFadeFor = kFadeFor * sfTimeFactor;

    pkDesc->m_fSpinTime = kSpinTime * sfTimeFactor;
    pkDesc->m_fSpinTimeVar = fSpinTimeVar;
    pkDesc->m_bRandomSpinAxis = (iSpinAxisType != 2);
    pkDesc->m_kSpinAxis = kSpinAxis;
    pkDesc->m_fSpinAxisVar = fSpinAxisVar;
    pkDesc->m_fSpinPhase = fSpinPhase;
    pkDesc->m_fSpinPhaseVar = fSpinPhaseVar;

    if (iParticleType == 3 && pkPArray->custnode)
    {
        // Instanced particles
        NiMAXHierConverter kHier(m_kAnimStart, m_kAnimEnd);

        unsigned int uiNumMutations = pkPArray->nlist.Count();

        pkDesc->m_usNumMeshes = uiNumMutations + 1;

        pkDesc->m_pspMeshes = new NiAVObjectPtr[uiNumMutations + 1];

        NiNodePtr spResult;
        for (unsigned int i = 0; i < uiNumMutations; i++)
        {
            int iStatus = kHier.BuildNode(pkIntf, pkPArray->nlist[i], 
                &spResult, pkParentScale, false, false);
            ReplaceRoot(&spResult);
            pkDesc->m_pspMeshes[i + 1] = spResult;
        }

        int iStatus = kHier.BuildNode(pkIntf, pkPArray->custnode, &spResult, 
            pkParentScale, false, false);
        ReplaceRoot(&spResult);
        pkDesc->m_pspMeshes[0] = spResult;
    }
    else if (iParticleType == 2)
    {
        // Object fragments
        pkPArray->UpdateParticles(kEmitStart, NULL);
        unsigned int uiNumFrags = pkPArray->parts.Count();
        if (uiNumFrags)
        {
            NiMAXMaterialConverter kMtl(m_kAnimStart, m_kAnimEnd);

            NiPerParticleData* pkParticleData = 
                new NiPerParticleData[uiNumFrags];

            pkDesc->m_usNumParticles = uiNumFrags;
            pkDesc->m_usNumFrags = uiNumFrags;
            pkDesc->m_pkPos = new NiPoint3[uiNumFrags];
            pkDesc->m_pkVel = new NiPoint3[uiNumFrags];
            pkDesc->m_pspFrag = new NiTriShapePtr[uiNumFrags];
        
            Matrix3 kParticleM2WC = pkMaxNode->GetNodeTM(kEmitStart);
            Matrix3 kEmitterM2WC = pkPArray->distnode->GetNodeTM(kEmitStart);
            Matrix3 kInvParticleM2WC = Inverse(kParticleM2WC);
            Matrix3 kInvEmitterM2WC = Inverse(kEmitterM2WC);
            Matrix3 kPart2Emit = kEmitterM2WC * kInvParticleM2WC;

            // move psys to node space
            AffineParts kParts;
            decomp_affine(kPart2Emit, &kParts);

            Quat kQ = kParts.q;
            Point3 kP = kParts.t;
#if 0
            pkDesc->PArrayQ = kQ;
            pkDesc->PArrayPos.x = kP.x;
            pkDesc->PArrayPos.y = kP.y;
            pkDesc->PArrayPos.z = kP.z;

            // xform particles to local coords
            decomp_affine(kInvEmitterM2WC, &kParts);

            kQ = kParts.q;
            Matrix3 kRot;
            kQ.MakeMatrix(kRot);
            NiMatrix3 kNiRot;
            MaxToNI(kRot, kNiRot);

            for (unsigned int i = 0; i < uiNumFrags; i++)
            {
                NiMAXUV* pkNiMAXUV = NULL;

                NiMAXMaterialConverter::GetUVInfo(pkMaxNode->GetMtl(), 
                    m_kAnimStart, pkNiMAXUV, -1);

                NiTriShape* pkModel;

                NiMAXMeshConverter::ConvertMesh(&pkPArray->pmesh[i], &pkModel,
                    -1, 1, pkNiMAXUV, &kNiRot, false, pkParentScale, 
                    NULL, NULL, NULL, NULL);

                int iStatus = kMtl.Convert(pkMaxNode->GetMtl(), pkNode, 
                    pkModel, pkMaxNode, 0, pkNiMAXUV);

                if (pkNiMAXUV)
                {
                    delete pkNiMAXUV;
                }

                pkDesc->m_pkPos[i].x = pkPArray->storefrag[i].pos.x;
                pkDesc->m_pkPos[i].y = pkPArray->storefrag[i].pos.y;
                pkDesc->m_pkPos[i].z = pkPArray->storefrag[i].pos.z;
                pkDesc->m_pkVel[i].x = pkPArray->storefrag[i].vel.x;
                pkDesc->m_pkVel[i].y = pkPArray->storefrag[i].vel.y;
                pkDesc->m_pkVel[i].z = pkPArray->storefrag[i].vel.z;
                pkDesc->m_pspFrag[i] = pkModel;
            }
#endif
        }
    }

#if 0
    for (i = 0; i < usNumFrags; i++)
    {
        ComputeInfo(pkDesc, &pParticles[i]);
    }
#endif
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::ExtractPCloud(INode* pkMaxNode, Interface* pkIntf, 
    SimpleParticle* pkPart, NiPSysDesc* pkDesc, ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    PCloudParticle* pkPCld = (PCloudParticle*)pkPart;
    IParamBlock* pkPBlock = pkPart->pblock;

    // Basic Parameters Rollout
    int iEmitterType;
    pkPBlock->GetValue(PB_PCLD_CREATEIN, 0, iEmitterType, FOREVER);
    if (iEmitterType == 3)
        pkDesc->m_pkEmitter = pkPCld->distnode;
    float fWidth, fHeight, fDepth;
    pkPBlock->GetValue(PB_PCLD_EMITRHEIGHT, 0, fWidth, FOREVER);
    pkPBlock->GetValue(PB_PCLD_EMITRWID, 0, fHeight, FOREVER);
    pkPBlock->GetValue(PB_PCLD_EMITRDEPTH, 0, fDepth, FOREVER);
    int iShowEmitter, iViewportDisplayType;
    pkPBlock->GetValue(PB_PCLD_EMITRHID, 0, iShowEmitter, FOREVER);
    pkPBlock->GetValue(PB_PCLD_VIEWPORTSHOWS, 0, iViewportDisplayType, 
        FOREVER);
    float fPercentageShown;
    pkPBlock->GetValue(PB_PCLD_DISPLAYPORTION, 0, fPercentageShown, FOREVER);

    // Particle Generation Rollout
    int iLimitUsingTotal, iBirthRate, iTotalParticles;
    pkPBlock->GetValue(PB_PCLD_BIRTHMETHOD, 0, iLimitUsingTotal, FOREVER);
    pkPBlock->GetValue(PB_PCLD_PBIRTHRATE, 0, iBirthRate, FOREVER);
    pkPBlock->GetValue(PB_PCLD_PTOTALNUMBER, 0, iTotalParticles, FOREVER);
    float fSpeed, fSpeedVar;
    pkPBlock->GetValue(PB_PCLD_SPEED, 0, fSpeed, FOREVER);
    pkPBlock->GetValue(PB_PCLD_SPEEDVAR, 0, fSpeedVar, FOREVER);
    int iSpeedDirectionType;
    pkPBlock->GetValue(PB_PCLD_SPEEDDIR, 0, iSpeedDirectionType, FOREVER);
    NiPoint3 kSpeedDirection;
    pkPBlock->GetValue(PB_PCLD_DIRX, 0, kSpeedDirection.x, FOREVER);
    pkPBlock->GetValue(PB_PCLD_DIRY, 0, kSpeedDirection.y, FOREVER);
    pkPBlock->GetValue(PB_PCLD_DIRZ, 0, kSpeedDirection.z, FOREVER);
    float fSpeedDirectionVar;
    pkPBlock->GetValue(PB_PCLD_DIRVAR, 0, fSpeedDirectionVar, FOREVER);
    TimeValue kEmitStart, kEmitStop;
    pkPBlock->GetValue(PB_PCLD_EMITSTART, 0, kEmitStart, FOREVER);
    pkPBlock->GetValue(PB_PCLD_EMITSTOP, 0, kEmitStop, FOREVER);
    TimeValue kDisplayUntil, kLifeSpan, kLifeSpanVar;
    pkPBlock->GetValue(PB_PCLD_DISPUNTIL, 0, kDisplayUntil, FOREVER);
    pkPBlock->GetValue(PB_PCLD_LIFE, 0, kLifeSpan, FOREVER);
    pkPBlock->GetValue(PB_PCLD_LIFEVAR, 0, kLifeSpanVar, FOREVER);
    float fSize, fSizeVar;
    pkPBlock->GetValue(PB_PCLD_SIZE, 0, fSize, FOREVER);
    pkPBlock->GetValue(PB_PCLD_SIZEVAR, 0, fSizeVar, FOREVER);
    TimeValue kGrowFor, kFadeFor;
    pkPBlock->GetValue(PB_PCLD_GROWTIME, 0, kGrowFor, FOREVER);
    pkPBlock->GetValue(PB_PCLD_FADETIME, 0, kFadeFor, FOREVER);
    int iRandSeed;
    pkPBlock->GetValue(PB_PCLD_RNDSEED, 0, iRandSeed, FOREVER);

    // Particle Type Rollout
    int iParticleType, iStandardParticleType;
    pkPBlock->GetValue(PB_PCLD_PARTICLECLASS, 0, iParticleType, FOREVER);
    pkPBlock->GetValue(PB_PCLD_PARTICLETYPE, 0, iStandardParticleType, 
        FOREVER);
    float fMetaTension, fMetaTensionVar;
    pkPBlock->GetValue(PB_PCLD_METATENSION, 0, fMetaTension, FOREVER);
    pkPBlock->GetValue(PB_PCLD_METATENSIONVAR, 0, fMetaTensionVar, FOREVER);
    float fMetaCourseness, fMetaViewportCourseness;
    pkPBlock->GetValue(PB_PCLD_METACOURSE, 0, fMetaCourseness, FOREVER);
    pkPBlock->GetValue(PB_PCLD_METACOURSEV, 0, fMetaViewportCourseness, 
        FOREVER);
    int iMetaAutoCoarseness;
    pkPBlock->GetValue(PB_PCLD_METAAUTOCOARSE, 0, iMetaAutoCoarseness, 
        FOREVER);
    int iInstancedSubtree;
    pkPBlock->GetValue(PB_PCLD_USESUBTREE, 0, iInstancedSubtree, FOREVER);
    int iInstancedOffsetType;
    pkPBlock->GetValue(PB_PCLD_ANIMATIONOFFSET, 0, iInstancedOffsetType, 
        FOREVER);
    float fInstancedOffsetAmount;
    pkPBlock->GetValue(PB_PCLD_OFFSETAMOUNT, 0, fInstancedOffsetAmount, 
        FOREVER);
    int iMaterialMappingType;
    pkPBlock->GetValue(PB_PCLD_MAPPINGTYPE, 0, iMaterialMappingType, FOREVER);
    TimeValue kMappingTime;
    pkPBlock->GetValue(PB_PCLD_MAPPINGTIME, 0, kMappingTime, FOREVER);
    float fMappingDistance;
    pkPBlock->GetValue(PB_PCLD_MAPPINGDIST, 0, fMappingDistance, FOREVER);

    // Rotation And Collision Rollout
    TimeValue kSpinTime;
    pkPBlock->GetValue(PB_PCLD_SPINTIME, 0, kSpinTime, FOREVER);
    float fSpinTimeVar;
    pkPBlock->GetValue(PB_PCLD_SPINTIMEVAR, 0, fSpinTimeVar, FOREVER);
    float fSpinPhase, fSpinPhaseVar;
    pkPBlock->GetValue(PB_PCLD_SPINPHASE, 0, fSpinPhase, FOREVER);
    pkPBlock->GetValue(PB_PCLD_SPINPHASEVAR, 0, fSpinPhaseVar, FOREVER);
    int iSpinAxisType;
    pkPBlock->GetValue(PB_PCLD_SPINAXISTYPE, 0, iSpinAxisType, FOREVER);
    float fSpinStretch;
    pkPBlock->GetValue(PB_PCLD_STRETCH, 0, fSpinStretch, FOREVER);
    NiPoint3 kSpinAxis;
    pkPBlock->GetValue(PB_PCLD_SPINAXISX, 0, kSpinAxis.x, FOREVER);
    pkPBlock->GetValue(PB_PCLD_SPINAXISY, 0, kSpinAxis.y, FOREVER);
    pkPBlock->GetValue(PB_PCLD_SPINAXISZ, 0, kSpinAxis.z, FOREVER);
    float fSpinAxisVar;
    pkPBlock->GetValue(PB_PCLD_SPINAXISVAR, 0, fSpinAxisVar, FOREVER);
    int iParticleCollisionOn;
    pkPBlock->GetValue(PB_PCLD_PCIPCOLLIDE_ON, 0, iParticleCollisionOn, 
        FOREVER);
    int iParticleCollisionSteps;
    pkPBlock->GetValue(PB_PCLD_PCIPCOLLIDE_STEPS, 0, iParticleCollisionSteps, 
        FOREVER);
    float fParticleCollisionBounce, fParticleCollisionBounceVar;
    pkPBlock->GetValue(PB_PCLD_PCIPCOLLIDE_BOUNCE, 0, fParticleCollisionBounce, 
        FOREVER);
    pkPBlock->GetValue(PB_PCLD_PCIPCOLLIDE_BOUNCEVAR, 0, 
        fParticleCollisionBounceVar, FOREVER);

    // Object Motion Inheritance Rollout
    float fOMIInfluence, fOMIMultiplier, fOMIMultiplierVar;
    pkPBlock->GetValue(PB_PCLD_EMITVINFL, 0, fOMIInfluence, FOREVER);
    pkPBlock->GetValue(PB_PCLD_EMITVMULT, 0, fOMIMultiplier, FOREVER);
    pkPBlock->GetValue(PB_PCLD_EMITVMULTVAR, 0, fOMIMultiplierVar, FOREVER);

    // Bubble Motion Rollout
    float fBubbleAmp, fBubbleAmpVar;
    pkPBlock->GetValue(PB_PCLD_BUBLAMP, 0, fBubbleAmp, FOREVER);
    pkPBlock->GetValue(PB_PCLD_BUBLAMPVAR, 0, fBubbleAmpVar, FOREVER);
    TimeValue kBubblePeriod;
    pkPBlock->GetValue(PB_PCLD_BUBLPER, 0, kBubblePeriod, FOREVER);
    float fBubblePeriodVar;
    pkPBlock->GetValue(PB_PCLD_BUBLPERVAR, 0, fBubblePeriodVar, FOREVER);
    float fBubblePhase, fBubblePhaseVar;
    pkPBlock->GetValue(PB_PCLD_BUBLPHAS, 0, fBubblePhase, FOREVER);
    pkPBlock->GetValue(PB_PCLD_BUBLPHASVAR, 0, fBubblePhaseVar, FOREVER);

    // Particle Spawn Rollout
    int iSpawnType;
    pkPBlock->GetValue(PB_PCLD_SPAWNTYPE, 0, iSpawnType, FOREVER);
    TimeValue kPersist;
    pkPBlock->GetValue(PB_PCLD_SPAWNDIEAFTER, 0, kPersist, FOREVER);
    float fPersistVar;
    pkPBlock->GetValue(PB_PCLD_SPAWNDIEAFTERVAR, 0, fPersistVar, FOREVER);
    int iNumSpawns;
    pkPBlock->GetValue(PB_PCLD_SPAWNGENS, 0, iNumSpawns, FOREVER);
    int iSpawnPercent;
    pkPBlock->GetValue(PB_PCLD_SPAWNPERCENT, 0, iSpawnPercent, FOREVER);
    int iSpawnMultiplier;
    pkPBlock->GetValue(PB_PCLD_SPAWNCOUNT, 0, iSpawnMultiplier, FOREVER);
    float fSpawnMultiplierVar;
    pkPBlock->GetValue(PB_PCLD_SPAWNMULTVAR, 0, fSpawnMultiplierVar, FOREVER);
    float fSpawnDirChaos;
    pkPBlock->GetValue(PB_PCLD_SPAWNDIRCHAOS, 0, fSpawnDirChaos, FOREVER);
    float fSpawnSpeedChaos;
    pkPBlock->GetValue(PB_PCLD_SPAWNSPEEDCHAOS, 0, fSpawnSpeedChaos, FOREVER);
    int iSpawnSpeedSign;
    pkPBlock->GetValue(PB_PCLD_SPAWNSPEEDSIGN, 0, iSpawnSpeedSign, FOREVER);
    int iSpawnInheritSpeed;
    pkPBlock->GetValue(PB_PCLD_SPAWNINHERITV, 0, iSpawnInheritSpeed, FOREVER);
    int iSpawnFixedSpeed;
    pkPBlock->GetValue(PB_PCLD_SPAWNSPEEDFIXED, 0, iSpawnFixedSpeed, FOREVER);
    float fSpawnScaleChaos;
    pkPBlock->GetValue(PB_PCLD_SPAWNSCALECHAOS, 0, fSpawnScaleChaos, FOREVER);
    int iSpawnScaleSign;
    pkPBlock->GetValue(PB_PCLD_SPAWNSCALESIGN, 0, iSpawnScaleSign, FOREVER);
    int iSpawnFixedScale;
    pkPBlock->GetValue(PB_PCLD_SPAWNSCALEFIXED, 0, iSpawnFixedScale, FOREVER);
    TimeValue kSpawnLifeValue;
    pkPBlock->GetValue(PB_PCLD_SPAWNLIFEVLUE, 0, kSpawnLifeValue, FOREVER);

    // Unknown
    int iCustomMtl, iPCNotDraft;
    pkPBlock->GetValue(PB_PCLD_CUSTOMMTL, 0, iCustomMtl, FOREVER);
    pkPBlock->GetValue(PB_PCLD_PCNOTDRAFT, 0, iPCNotDraft, FOREVER);

    // Set up parameters
    pkDesc->m_fSpeed = fSpeed * GetFrameRate();
    pkDesc->m_fSpeedVar = fSpeedVar * pkDesc->m_fSpeed;

    if (iSpeedDirectionType != 1)
    {
        // Random direction or "reference object" - random
        pkDesc->m_fDirDeclination = 0.0f;
        pkDesc->m_fDirDeclinationVar = NI_PI;
        pkDesc->m_fDirPlanarAngle = 0.0f;
        pkDesc->m_fDirPlanarAngleVar = NI_TWO_PI;
    }
    else
    {
        // Specified direction
        pkDesc->m_fDirDeclination = NiACos(kSpeedDirection.z /
            kSpeedDirection.Length());
        pkDesc->m_fDirDeclinationVar = NI_PI * fSpeedDirectionVar;
        if (kSpeedDirection.x != 0.0f)
        {
            pkDesc->m_fDirPlanarAngle = NiATan(kSpeedDirection.y / 
                kSpeedDirection.x);
            if (kSpeedDirection.y < 0.0f)
            {
                pkDesc->m_fDirPlanarAngle += NI_PI;
            }
        }
        else
        {
            if (kSpeedDirection.y > 0.0f)
            {
                pkDesc->m_fDirPlanarAngle = NI_HALF_PI;
            }
            else if (kSpeedDirection.y < 0.0f)
            {
                pkDesc->m_fDirPlanarAngle = 3.0f * NI_HALF_PI;
            }
            else
            {
                pkDesc->m_fDirPlanarAngle = 0.0f;
            }
        }
        pkDesc->m_fDirPlanarAngleVar = NI_TWO_PI * fSpeedDirectionVar;
    }

    pkDesc->m_fSize = fSize;
    pkDesc->m_fSizeVar = fSizeVar;

    pkDesc->m_fEmitStart = kEmitStart * sfTimeFactor;
    pkDesc->m_fEmitStop = kEmitStop * sfTimeFactor;

    pkDesc->m_fBirthRate = fPercentageShown * iBirthRate * GetFrameRate();
    pkDesc->m_fLifeSpan = kLifeSpan * sfTimeFactor;
    pkDesc->m_fLifeSpanVar = kLifeSpanVar * sfTimeFactor;
    pkDesc->m_bUseBirthRate = (iLimitUsingTotal == 0);
    pkDesc->m_bSpawnOnDeath = (iSpawnType == 3);

    pkDesc->m_fEmitterWidth = fWidth;
    pkDesc->m_fEmitterHeight = fHeight;
    pkDesc->m_fEmitterDepth = fDepth;

    pkDesc->m_bDieOnCollide = (iSpawnType == 1 || iSpawnType == 2);
    pkDesc->m_bSpawnOnCollide = (iSpawnType == 2);
    pkDesc->m_usNumGenerations = (iSpawnType == 0 ? 0 : iNumSpawns);
    pkDesc->m_fPercentageSpawned = (float)iSpawnPercent * 0.01f;
    pkDesc->m_usMultiplier = iSpawnMultiplier;
    pkDesc->m_fSpeedChaos = fSpawnSpeedChaos * 0.01f;
    pkDesc->m_fDirChaos = fSpawnDirChaos;

    pkDesc->m_usNumParticles = (unsigned short)
        (fPercentageShown * iTotalParticles);

    pkDesc->m_fGrowFor = kGrowFor * sfTimeFactor;
    pkDesc->m_fFadeFor = kFadeFor * sfTimeFactor;

    pkDesc->m_fSpinTime = kSpinTime * sfTimeFactor;
    pkDesc->m_fSpinTimeVar = fSpinTimeVar;
    pkDesc->m_bRandomSpinAxis = (iSpinAxisType != 2);
    pkDesc->m_kSpinAxis = kSpinAxis;
    pkDesc->m_fSpinAxisVar = fSpinAxisVar;
    pkDesc->m_fSpinPhase = fSpinPhase;
    pkDesc->m_fSpinPhaseVar = fSpinPhaseVar;

    if (iParticleType == 2 && pkPCld->custnode)
    {
        // Instanced particles
        NiMAXHierConverter kHier(m_kAnimStart, m_kAnimEnd);

        unsigned int uiNumMutations = pkPCld->nlist.Count();

        pkDesc->m_usNumMeshes = uiNumMutations + 1;

        pkDesc->m_pspMeshes = new NiAVObjectPtr[uiNumMutations + 1];

        NiNodePtr spResult;
        for (unsigned int i = 0; i < uiNumMutations; i++)
        {
            int iStatus = kHier.BuildNode(pkIntf, pkPCld->nlist[i], &spResult, 
                pkParentScale, false, false);
            ReplaceRoot(&spResult);
            pkDesc->m_pspMeshes[i + 1] = spResult;
        }

        int iStatus = kHier.BuildNode(pkIntf, pkPCld->custnode, &spResult, 
            pkParentScale, false, false);
        ReplaceRoot(&spResult);
        pkDesc->m_pspMeshes[0] = spResult;
    }
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::ExtractOldPSys(INode* pkMaxNode, 
    SimpleParticle* pkPart, NiPSysDesc* pkDesc)
{
    CHECK_MEMORY();
    Class_ID eID = pkPart->ClassID();
    IParamBlock* pkPBlock = pkPart->pblock;

    // Particles section
    int iViewportNum, iRenderNum;
    pkPBlock->GetValue(PB_VPTPARTICLES, m_kAnimStart, iViewportNum, FOREVER);
    pkPBlock->GetValue(PB_RNDPARTICLES, m_kAnimStart, iRenderNum, FOREVER);
    float fSize;
    pkPBlock->GetValue(PB_DROPSIZE, m_kAnimStart, fSize, FOREVER);
    float fSpeed, fSpeedVar;
    pkPBlock->GetValue(PB_SPEED, m_kAnimStart, fSpeed, FOREVER);
    pkPBlock->GetValue(PB_VARIATION, m_kAnimStart, fSpeedVar, FOREVER);
    float fTumbleAmount = 0.0f, fTumbleRate = 0.0f;
    if (eID == Class_ID(SNOW_CLASS_ID, 0))
    {
        pkPBlock->GetValue(PB_TUMBLE, m_kAnimStart, fTumbleAmount, FOREVER);
        pkPBlock->GetValue(PB_SCALE, m_kAnimStart, fTumbleRate, FOREVER);
    }

    // Render
    int iDisplayType;
    pkPBlock->GetValue(PB_DISPTYPE, m_kAnimStart, iDisplayType, FOREVER);

    // Timing
    TimeValue kEmitStart, kLifeSpan;
    pkPBlock->GetValue(PB_STARTTIME, m_kAnimStart, kEmitStart, FOREVER);
    pkPBlock->GetValue(PB_LIFETIME, m_kAnimStart, kLifeSpan, FOREVER);
    float fBirthRate;
    pkPBlock->GetValue(PB_BIRTHRATE, m_kAnimStart, fBirthRate, FOREVER);
    int iMaxSustainable;
    pkPBlock->GetValue(PB_CONSTANT, m_kAnimStart, iMaxSustainable, FOREVER);

    // Emitter
    float fWidth, fHeight;
    pkPBlock->GetValue(PB_EMITTERWIDTH, m_kAnimStart, fWidth, FOREVER);
    pkPBlock->GetValue(PB_EMITTERHEIGHT, m_kAnimStart, fHeight, FOREVER);
    int iHideEmitter;
    pkPBlock->GetValue(PB_HIDEEMITTER, m_kAnimStart, iHideEmitter, FOREVER);

    // Unknown
    int iRender;
    pkPBlock->GetValue(PB_RENDER, m_kAnimStart, iRender, FOREVER);

    // Set up parameters
    pkDesc->m_fSpeed = 0.4f * fSpeed * GetFrameRate();
    pkDesc->m_fSpeedVar = 0.4f * fSpeedVar * GetFrameRate();

    pkDesc->m_fDirDeclination = NI_PI;
    pkDesc->m_fDirDeclinationVar = NiATan(fSpeedVar / (2.0f * fSpeed));
    pkDesc->m_fDirPlanarAngle = 0.0f;
    pkDesc->m_fDirPlanarAngleVar = 0.0f;

    pkDesc->m_fSize = fSize;

    pkDesc->m_fEmitStart = kEmitStart * sfTimeFactor;
    pkDesc->m_fEmitStop = m_kAnimEnd * sfTimeFactor;
 
    pkDesc->m_fBirthRate = fBirthRate / sfTimeFactor;
    pkDesc->m_fLifeSpan = kLifeSpan * sfTimeFactor;
    pkDesc->m_bUseBirthRate = (iMaxSustainable == 0);
    pkDesc->m_fEmitterWidth = fWidth;
    pkDesc->m_fEmitterHeight = fHeight;
    pkDesc->m_fEmitterDepth = 0.0f;

    pkDesc->m_usNumParticles = iViewportNum;

    pkDesc->m_fSpinTime = fTumbleAmount * fTumbleRate;
    pkDesc->m_bRandomSpinAxis = true;

    if (eID == Class_ID(SNOW_CLASS_ID, 0))
    {
        NiTriShape* pkResult;

        // Build flake
        BuildFlake(&pkResult, fSize);

        pkDesc->m_usNumMeshes = 1;
        pkDesc->m_pspMeshes = new NiAVObjectPtr[1];
        pkDesc->m_pspMeshes[0] = pkResult;
    }

    CHECK_MEMORY();
    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::BuildFlake(NiTriShape** ppkResult, float fSize)
{
     CHECK_MEMORY();
   NiPoint3* pkVerts = new NiPoint3[8];
    if (pkVerts == NULL)
        return(W3D_STAT_NO_MEMORY);

    NiPoint3* pkNorms = new NiPoint3[8];
    if (pkNorms == NULL)
        return(W3D_STAT_NO_MEMORY);

    NiPoint2* pkUVs = new NiPoint2[8];
    if (pkUVs == NULL)
        return(W3D_STAT_NO_MEMORY);

    unsigned short* pkIndices = new unsigned short[12];
    if (pkIndices == NULL)
        return(W3D_STAT_NO_MEMORY);

    pkVerts[0] = pkVerts[4] = NiPoint3(-fSize, 0.0f, -fSize);
    pkVerts[1] = pkVerts[5] = NiPoint3(fSize, 0.0f, -fSize);
    pkVerts[2] = pkVerts[6] = NiPoint3(fSize, 0.0f, fSize);
    pkVerts[3] = pkVerts[7] = NiPoint3(-fSize, 0.0f, fSize);

    for (unsigned int i = 0; i < 4; i++)
    {
        pkNorms[i] = NiPoint3(0.0f, 1.0f, 0.0f);
        pkNorms[i+4] = NiPoint3(0.0f, -1.0f, 0.0f);
    }

    pkUVs[0] = pkUVs[4] = NiPoint2(0.0f, 1.0f);
    pkUVs[1] = pkUVs[5] = NiPoint2(1.0f, 1.0f);
    pkUVs[2] = pkUVs[6] = NiPoint2(1.0f, 0.0f);
    pkUVs[3] = pkUVs[7] = NiPoint2(0.0f, 0.0f);

    pkIndices[0] = 0;
    pkIndices[1] = 1;
    pkIndices[2] = 2;

    pkIndices[3] = 0;
    pkIndices[4] = 2;
    pkIndices[5] = 3;

    pkIndices[6] = 4;
    pkIndices[7] = 6;
    pkIndices[8] = 5;

    pkIndices[9] = 4;
    pkIndices[10] = 7;
    pkIndices[11] = 6;

    *ppkResult = new NiTriShape(8, pkVerts, pkNorms, NULL, pkUVs, 1,
        NiGeometryData::NBT_METHOD_NONE, 4, pkIndices);
    if (*ppkResult == NULL)
        return(W3D_STAT_NO_MEMORY);
    else
        return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
NiParticleSystemController* NiMAXOldPSysConverter::CreatePSys(
    NiPSysDesc* pkDesc)
{
    CHECK_MEMORY();
    NiParticleSystemController* pkPSystem = new NiParticleSystemController;

    if (NiMAXConverter::GetUseAppTime())
        pkPSystem->SetAnimType(NiTimeController::APP_TIME);
    else
        pkPSystem->SetAnimType(NiTimeController::APP_INIT);

    pkPSystem->SetBeginKeyTime(m_kAnimStart * sfTimeFactor);
    pkPSystem->SetEndKeyTime(m_kAnimEnd * sfTimeFactor);

    pkPSystem->SetSpeed(pkDesc->m_fSpeed);
    pkPSystem->SetSpeedVar(pkDesc->m_fSpeedVar);
    pkPSystem->SetDeclination(pkDesc->m_fDirDeclination);
    pkPSystem->SetDeclinationVar(pkDesc->m_fDirDeclinationVar);
    pkPSystem->SetPlanarAngle(pkDesc->m_fDirPlanarAngle);
    pkPSystem->SetPlanarAngleVar(pkDesc->m_fDirPlanarAngleVar);

    pkPSystem->SetInitialSize(pkDesc->m_fSize * 0.5f);

    pkPSystem->SetEmitStart(pkDesc->m_fEmitStart);
    pkPSystem->SetEmitStop(pkDesc->m_fEmitStop);
    pkPSystem->SetCycleType(NiTimeController::LOOP);
    
    // want to reset particle systems in viewer, to replicate 
    // MAX Play button behavior, but don't reset for exported nifs.
    if (NiMAXConverter::GetViewerRun())
        pkPSystem->SetResetParticleSystem(true);
    else
        pkPSystem->SetResetParticleSystem(false);

    pkPSystem->SetBirthRate(pkDesc->m_fBirthRate);
    pkPSystem->SetLifeSpan(pkDesc->m_fLifeSpan);
    pkPSystem->SetLifeSpanVar(pkDesc->m_fLifeSpanVar);
    pkPSystem->SetUseBirthRate(pkDesc->m_bUseBirthRate);
    pkPSystem->SetSpawnOnDeath(pkDesc->m_bSpawnOnDeath);

    pkPSystem->SetEmitterWidth(pkDesc->m_fEmitterWidth);
    pkPSystem->SetEmitterHeight(pkDesc->m_fEmitterHeight);
    pkPSystem->SetEmitterDepth(pkDesc->m_fEmitterDepth);

    pkPSystem->SetNumSpawnGenerations(pkDesc->m_usNumGenerations);
    pkPSystem->SetPercentageSpawned(pkDesc->m_fPercentageSpawned);
    pkPSystem->SetSpawnMultiplier(pkDesc->m_usMultiplier);
    pkPSystem->SetSpawnedSpeedChaos(pkDesc->m_fSpeedChaos);
    pkPSystem->SetSpawnedDirChaos(pkDesc->m_fDirChaos);

    // Put particle control and emitter on a list to resolve emitter pointer 
    //   after all the nodes are converted
    if (pkDesc->m_pkEmitter)
    {
        ParticleEmitterInfo* pkParticleEmitterInfo = new ParticleEmitterInfo;
        if (pkParticleEmitterInfo)
        {
            pkParticleEmitterInfo->pkEmitter = pkDesc->m_pkEmitter;
            pkParticleEmitterInfo->pkControl = pkPSystem;
        
            ms_kEmitterList.AddHead(pkParticleEmitterInfo);
        }
    }

    if (pkDesc->m_fGrowFor > 0.0f || pkDesc->m_fFadeFor > 0.0f)
    {
        NiParticleGrowFade* pkGrowFadeMod = new NiParticleGrowFade;
        pkGrowFadeMod->SetGrowFor(pkDesc->m_fGrowFor);
        pkGrowFadeMod->SetFadeFor(pkDesc->m_fFadeFor);
        pkGrowFadeMod->SetTarget(pkPSystem);
    }

    if (pkDesc->m_bColorAges)
    {
        NiParticleColorModifier* pkColorMod = new NiParticleColorModifier;

        NiLinColorKey* pKeys = pkDesc->m_pkColors;
        assert(pKeys);

        NiColorData* pkColorData = new NiColorData;
        pkColorData->ReplaceAnim(pKeys, pkDesc->m_uiNumColorKeys, NiAnimationKey::LINKEY);

        pkColorMod->SetColorData(pkColorData);
        pkColorMod->SetTarget(pkPSystem);
    }

    if (pkDesc->m_usNumMeshes > 0)
    {
        NiParticleMeshModifier* pkMeshMod = new NiParticleMeshModifier;

        for (unsigned int i = 0; i < pkDesc->m_usNumMeshes; i++)
        {
            pkMeshMod->SetMeshAt(i, pkDesc->m_pspMeshes[i]);
        }

        pkMeshMod->SetTarget(pkPSystem);
    }

    if (pkDesc->m_fSpinTime != 0.0f || pkDesc->m_fSpinTimeVar != 0.0f)
    {
        NiParticleRotation* pkRotationMod = new NiParticleRotation;
        pkRotationMod->SetRandomInitialAxis(pkDesc->m_bRandomSpinAxis);
        pkDesc->m_kSpinAxis.Unitize();
        pkRotationMod->SetInitialAxis(pkDesc->m_kSpinAxis);
        if (!IsTrue(NiMAXOptions::GetValue(NI_USEOLDSPINTIME)) && 
            pkDesc->m_fSpinTime != 0.0f)
        {
            pkDesc->m_fSpinTime = NI_TWO_PI / pkDesc->m_fSpinTime;
        }
        pkRotationMod->SetRotationSpeed(pkDesc->m_fSpinTime);
        pkRotationMod->SetTarget(pkPSystem);
    }
    CHECK_MEMORY();

    return(pkPSystem);
}
//---------------------------------------------------------------------------
#if 0
int NiMAXOldPSysConverter::ComputeInfo(NiPSysDesc* pkDesc, 
    NiParticleSystemController::ParticleData* pkPart)
{
// LamTs, W, Ts

    pPart->aa.ang = 0.0f;
    pPart->aa.axis.x = NiSymmetricRandom();
    pPart->aa.axis.y = NiSymmetricRandom();
    pPart->aa.axis.z = NiSymmetricRandom();

    if (pkDesc->iAxisEntered)
    {   
        pPart->aa.axis = pkDesc->axis;
        Normalize(&pPart->aa.axis);

#if 0                
        if (pkDesc->fAxisVar > 0.0f)
            VectorVar(&pPart->aa.axis, pkDesc->fAxisVar, NI_PI);
#endif
    }
    else 
        Normalize(&pPart->aa.axis);

//    pPart->fLife = pkDesc->fLife + Rnd11() * pkDesc->fLifeVariation;

    float fTmp;
    fTmp = pkDesc->fSpinTime * (1.0f + NiSymmetricRandom() * 
          pkDesc->fSpinTimeVariation);

    if (fTmp > 0.0001f || fTmp < -0.0001f)
        pPart->fAngV = (2.0f * NI_PI) / fTmp;
    else
        pPart->fAngV = 0.0f;
    return(W3D_STAT_OK);
}
#endif
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::ExtractForces(Interface* pkIntf, INode* pkMaxNode, 
    NiParticleSystemController* pkPSystem, NiPSysDesc* pkDesc, 
    ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    if (!pkPSystem)
        return W3D_STAT_FAILED;

    for (int i = 0; i < pkMaxNode->NumRefs(); i++)
    {
        ReferenceTarget* pkRefTarg = pkMaxNode->GetReference(i);
        
        if (pkRefTarg && 
            pkRefTarg->ClassID() == Class_ID(WSM_DERIVOB_CLASS_ID, 0))
        {
            IDerivedObject* pkWSMDerObj = (IDerivedObject*)pkRefTarg;
            
            for (int j = 0; j < pkWSMDerObj->NumModifiers(); j++)
            {
                Modifier* pkMod = pkWSMDerObj->GetModifier(j);
                
                Class_ID eModID = pkMod->ClassID();
                
                if (eModID == Class_ID(DEFLECTMOD_CLASS_ID, 0))
                {
                    DeflectMod* pkDef = (DeflectMod*)pkMod;
                                        
                    float fBounce, fWidth, fHeight;
#if MAX_RELEASE < 4000
                    IParamBlock* pkPBlock = pkDef->deflect.obj->pblock;
                    pkPBlock->GetValue(PB_BOUNCE,m_kAnimStart,fBounce,FOREVER);
                    pkPBlock->GetValue(PB_WIDTH,m_kAnimStart,fWidth,FOREVER);
                    pkPBlock->GetValue(PB_HEIGHT,m_kAnimStart,fHeight,FOREVER);
#else
                    IParamBlock2* pkPBlock2 = pkDef->deflect.obj->pblock2;
                    pkPBlock2->GetValue(deflect_bounce,m_kAnimStart,fBounce,FOREVER);
                    pkPBlock2->GetValue(deflect_width,m_kAnimStart,fWidth,FOREVER);
                    pkPBlock2->GetValue(deflect_height,m_kAnimStart,fHeight,FOREVER);
#endif
                    
                    Matrix3 kDeflectXform =
                        pkDef->deflect.node->GetNodeTM(m_kAnimStart);
                    Matrix3 kParticleXform = 
                        pkMaxNode->GetNodeTM(m_kAnimStart);
                    Matrix3 kDef2PartXform = 
                        kDeflectXform*Inverse(kParticleXform);
                    
                    Point3 kNorm;
                    kNorm.x = 0.0f;
                    kNorm.y = 0.0f;
                    kNorm.z = 1.0f;
                    kNorm = VectorTransform(kDef2PartXform, kNorm);
                    kNorm = Normalize(kNorm);
                    
                    Point3 kX;
                    kX.x = fWidth;
                    kX.y = 0.0f;
                    kX.z = 0.0f;
                    kX = VectorTransform(kDef2PartXform, kX);
                    fWidth = Length(kX);
                    kX = Normalize(kX);
                    
                    Point3 kY;
                    kY.x = 0.0f;
                    kY.y = fHeight;
                    kY.z = 0.0f;
                    kY = VectorTransform(kDef2PartXform, kY);
                    fHeight = Length(kY);
                    kY = Normalize(kY);
                    
//                    kPos = kDeflectXform.GetTrans();
//                    Point3 pos2 = kParticleXform.GetTrans();
//                    pos = pos - pos2;
                    
                    Point3 kPos = kDef2PartXform.GetTrans();
                    
                    float fD = DotProd(kNorm, kDef2PartXform.GetTrans());
                    NiPoint3 kNiNorm;
                    kNiNorm.x = kNorm.x;
                    kNiNorm.y = kNorm.y;
                    kNiNorm.z = kNorm.z;
                    
                    NiPlanarCollider* pkColl = new NiPlanarCollider;
                    
                    pkColl->SetPos(NiPoint3(kPos.x, kPos.y, kPos.z));
                    pkColl->SetXVec(NiPoint3(kX.x, kX.y, kX.z));
                    pkColl->SetYVec(NiPoint3(kY.x, kY.y, kY.z));
                    pkColl->SetWidth(fWidth);
                    pkColl->SetHeight(fHeight);
                    pkColl->SetPlane(kNiNorm, fD);
                    pkColl->SetBounce(fBounce);
                    pkColl->SetSpawnOnCollide(pkDesc->m_bSpawnOnCollide);
                    pkColl->SetDieOnCollide(pkDesc->m_bDieOnCollide);
                    
                    pkColl->SetTarget(pkPSystem);
                }
                else if (eModID == SPHEREDEFMOD_CLASS_ID)
                {
                    SphereDeflectMod* pkSphDef = (SphereDeflectMod*) pkMod;
                    
                    float fBounce, fChaos, fDiameter, fBounceVar, fVInher;

#if MAX_RELEASE < 4000
                    IParamBlock* pkPBlock = pkSphDef->deflect.obj->pblock;
                    pkPBlock->GetValue(PB_BOUNCE, m_kAnimStart, fBounce,
                        FOREVER);
                    pkPBlock->GetValue(PB_BVAR, m_kAnimStart, fBounceVar,
                        FOREVER);
                    pkPBlock->GetValue(PB_CHAOS, m_kAnimStart, fChaos,
                        FOREVER);
                    pkPBlock->GetValue(PB_RADIUS, m_kAnimStart, fDiameter,
                        FOREVER);
                    pkPBlock->GetValue(PB_VELOCITY, m_kAnimStart, fVInher,
                        FOREVER);
#else
                    IParamBlock2* pkPBlock2 = pkSphDef->deflect.obj->pblock2;
                    pkPBlock2->GetValue(sdeflectrobj_bounce, m_kAnimStart, fBounce,
                        FOREVER);
                    pkPBlock2->GetValue(sdeflectrobj_bouncevar, m_kAnimStart, fBounceVar,
                        FOREVER);
                    pkPBlock2->GetValue(sdeflectrobj_chaos, m_kAnimStart, fChaos,
                        FOREVER);
                    pkPBlock2->GetValue(sdeflectrobj_radius, m_kAnimStart, fDiameter,
                        FOREVER);
                    pkPBlock2->GetValue(sdeflectrobj_velocity, m_kAnimStart, fVInher,
                        FOREVER);

#endif
                    
                    Matrix3 kDeflectXform = 
                        pkSphDef->deflect.node->GetNodeTM(m_kAnimStart);
                    Matrix3 kParticleXform = 
                        pkMaxNode->GetNodeTM(m_kAnimStart);
                    
                    Point3 kPos = kDeflectXform.GetTrans() - 
                        kParticleXform.GetTrans();
                    
                    NiSphericalCollider* pkColl = new NiSphericalCollider;
                    
                    pkColl->SetPos(NiPoint3(kPos.x, kPos.y, kPos.z));
                    pkColl->SetRadius(fDiameter*0.5f);
                    pkColl->SetBounce(fBounce);
                    pkColl->SetSpawnOnCollide(pkDesc->m_bSpawnOnCollide);
                    pkColl->SetDieOnCollide(pkDesc->m_bDieOnCollide);
                    
                    pkColl->SetTarget(pkPSystem);
                }
                else if (eModID == Class_ID(GRAVITYMOD_CLASS_ID, 0))
                {
                    GravityMod* pkGrav = (GravityMod*) pkMod;
                    
                    float fStrength, fDecay, fDispLength;
                    int iType;
#if MAX_RELEASE < 4000
                    IParamBlock* pkPBlock = pkGrav->force.obj->pblock;
                    pkPBlock->GetValue(PB_STRENGTH, m_kAnimStart, fStrength,
                        FOREVER);
                    pkPBlock->GetValue(PB_DECAY, m_kAnimStart, fDecay,
                        FOREVER);
                    pkPBlock->GetValue(PB_TYPE, m_kAnimStart, iType, FOREVER);
                    pkPBlock->GetValue(PB_DISPLENGTH, m_kAnimStart, 
                        fDispLength, FOREVER);
#else
                    IParamBlock2* pkPBlock2 = pkGrav->force.obj->pblock2;
                    pkPBlock2->GetValue(PB_GRAV_STRENGTH, m_kAnimStart, fStrength,
                        FOREVER);
                    pkPBlock2->GetValue(PB_GRAV_DECAY, m_kAnimStart, fDecay,
                        FOREVER);
                    pkPBlock2->GetValue(PB_GRAV_TYPE, m_kAnimStart, iType, FOREVER);
                    pkPBlock2->GetValue(PB_GRAV_DISPLENGTH, m_kAnimStart, 
                        fDispLength, FOREVER);
#endif


                    Matrix3 kGravityXform = 
                        pkGrav->force.node->GetNodeTM(m_kAnimStart);
                    Matrix3 kParticleXform = 
                        pkMaxNode->GetNodeTM(m_kAnimStart);
                    Matrix3 kGrav2PartXform = 
                        kGravityXform*Inverse(kParticleXform);
                    
//                    Point3 pos, pos2;
//                    pos = hisTM.GetTrans();
//                    pos2 = myTM.GetTrans();
//                    pos -= pos2;
                    Point3 kPos = kGrav2PartXform.GetTrans();

                    Point3 kNorm;
                    kNorm.x = 0.0f;
                    kNorm.y = 0.0f;
                    kNorm.z = 1.0f;
                    kNorm = VectorTransform(kGrav2PartXform, kNorm);
                    kNorm = Normalize(kNorm);
                    
                    NiGravity* pkNIGrav = new NiGravity;

                    if (iType == 0)
                        pkNIGrav->SetType(NiGravity::FORCE_PLANAR);
                    else
                        pkNIGrav->SetType(NiGravity::FORCE_SPHERICAL);
                    pkNIGrav->SetPos(NiPoint3(kPos.x, kPos.y, kPos.z));
                    pkNIGrav->SetDecay(fDecay);

                    // Hack to account for behavior differences between
                    //   spray/snow and other particle systems
                    float fGravity = fStrength * 
                        GetFrameRate() * GetFrameRate();
                    Class_ID eID = pkMaxNode->GetObjectRef()->ClassID();
                    if (eID == Class_ID(RAIN_CLASS_ID, 0) ||
                        eID == Class_ID(SNOW_CLASS_ID, 0))
                    {
                        fGravity *= 0.1f;
                    }

                    pkNIGrav->SetStrength(fGravity);
                    pkNIGrav->SetDir(NiPoint3(kNorm.x, kNorm.y, kNorm.z));
                    
                    pkNIGrav->SetTarget(pkPSystem);
                }
                else if (eModID == PBOMBMOD_CLASS_ID)
                {
                    PBombMod* pkPBomb = (PBombMod*) pkMod;
                    IParamBlock* pkPBlock = pkPBomb->force.obj->pblock;
                    
                    TimeValue kStart, kDuration;
                    int iDecayType, iSymm;
                    float fDecay, fChaos, fDeltaV;
                    
                    pkPBlock->GetValue(PBOMB_STARTTIME, m_kAnimStart, kStart,
                        FOREVER);
                    pkPBlock->GetValue(PBOMB_LASTSFOR, m_kAnimStart, kDuration,
                        FOREVER);
                    pkPBlock->GetValue(PBOMB_DECAY, m_kAnimStart, fDecay,
                        FOREVER);
                    pkPBlock->GetValue(PBOMB_DECAYTYPE, m_kAnimStart, 
                        iDecayType, FOREVER);
                    pkPBlock->GetValue(PBOMB_DELTA_V, m_kAnimStart, fDeltaV,
                        FOREVER);
                    pkPBlock->GetValue(PBOMB_CHAOS, m_kAnimStart, fChaos,
                        FOREVER);
                    pkPBlock->GetValue(PBOMB_SYMMETRY, m_kAnimStart, iSymm,
                        FOREVER);
                    
                    Matrix3 kPBombXform = 
                        pkPBomb->force.node->GetNodeTM(m_kAnimStart);
                    Matrix3 kParticleXform = 
                        pkMaxNode->GetNodeTM(m_kAnimStart);
                    Matrix3 kBomb2PartXform = 
                        kPBombXform * Inverse(kParticleXform);
                    
//                    Point3 pos = hisTM.GetTrans();
//                    Point3 pos2 = myTM.GetTrans();
//                    pos -= pos2;

                    Point3 kPos = kBomb2PartXform.GetTrans();
                    
                    Point3 kNorm;
                    kNorm.x = 0.0f;
                    kNorm.y = 0.0f;
                    kNorm.z = -1.0f;
                    kNorm = VectorTransform(kBomb2PartXform, kNorm);
                    kNorm = Normalize(kNorm);

#if 0
                    if (pkDesc->m_usNumFrags)
                    {
                        Matrix3 mat;

                        pkDesc->PArrayQ.MakeMatrix(mat);
                        kNorm = VectorTransform(mat, kNorm);
                        pos.x -= pkDesc->PArrayPos.x;
                        pos.y -= pkDesc->PArrayPos.y;
                        pos.z -= pkDesc->PArrayPos.z;
                    }                    
#endif

                    NiParticleBomb* pkNIPBomb = new NiParticleBomb;
                    
                    pkNIPBomb->SetPos(NiPoint3(kPos.x, kPos.y, kPos.z));
                    pkNIPBomb->SetDir(NiPoint3(kNorm.x, kNorm.y, kNorm.z));
                    pkNIPBomb->SetDeltaV(fDeltaV * GetFrameRate()
                        * GetFrameRate());
                    pkNIPBomb->SetStart(kStart * sfTimeFactor);
                    pkNIPBomb->SetDuration(kDuration * sfTimeFactor);
                    pkNIPBomb->SetDecay(fDecay);
                    pkNIPBomb->SetDecayType((
                        NiParticleBomb::DecayType)iDecayType);
                    pkNIPBomb->SetSymmetry((NiParticleBomb::SymmType)iSymm);

                    pkNIPBomb->SetTarget(pkPSystem);
                }
            }
        }
    }
    CHECK_MEMORY();
    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
int NiMAXOldPSysConverter::Convert(Interface* pkIntf, INode* pkMaxNode, 
    NiNode* pkParent, ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    Object* pkObjRef = pkMaxNode->GetObjectRef();
    SimpleParticle* pkPart = (SimpleParticle*) pkObjRef;
    Class_ID eID = pkObjRef->ClassID();

    NiPSysDesc kDesc;
    InitPSys(&kDesc);

    if (eID == SUPRSPRAY_CLASS_ID)
    {
        ExtractSuperSpray(pkIntf, pkPart, &kDesc, pkParentScale);
    }
    else if (eID == BLIZZARD_CLASS_ID)
    {
        ExtractBlizzard(pkIntf, pkPart, &kDesc, pkParentScale);
    }
    else if (eID == PArray_CLASS_ID)
    {
        ExtractPArray(pkMaxNode, pkParent, pkIntf, pkPart, &kDesc, 
            pkParentScale);
    }
    else if (eID == PCLOUD_CLASS_ID)
    {
        ExtractPCloud(pkMaxNode, pkIntf, pkPart, &kDesc, pkParentScale);
    }
    else if (eID == Class_ID(RAIN_CLASS_ID, 0) || 
        eID == Class_ID(SNOW_CLASS_ID, 0))
    {
        ExtractOldPSys(pkMaxNode, pkPart, &kDesc);
    }
    else
    {
        assert (0);
    }

    NiMAXMaterialConverter::GetPSysColorInfo(pkMaxNode->GetMtl(), 0, 
        kDesc.m_pkColors, kDesc.m_bColorAges, kDesc.m_uiNumColorKeys);

    NiParticleSystemController* pkPSysControl = CreatePSys(&kDesc);

    assert(pkPSysControl);

    ExtractForces(pkIntf, pkMaxNode, pkPSysControl, &kDesc, pkParentScale);

    unsigned short usNumParticles;
    if (kDesc.m_bUseBirthRate && eID != Class_ID(RAIN_CLASS_ID, 0) && 
        eID != Class_ID(SNOW_CLASS_ID, 0))
    {
        // If spawning is enabled, just set the number of particles to the
        //   max number indicated.
        usNumParticles = (unsigned short)(kDesc.m_fBirthRate * 
            (kDesc.m_fEmitStop - kDesc.m_fEmitStart));

        // If kDesc.m_usNumParticles > usNumParticles, always set
        // usNumParticles = kDesc.m_usNumParticles. Don't only do it when
        // there is more than one spawn generation. This catches cases where
        // a non-resetting particle system loops while particles are still
        // active.
        if (kDesc.m_usNumParticles > usNumParticles)
        {
            usNumParticles = kDesc.m_usNumParticles;
        }
    }
    else
    {
        usNumParticles = kDesc.m_usNumParticles;
    }

    NiPoint3* pkPts = new NiPoint3[usNumParticles];
    for (unsigned int i = 0; i < usNumParticles; i++)
        pkPts[i] = NiPoint3::ZERO;

    NiColorA *pkCols = NULL;
    if (kDesc.m_bColorAges)
        pkCols = new NiColorA[usNumParticles];

    NiParticles* pkParticles;
    if (kDesc.m_usNumMeshes != 0)
    {
        // NiParticleMeshes
        NiParticleMeshesData* pkParticlesData = new NiParticleMeshesData(
            usNumParticles, pkPts, 0, pkCols, NULL);
        pkPSysControl->SetInitialSize(pkPSysControl->GetInitialSize() * 2.0f);

        if (kDesc.m_usNumFrags)
        {
            // PArray Fragments
            assert (usNumParticles == kDesc.m_usNumFrags);

            NiQuaternion* pkRotations = new NiQuaternion[usNumParticles];
            for (unsigned int i = 0; i < usNumParticles; i++)
            {
                pkParticlesData->SetMeshAt(i, kDesc.m_pspMeshes[i]);
                pkRotations[i] = NiQuaternion::IDENTITY;
            }

            pkParticlesData->ReplaceRotations(pkRotations);
            pkParticlesData->SetActiveVertexCount(usNumParticles);
        }
        else
        {
            NiQuaternion* pkRotations = new NiQuaternion[usNumParticles];
            for (unsigned int i = 0; i < usNumParticles; i++)
            {
                pkRotations[i] = NiQuaternion::IDENTITY;
            }

            pkParticlesData->ReplaceRotations(pkRotations);
            pkParticlesData->SetActiveVertexCount(0);
            //pkParticlesData->SetActiveParticleCount(0);
        }

        pkParticles = new NiParticleMeshes(pkParticlesData);
    }
    else if (kDesc.m_fSpinTime != 0.0f || kDesc.m_fSpinTime != 0.0f)
    {
        NiQuaternion* pkRotations = new NiQuaternion[usNumParticles];
        for (unsigned int i = 0; i < usNumParticles; i++)
        {
            pkRotations[i] = NiQuaternion::IDENTITY;
        }
        
        // NiRotatingParticles
        NiParticlesData* pkParticlesData = new NiParticlesData(
            usNumParticles, pkPts, 0, pkCols, pkRotations);

        pkParticlesData->SetActiveVertexCount(0);

        pkParticles = new NiParticles(pkParticlesData);
    }
    else
    {
        // NiAutoNormalParticles
        NiParticlesData* pkParticlesData = 
            new NiParticlesData(usNumParticles, pkPts, NULL, pkCols, NULL);
        pkParticlesData->SetActiveVertexCount(0);
        pkParticles = new NiParticles(pkParticlesData);
    }

    pkParticles->SetName(pkObjRef->GetObjectName());

    pkParent->AttachChild(pkParticles);
    pkPSysControl->SetTarget(pkParticles);

    // move pkParent visibility controller, if any, to pkParticles
    NiVisController* pkVC = NiGetController(NiVisController, pkParent);
    if (pkVC)
    {
        pkVC->SetTarget(pkParticles);
    }

    if (!pkPSysControl->GetComputeDynamicBoundPerFrame())
        pkPSysControl->ComputeStaticTargetBound();

    pkPSysControl->Reset();

    NiMAXUV* pkNiMAXUV = NULL;
    NiMAXMaterialConverter::GetUVInfo(pkMaxNode->GetMtl(), m_kAnimStart, 
        pkNiMAXUV, -1);

    // For materials applied to particle systems, we assign the first
    // converted MAX UV channel to NI channel 0.
    if (pkNiMAXUV->IsChannel(0))
        pkNiMAXUV->SetMAXtoNI(0, 0);

    NiMAXMaterialConverter kMtl(m_kAnimStart, m_kAnimEnd);
    int iStatus = kMtl.Convert(pkMaxNode->GetMtl(), pkParent, pkParticles, 
        pkMaxNode, 0, pkNiMAXUV);

    delete pkNiMAXUV;
    if (iStatus)
        return(iStatus);

    FreeDesc(&kDesc);

    CHECK_MEMORY();
    return(0);
}
//---------------------------------------------------------------------------
void NiMAXOldPSysConverter::Finish(NiNode* pkNode)
{
    CHECK_MEMORY();
    // Assign emitters
    if (!ms_kEmitterList.IsEmpty())
    {
        NiTListIterator kIter = ms_kEmitterList.GetHeadPos();
        
        while (kIter)
        {
            ParticleEmitterInfo* pkEmitterInfo = ms_kEmitterList.GetNext(kIter);
            NiNode* pkEmitterNode = NiMAXHierConverter::Lookup(
                pkEmitterInfo->pkEmitter, NULL);
            if (pkEmitterNode)
            {
                pkEmitterInfo->pkControl->SetEmitter(pkEmitterNode);

                // Make sure NiOptimize will not remove the emitter node.
                NiStringExtraData* pkString = 
                    new NiStringExtraData("sgoKeep");

                pkEmitterNode->AddExtraData(pkString);
            }
        }
    }

    // Delete the list
    NiTListIterator kIter = ms_kEmitterList.GetHeadPos();
    
    while (kIter)
    {
        delete ms_kEmitterList.RemovePos(kIter);
    }
    ms_kEmitterList.RemoveAll();
    
    // For systems without emitters, set their parents as the emitters
    //   and promote the systems so the emitters can move independently of
    //   the particles.
    RecursiveFinish(pkNode, pkNode);
}
//---------------------------------------------------------------------------
void NiMAXOldPSysConverter::RecursiveFinish(NiNode* pkNode, NiNode* pkRoot)
{
    CHECK_MEMORY();
    // Move all NiParticles-derived objects to a separate node so
    //   animated emitters will work correctly.
    for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
    {
        NiAVObject* pkChild = pkNode->GetAt(i);
        if (pkChild)
        {
            if (NiIsKindOf(NiParticles, pkChild))
            {
                NiParticleSystemController* pkPSysControl = 0;
                NiTimeController* pkTimeController = pkChild->GetControllers();
                while (pkTimeController)
                {
                    if (NiIsKindOf(NiParticleSystemController, 
                        pkTimeController))
                    {
                        pkPSysControl = 
                            (NiParticleSystemController*)pkTimeController;
                        break;
                    }
                    pkTimeController = pkTimeController->GetNext();
                }

                if (pkPSysControl && !pkPSysControl->GetEmitter())
                {
                    NiNode* pkEmitter = pkNode;

                    // Make sure NiOptimize will not remove the emitter node.
                    NiStringExtraData* pkString = 
                        new NiStringExtraData("sgoKeep");

                    pkEmitter->AddExtraData(pkString);

                    pkPSysControl->SetEmitter(pkEmitter);
                    NiNode* pkParent = pkNode->GetParent();
                    if (pkParent)
                    {
                        // Find appointed parent node for PSysNode.
                        NiNode* pkPSysNodeParent = NULL;

                        for (unsigned int j=0; j < pkEmitter->GetExtraDataSize(); j++)
                        {
                            NiExtraData* pkExtraData = pkEmitter->GetExtraDataAt(j);

                            NiStringExtraData* pkStringExtraData =
                                NiDynamicCast(NiStringExtraData, pkExtraData);
                            if (pkStringExtraData)
                            {
                                // The correct string to indicate the node to
                                // which the NiParticles object should be
                                // attached: "PSysNode:node name#"
                                const char* pcString
                                        = pkStringExtraData->GetValue();
                                int iOrigLength = strlen(pcString);
                                char* pcStrCpy = new char[iOrigLength + 1];
                                strcpy(pcStrCpy, pcString);
                                char* pcName = strstr(pcStrCpy,
                                    "PSysNode:");
                                if (pcName)
                                {
                                    char* pcPtr = strstr(pcName, "#");
                                    pcPtr[0] = '\0';

                                    int iUsedLength = strlen(pcName) + 1;

                                    pcName = strchr(pcName, ':');
                                    pcName += 1;

                                    pkPSysNodeParent = NiDynamicCast(NiNode,
                                        pkRoot->GetObjectByName(pcName));

                                    if (pkPSysNodeParent)
                                    {
                                        if (iUsedLength == iOrigLength)
                                        {
                                            pkEmitter->RemoveExtraDataAt(j);
                                        }
                                        delete[] pcStrCpy;
                                        break;
                                    }
                                }
                                delete[] pcStrCpy;
                            }
                        }
                        if (!pkPSysNodeParent)
                        {
                            pkPSysNodeParent = pkRoot;
                        }

                        // Get all attributes of original parent except
                        //   children and time controllers
                        NiNodePtr spPSysNode = (NiNode*) pkEmitter->Clone();
                        spPSysNode->RemoveAllControllers();
                        for (unsigned int k=0;
                                k < spPSysNode->GetArrayCount(); k++)
                        {
                            spPSysNode->DetachChildAt(k);
                        }

                        // Determine transform from new position to old.
                        NiTransform kOldTrans, kInvertedOld, kNewTrans, kInvertedNew;
                        kOldTrans.m_Translate = pkParent->GetWorldTranslate();
                        kOldTrans.m_Rotate = pkParent->GetWorldRotate();
                        kOldTrans.m_fScale = pkParent->GetWorldScale();
                        kOldTrans.Invert(kInvertedOld);
                        kNewTrans.m_Translate = pkPSysNodeParent->GetWorldTranslate();
                        kNewTrans.m_Rotate = pkPSysNodeParent->GetWorldRotate();
                        kNewTrans.m_fScale = pkPSysNodeParent->GetWorldScale();
                        kNewTrans.Invert(kInvertedNew);
                        NiTransform kTransNewToOld = kOldTrans * kInvertedNew;

                        // Transform PSysNode from new position to old.
                        NiTransform kPSysTrans;
                        kPSysTrans.m_Translate = spPSysNode->GetTranslate();
                        kPSysTrans.m_Rotate = spPSysNode->GetRotate();
                        kPSysTrans.m_fScale = spPSysNode->GetScale();
                        kPSysTrans = kTransNewToOld * kPSysTrans;
                        spPSysNode->SetTranslate(kPSysTrans.m_Translate);
                        spPSysNode->SetRotate(kPSysTrans.m_Rotate);
                        spPSysNode->SetScale(kPSysTrans.m_fScale);

                        // Attach particle system to designated parent.
                        pkPSysNodeParent->AttachChild(spPSysNode);
                        spPSysNode->AttachChild(pkChild);

                        // As the new parent of pkPSysControl, pkPSysNode
                        // is probably the node you want if you are 
                        // doing a GetObjectByName.  We add "Emitter" to pkEmitter's
                        // name to indicate it is the emitter.
                        char* pcTemp = new char[strlen(pkEmitter->GetName()) + 9];
                        sprintf(pcTemp, "%s Emitter", pkEmitter->GetName());
                        pkEmitter->SetName(pcTemp);
                        delete[] pcTemp;

                        // Flag node to prevent infinite loop
                        NiStringExtraData* pkFlag = 
                            new NiStringExtraData("NiMAXOldPSysConverter flag");

                        spPSysNode->AddExtraData(pkFlag);
                    }
                }
            }
            else if (NiIsKindOf(NiNode, pkChild))
            {
                // Check for flag
                for (unsigned int k=0; k < pkChild->GetExtraDataSize(); k++)
                {
                    NiExtraData* pkExtraData = pkChild->GetExtraDataAt(k);

                    if (NiIsKindOf(NiStringExtraData, pkExtraData))
                    {
                        NiStringExtraData* pkString = 
                            (NiStringExtraData*)pkExtraData;

                        const char* pcData = pkString->GetValue();
                        if (pcData && 
                            !strcmp(pcData, "NiMAXOldPSysConverter flag"))
                        {
                            pkChild->RemoveExtraDataAt(k);

                            return;
                        }
                    }
                }
                RecursiveFinish((NiNode*)pkChild, pkRoot);
            }
        }
    }
}
//---------------------------------------------------------------------------



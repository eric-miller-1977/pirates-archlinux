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

// Precompiled Header
#include "NiOldParticleConversionPCH.h"

#include "NiOldParticleConverter.h"

//---------------------------------------------------------------------------
void NiOldParticleConverter::Convert(NiStream& kStream, NiObject* pkObject)
{
    // Only convert if this object is in a scene graph.
    NiAVObject* pkAVObject = NiDynamicCast(NiAVObject, pkObject);
    if (pkAVObject)
    {
        // Find NiParticles objects in scene.
        NiTSet<NiParticles*> kParticlesObjs;
        FindParticlesObjs(pkAVObject, kParticlesObjs);

        for (unsigned int ui = 0; ui < kParticlesObjs.GetSize(); ui++)
        {
            bool bSuccess = ConvertParticleSystem(kParticlesObjs.GetAt(ui));
            if (!bSuccess)
            {
                const char* pcName = kParticlesObjs.GetAt(ui)->GetName();
                char acString[256];
                sprintf(acString, "NiOldParticleConverter Error: Unable to "
                    "convert NiParticles object with name %s.",
                    pcName ? pcName : "None");
                NiOutputDebugString(acString);
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiOldParticleConverter::FindParticlesObjs(NiAVObject* pkObject,
    NiTSet<NiParticles*>& kParticlesObjs)
{
    if (NiIsKindOf(NiParticles, pkObject))
    {
        if (!NiIsKindOf(NiParticleSystem, pkObject))
        {
            kParticlesObjs.Add((NiParticles*) pkObject);
        }
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                FindParticlesObjs(pkChild, kParticlesObjs);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool NiOldParticleConverter::ConvertParticleSystem(
    NiParticles* pkOldParticles)
{
    NiParticleSystemController* pkOldPSysCtlr = NiGetController(
        NiParticleSystemController, pkOldParticles);
    if (!pkOldPSysCtlr)
    {
        // No particle system controller attached to this object. Cannot
        // convert.
        return false;
    }

    // Create new data arrays.
    unsigned short usMaxParticles = pkOldParticles->GetVertexCount();
    NiPoint3* pkPositions = new NiPoint3[usMaxParticles];
    NiColorA* pkColors = NULL;
    if (pkOldParticles->GetColors())
    {
        pkColors = new NiColorA[usMaxParticles];
    }
    NiQuaternion* pkRotations = NULL;
    if (pkOldParticles->GetRotations())
    {
        pkRotations = new NiQuaternion[usMaxParticles];
    }
    NiParticleInfo* pkParticleData = new NiParticleInfo[usMaxParticles];

    // Initialize new data arrays.
    for (unsigned short us = 0; us < usMaxParticles; us++)
    {
        pkPositions[us] = NiPoint3::ZERO;
        if (pkColors)
        {
            pkColors[us] = NiColorA::WHITE;
        }
        if (pkRotations)
        {
            pkRotations[us] = NiQuaternion::IDENTITY;
        }
        // NiParticleInfo does not need to be initialized.
    }

    // Create new particle system.
    NiParticleSystem* pkNewParticleSystem;
    if (NiIsKindOf(NiParticleMeshes, pkOldParticles))
    {
        pkNewParticleSystem = new NiMeshParticleSystem(usMaxParticles,
            pkPositions, pkColors, pkRotations, pkParticleData, false);
    }
    else
    {
        pkNewParticleSystem = new NiParticleSystem(usMaxParticles,
            pkPositions, pkColors, pkRotations, pkParticleData, false);
    }

    // Copy name from old particles object.
    pkNewParticleSystem->SetName(pkOldParticles->GetName());

    // Copy properties from old particles object.
    for (int i = 0; i < NiProperty::MAX_TYPES; i++)
    {
        NiProperty* pkProperty = pkOldParticles->GetProperty(i);
        if (pkProperty)
        {
            pkNewParticleSystem->AttachProperty(pkProperty);
        }
    }

    // Attach update controller.
    NiPSysUpdateCtlr* pkUpdateCtlr = new NiPSysUpdateCtlr;
    pkUpdateCtlr->SetFrequency(pkOldPSysCtlr->GetFrequency());
    pkUpdateCtlr->SetPhase(pkOldPSysCtlr->GetPhase());
    pkUpdateCtlr->SetTarget(pkNewParticleSystem);

    // Attach reset controller, if necessary.
    if (pkOldPSysCtlr->GetResetParticleSystem())
    {
        NiPSysResetOnLoopCtlr* pkResetCtlr = new NiPSysResetOnLoopCtlr;
        pkResetCtlr->SetBeginKeyTime(pkOldPSysCtlr->GetBeginKeyTime());
        pkResetCtlr->SetEndKeyTime(pkOldPSysCtlr->GetEndKeyTime());
        pkResetCtlr->SetCycleType(pkOldPSysCtlr->GetCycleType());
        pkResetCtlr->SetAnimType(pkOldPSysCtlr->GetAnimType());
        pkResetCtlr->SetFrequency(pkOldPSysCtlr->GetFrequency());
        pkResetCtlr->SetPhase(pkOldPSysCtlr->GetPhase());
        pkResetCtlr->SetTarget(pkNewParticleSystem);
    }

    // Add emitter.
    NiPSysEmitter* pkEmitter = AddEmitter(pkNewParticleSystem, pkOldParticles,
        pkOldPSysCtlr);

    // Add spawn modifier.
    NiPSysSpawnModifier* pkSpawnModifier = new NiPSysSpawnModifier(
        "Spawn Modifier", pkOldPSysCtlr->GetNumSpawnGenerations(),
        pkOldPSysCtlr->GetPercentageSpawned(),
        pkOldPSysCtlr->GetSpawnMultiplier(),
        pkOldPSysCtlr->GetSpawnMultiplier(),
        pkOldPSysCtlr->GetSpawnedSpeedChaos(),
        pkOldPSysCtlr->GetSpawnedDirChaos(), pkOldPSysCtlr->GetLifeSpan(),
        pkOldPSysCtlr->GetLifeSpanVar());
    pkNewParticleSystem->AddModifier(pkSpawnModifier);

    // Add age-based-death and spawn-on-death modifier.
    pkNewParticleSystem->AddModifier(new NiPSysAgeDeathModifier(
        "Age-Death Modifier", pkOldPSysCtlr->GetSpawnOnDeath(),
        pkSpawnModifier));

    // Add position update modifier.
    pkNewParticleSystem->AddModifier(new NiPSysPositionModifier(
        "Position Modifier"));

    // Add bound update modifier.
    pkNewParticleSystem->AddModifier(new NiPSysBoundUpdateModifier(
        "Bound Update Modifier"));

    // Add other modifiers.
    AddModifiers(pkNewParticleSystem, pkOldParticles, pkOldPSysCtlr);

    // Add colliders.
    AddColliders(pkNewParticleSystem, pkOldParticles, pkOldPSysCtlr,
        pkSpawnModifier);

    // Attch new particle system to old particle system parent.
    NiNode* pkOldParticlesParent = pkOldParticles->GetParent();
    assert(pkOldParticlesParent);
    unsigned int uiChildIdx;
    for (uiChildIdx = 0; uiChildIdx < pkOldParticlesParent->GetArrayCount();
        uiChildIdx++)
    {
        if (pkOldParticlesParent->GetAt(uiChildIdx) == pkOldParticles)
        {
            break;
        }
    }
    assert(uiChildIdx < pkOldParticlesParent->GetArrayCount());
    pkOldParticlesParent->SetAt(uiChildIdx, pkNewParticleSystem);

    // Set proper update selected flags from this object up the entire scene
    // graph.
    NiAVObject* pkAncestor = pkNewParticleSystem;
    while (pkAncestor)
    {
        pkAncestor->SetSelectiveUpdate(true);
        pkAncestor->SetSelectiveUpdateTransforms(true);
        pkAncestor->SetSelectiveUpdatePropertyControllers(true);
        pkAncestor->SetSelectiveUpdateRigid(false);
        pkAncestor = pkAncestor->GetParent();
    }

    return true;
}
//---------------------------------------------------------------------------
NiBoolKey* NiOldParticleConverter::BuildActiveKeyArray(float fLoopStart,
    float fLoopEnd, float fActiveStart, float fActiveEnd,
    unsigned int& uiNumKeys)
{
    // Initialize number of keys.
    if (fLoopEnd <= fActiveStart)
    {
        uiNumKeys = 0;
        return NULL;
    }

    if (fActiveStart == fActiveEnd)
    {
        fActiveEnd = fActiveStart + 0.00001f;
    }

    NiStepBoolKey* pkBoolKeys = new NiStepBoolKey[4];
    unsigned int uiIndex = 0;
    if (fActiveStart <= fLoopStart)
    {
        pkBoolKeys[uiIndex].SetTime(fActiveStart);
        pkBoolKeys[uiIndex].SetBool(true);
        uiIndex++;
    }
    else
    {
        pkBoolKeys[uiIndex].SetTime(fLoopStart);
        pkBoolKeys[uiIndex].SetBool(false);
        uiIndex++;

        pkBoolKeys[uiIndex].SetTime(fActiveStart);
        pkBoolKeys[uiIndex].SetBool(true);
        uiIndex++;
    }
    if (fActiveEnd < fLoopEnd)
    {
        pkBoolKeys[uiIndex].SetTime(fActiveEnd);
        pkBoolKeys[uiIndex].SetBool(false);
        uiIndex++;

        pkBoolKeys[uiIndex].SetTime(fLoopEnd);
        pkBoolKeys[uiIndex].SetBool(false);
        uiIndex++;
    }
    else
    {
        pkBoolKeys[uiIndex].SetTime(fLoopEnd);
        pkBoolKeys[uiIndex].SetBool(false);
        uiIndex++;
    }
    uiNumKeys = uiIndex;

    return pkBoolKeys;
}
//---------------------------------------------------------------------------
NiPSysEmitter* NiOldParticleConverter::AddEmitter(
    NiParticleSystem* pkNewParticleSystem, NiParticles* pkOldParticles,
    NiParticleSystemController* pkOldPSysCtlr)
{
    // Get emitter object.
    NiAVObject* pkEmitterObj = pkOldPSysCtlr->GetEmitter();

    // Create new emitter.
    const char* pcEmitterName = "Box Emitter";
    NiPSysBoxEmitter* pkEmitter = new NiPSysBoxEmitter(pcEmitterName,
        pkEmitterObj, pkOldPSysCtlr->GetEmitterWidth(),
        pkOldPSysCtlr->GetEmitterHeight(), pkOldPSysCtlr->GetEmitterDepth(),
        pkOldPSysCtlr->GetSpeed(), pkOldPSysCtlr->GetSpeedVar(),
        pkOldPSysCtlr->GetDeclination(), pkOldPSysCtlr->GetDeclinationVar(),
        pkOldPSysCtlr->GetPlanarAngle(), pkOldPSysCtlr->GetPlanarAngleVar(),
        pkOldPSysCtlr->GetInitialColor(), pkOldPSysCtlr->GetInitialSize(),
        pkOldPSysCtlr->GetLifeSpan(), pkOldPSysCtlr->GetLifeSpanVar());
    pkNewParticleSystem->AddModifier(pkEmitter);

    // Create emitter active keys.
    unsigned int uiNumActiveKeys;
    NiBoolKey* pkActiveKeys = BuildActiveKeyArray(
        pkOldPSysCtlr->GetBeginKeyTime(), pkOldPSysCtlr->GetEndKeyTime(),
        pkOldPSysCtlr->GetEmitStart(), pkOldPSysCtlr->GetEmitStop(),
        uiNumActiveKeys);

    // Determine birth rate.
    float fBirthRate;
    if (pkOldPSysCtlr->GetUseBirthRate())
    {
        fBirthRate = pkOldPSysCtlr->GetBirthRate();
    }
    else
    {
        if (pkOldPSysCtlr->GetLifeSpan() >= (pkOldPSysCtlr->GetEndKeyTime()
            - pkOldPSysCtlr->GetBeginKeyTime()))
        {
            fBirthRate = (float) pkOldParticles->GetVertexCount() /
                (pkOldPSysCtlr->GetEmitStop() -
                pkOldPSysCtlr->GetEmitStart());
        }
        else
        {
            fBirthRate = (float) pkOldParticles->GetVertexCount() /
                pkOldPSysCtlr->GetLifeSpan();
        }
    }

    // Create emitter controller.
    NiFloatInterpolator* pkRateInterp = new NiFloatInterpolator(fBirthRate);
    NiBoolInterpolator* pkActiveInterp = new NiBoolInterpolator;
    pkActiveInterp->ReplaceKeys(pkActiveKeys, NiBoolKey::STEPKEY,
        uiNumActiveKeys);
    NiPSysEmitterCtlr* pkEmitterCtlr = new NiPSysEmitterCtlr(pcEmitterName);
    pkEmitterCtlr->SetBirthRateInterpolator(pkRateInterp);
    pkEmitterCtlr->SetEmitterActiveInterpolator(pkActiveInterp);
    pkEmitterCtlr->SetCycleType(pkOldPSysCtlr->GetCycleType());
    pkEmitterCtlr->SetAnimType(pkOldPSysCtlr->GetAnimType());
    pkEmitterCtlr->SetFrequency(pkOldPSysCtlr->GetFrequency());
    pkEmitterCtlr->SetPhase(pkOldPSysCtlr->GetPhase());
    pkEmitterCtlr->SetTarget(pkNewParticleSystem);
    pkEmitterCtlr->ResetTimeExtrema();

    return pkEmitter;
}
//---------------------------------------------------------------------------
void NiOldParticleConverter::AddModifiers(
    NiParticleSystem* pkNewParticleSystem, NiParticles* pkOldParticles,
    NiParticleSystemController* pkOldPSysCtlr)
{
    NiNode* pkOldParticlesParent = pkOldParticles->GetParent();
    assert(pkOldParticlesParent);
    const char* pcOldParticlesName = pkOldParticles->GetName();
    if (!pcOldParticlesName)
    {
        pcOldParticlesName = "";
    }
    char acObjectName[512];

    unsigned short usGravityNumber = 0;
    unsigned short usBombNumber = 0;

    NiParticleModifier* pkModifier = pkOldPSysCtlr->GetParticleModifiers();
    while (pkModifier)
    {
        if (NiIsKindOf(NiParticleGrowFade, pkModifier))
        {
            // Get old grow/fade modifier.
            NiParticleGrowFade* pkOldGrowFade = (NiParticleGrowFade*)
                pkModifier;

            // Add NiPSysGrowFadeModifier.
            pkNewParticleSystem->AddModifier(new NiPSysGrowFadeModifier(
                "Grow/Fade Modifier", pkOldGrowFade->GetGrowFor(), 0,
                pkOldGrowFade->GetFadeFor(),
                pkOldPSysCtlr->GetNumSpawnGenerations()));
        }
        else if (NiIsKindOf(NiGravity, pkModifier))
        {
            // Get old gravity modifier.
            NiGravity* pkOldGravity = (NiGravity*) pkModifier;
            NiPSysGravityModifier::ForceType eType;
            switch (pkOldGravity->GetType())
            {
                case NiGravity::FORCE_PLANAR:
                    eType = NiPSysGravityModifier::FORCE_PLANAR;
                    break;
                case NiGravity::FORCE_SPHERICAL:
                    eType = NiPSysGravityModifier::FORCE_SPHERICAL;
                    break;
                default:
                    assert(false);
                    break;
            }

            // Create gravity object.
            NiAVObject* pkGravityObj = new NiNode;
            sprintf(acObjectName, "%s Gravity Object %d", pcOldParticlesName,
                usGravityNumber++);
            pkGravityObj->SetName(acObjectName);
            pkOldParticlesParent->AttachChild(pkGravityObj);

            // Set transform of gravity object based on position
            // and direction of old gravity modifier.
            pkGravityObj->SetTranslate(pkOldParticles->GetTranslate() +
                pkOldGravity->GetPos());
            pkGravityObj->SetRotate(pkOldParticles->GetRotate());
            pkGravityObj->SetScale(pkOldParticles->GetScale());
            NiPoint3 kGravityAxis = pkOldGravity->GetDir();

            // Add NiPSysGravityModifier.
            pkNewParticleSystem->AddModifier(new NiPSysGravityModifier(
                "GravityModifier", pkGravityObj, kGravityAxis,
                pkOldGravity->GetDecay(), pkOldGravity->GetStrength(),
                eType));
        }
        else if (NiIsKindOf(NiParticleRotation, pkModifier))
        {
            // Get old rotation modifier.
            NiParticleRotation* pkOldRotation = (NiParticleRotation*)
                pkModifier;

            // Add NiPSysRotationModifier.
            pkNewParticleSystem->AddModifier(new NiPSysRotationModifier(
                "Rotation Modifier", pkOldRotation->GetRotationSpeed(),
                pkOldRotation->GetRandomInitialAxis(),
                pkOldRotation->GetInitialAxis()));
        }
        else if (NiIsKindOf(NiParticleMeshModifier, pkModifier))
        {
            // Get old mesh modifier.
            NiParticleMeshModifier* pkOldMeshModifier =
                (NiParticleMeshModifier*) pkModifier;

            // Create new mesh update modifier.
            NiPSysMeshUpdateModifier* pkNewMeshModifier =
                new NiPSysMeshUpdateModifier("Mesh Update Modifier");

            unsigned int ui = 0;
            NiAVObject* pkMesh = NULL;
            do
            {
                pkMesh = pkOldMeshModifier->GetMeshAt(ui);
                if (pkMesh)
                {
                    RecursiveSetAppCulled(pkMesh, false);
                    pkNewMeshModifier->SetMeshAt(ui, pkMesh);
                }
                ui++;
            } while (pkMesh);

            // Add NiPSysMeshUpdateModifier.
            assert(NiIsKindOf(NiMeshParticleSystem, pkNewParticleSystem));
            pkNewParticleSystem->AddModifier(pkNewMeshModifier);
        }
        else if (NiIsKindOf(NiParticleBomb, pkModifier))
        {
            // Get old bomb modifier.
            NiParticleBomb* pkOldBomb = (NiParticleBomb*) pkModifier;
            NiPSysBombModifier::DecayType eDecayType;
            switch (pkOldBomb->GetDecayType())
            {
                case NiParticleBomb::NONE:
                    eDecayType = NiPSysBombModifier::NONE;
                    break;
                case NiParticleBomb::LINEAR:
                    eDecayType = NiPSysBombModifier::LINEAR;
                    break;
                case NiParticleBomb::EXPONENTIAL:
                    eDecayType = NiPSysBombModifier::EXPONENTIAL;
                    break;
                default:
                    assert(false);
                    break;
            }
            NiPSysBombModifier::SymmType eSymmType;
            switch (pkOldBomb->GetSymmetry())
            {
                case NiParticleBomb::SPHERICAL:
                    eSymmType = NiPSysBombModifier::SPHERICAL;
                    break;
                case NiParticleBomb::CYLINDRICAL:
                    eSymmType = NiPSysBombModifier::CYLINDRICAL;
                    break;
                case NiParticleBomb::PLANAR:
                    eSymmType = NiPSysBombModifier::PLANAR;
                    break;
                default:
                    assert(false);
                    break;
            }

            // Create bomb object.
            NiAVObject* pkBombObj = new NiNode;
            sprintf(acObjectName, "%s Bomb Object %d", pcOldParticlesName,
                usBombNumber++);
            pkBombObj->SetName(acObjectName);
            pkOldParticlesParent->AttachChild(pkBombObj);

            // Set transform of bomb object based on position
            // and direction of old bomb modifier.
            pkBombObj->SetTranslate(pkOldParticles->GetTranslate() +
                pkOldBomb->GetPos());
            pkBombObj->SetRotate(pkOldParticles->GetRotate());
            pkBombObj->SetScale(pkOldParticles->GetScale());
            NiPoint3 kBombAxis = pkOldBomb->GetDir();

            // Add NiPSysBombModifier.
            const char* pcModifierName = "Bomb Modifier";
            pkNewParticleSystem->AddModifier(new NiPSysBombModifier(
                pcModifierName, pkBombObj, kBombAxis,
                pkOldBomb->GetDecay(), pkOldBomb->GetDeltaV(), eDecayType,
                eSymmType));

            // Attach NiPSysModifierActiveCtlr.
            unsigned int uiNumActiveKeys;
            NiBoolKey* pkActiveKeys = BuildActiveKeyArray(
                pkOldPSysCtlr->GetBeginKeyTime(),
                pkOldPSysCtlr->GetEndKeyTime(), pkOldBomb->GetStart(),
                pkOldBomb->GetStart() + pkOldBomb->GetDuration(),
                uiNumActiveKeys);
            if (uiNumActiveKeys > 0)
            {
                NiPSysModifierActiveCtlr* pkActiveCtlr = new
                    NiPSysModifierActiveCtlr(pcModifierName);
                NiBoolInterpolator* pkBoolInterp = new NiBoolInterpolator;
                pkBoolInterp->ReplaceKeys(pkActiveKeys, NiBoolKey::STEPKEY,
                    uiNumActiveKeys);
                pkActiveCtlr->SetInterpolator(pkBoolInterp);
                pkActiveCtlr->ResetTimeExtrema();
                pkActiveCtlr->SetTarget(pkNewParticleSystem);
            }
        }
        else if (NiIsKindOf(NiParticleColorModifier, pkModifier))
        {
            // Get old color modifier.
            NiParticleColorModifier* pkOldColorModifier =
                (NiParticleColorModifier*) pkModifier;

            // Add NiPSysColorModifier.
            pkNewParticleSystem->AddModifier(new NiPSysColorModifier(
                "Color Modifier", pkOldColorModifier->GetColorData()));
        }

        pkModifier = pkModifier->GetNext();
    }
}
//---------------------------------------------------------------------------
void NiOldParticleConverter::AddColliders(
    NiParticleSystem* pkNewParticleSystem, NiParticles* pkOldParticles,
    NiParticleSystemController* pkOldPSysCtlr,
    NiPSysSpawnModifier* pkSpawnModifier)
{
    NiNode* pkOldParticlesParent = pkOldParticles->GetParent();
    assert(pkOldParticlesParent);
    const char* pcOldParticlesName = pkOldParticles->GetName();
    if (!pcOldParticlesName)
    {
        pcOldParticlesName = "";
    }
    char acObjectName[512];

    unsigned short usPlanarColliderNumber = 0;
    unsigned short usSphericalColliderNumber = 0;

    // Create and collect colliders.
    NiTSet<NiPSysCollider*> kColliders;
    NiParticleCollider* pkCollider = pkOldPSysCtlr->GetParticleColliders();
    while (pkCollider)
    {
        if (NiIsKindOf(NiPlanarCollider, pkCollider))
        {
            // Get old planar collider.
            NiPlanarCollider* pkOldPlanar = (NiPlanarCollider*) pkCollider;

            // Create collider object.
            NiAVObject* pkColliderObj = new NiNode;
            sprintf(acObjectName, "%s Planar Collider Object %d",
                pcOldParticlesName, usPlanarColliderNumber++);
            pkColliderObj->SetName(acObjectName);
            pkOldParticlesParent->AttachChild(pkColliderObj);

            // Set translate and rotate of collider object based on position
            // and direction of old collider.
            pkColliderObj->SetTranslate(pkOldParticles->GetTranslate() +
                pkOldPlanar->GetPos());
            pkColliderObj->SetRotate(pkOldParticles->GetRotate());
            pkColliderObj->SetScale(pkOldParticles->GetScale());

            // Create NiPSysPlanarCollider.
            kColliders.Add(new NiPSysPlanarCollider(
                pkOldPlanar->GetBounce(), pkOldPlanar->GetSpawnOnCollide(),
                pkOldPlanar->GetDieOnCollide(), pkSpawnModifier,
                pkColliderObj, pkOldPlanar->GetWidth(),
                pkOldPlanar->GetHeight(), pkOldPlanar->GetXVec(),
                pkOldPlanar->GetYVec()));
        }
        else if (NiIsKindOf(NiSphericalCollider, pkCollider))
        {
            // Get old spherical collider.
            NiSphericalCollider* pkOldSpherical = (NiSphericalCollider*)
                pkCollider;

            // Create collider object.
            NiAVObject* pkColliderObj = new NiNode;
            sprintf(acObjectName, "%s Spherical Collider Object %d",
                pcOldParticlesName, usSphericalColliderNumber++);
            pkColliderObj->SetName(acObjectName);
            pkOldParticlesParent->AttachChild(pkColliderObj);

            // Set translate, rotate, and scale of collider object based on
            // position, direction, and radius of old collider.
            pkColliderObj->SetTranslate(pkOldParticles->GetTranslate() +
                pkOldSpherical->GetPos());
            pkColliderObj->SetRotate(pkOldParticles->GetRotate());
            pkColliderObj->SetScale(pkOldParticles->GetScale());

            // Create NiPSysSphericalCollider.
            kColliders.Add(new NiPSysSphericalCollider(
                pkOldSpherical->GetBounce(),
                pkOldSpherical->GetSpawnOnCollide(),
                pkOldSpherical->GetDieOnCollide(), pkSpawnModifier,
                pkColliderObj, pkOldSpherical->GetRadius()));
        }

        pkCollider = (NiParticleCollider*) pkCollider->GetNext();
    }

    // Add colliders to manager, and add manager to new particle system.
    if (kColliders.GetSize() > 0)
    {
        NiPSysColliderManager* pkManager = new NiPSysColliderManager(
            "Collider Manager");
        pkNewParticleSystem->AddModifier(pkManager);

        for (unsigned int ui = 0; ui < kColliders.GetSize(); ui++)
        {
            pkManager->AddCollider(kColliders.GetAt(ui));
        }
    }
}
//---------------------------------------------------------------------------
void NiOldParticleConverter::RecursiveSetAppCulled(NiAVObject* pkObject,
    bool bAppCulled)
{
    pkObject->SetAppCulled(bAppCulled);

    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                RecursiveSetAppCulled(pkChild, bAppCulled);
            }
        }
    }
}
//---------------------------------------------------------------------------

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

#ifndef BIPEDCHARACTER_H
#define BIPEDCHARACTER_H

#include <NiMain.h>
#include <NiAnimation.h>

class ShadowGeometry;

/* 
 * BipedCharacter provides the basis for a character class that can be used
 * in applications that require an NiActorManager driven character.  It
 * includes support for a rendered texture shadow, random idle animations,
 * various base-level data access methods, and several pure-virtual interfaces 
 * for things like drawing and locomotion.
*/

class BipedCharacter : public NiRefObject, 
    public NiActorManager::CallbackObject
{
public:
    virtual ~BipedCharacter() = 0;

    bool Initialize(unsigned int uiShadowDetail, 
        unsigned int uiMaxShadowTriSize);

    // Update functions
    virtual void Update(float fTime);
    virtual void Reset();

    // Rendering functions
    virtual void Draw(NiCamera* pkCamera) = 0;
    void RenderShadow(NiCamera* pkSceneCamera);
    void ForceRenderShadow();
    void DrawShadow(NiCamera* pkCamera);

    // Accessors
    NiAVObject* GetSkinObject() const;
    void SetSkinObject(NiAVObject* pkSkin);

    NiActorManager* GetActorManager();
    void SetActorManager(NiActorManager* pkActorManager);

    const float GetSpeedMultiplier() const;
    void SetSpeedMultiplier(float fSpeedMultiplier);

    NiActorManager::EventCode GetTargetAnimation() const;
    void SetTargetAnimation(NiActorManager::EventCode eCode);

    // Typically this will be Bip01 on a character exported from Max
    NiNode* GetBoneRoot() const;
    // Typically SceneRoot from the exporter
	NiNode* GetNIFRoot() const;
    // m_spCharacterRoot -- created in BipedCharacter
	NiNode* GetCharacterRoot() const;

    const NiPoint3& GetActorTranslate() const;

    float GetHeightOffset() const;
    void SetHeightOffset(float fOffset);
    float GetHeight() const;
    void SetHeight(float fHeight);

    const bool IsIdling() const;
    void SetIdling(bool bIdle);

protected:
    BipedCharacter();

    // Decide what to do with input...
    virtual void InterpretInput(float fTime) = 0;
    // and act on it.
    virtual void UpdateBipedRootTransforms(float fTime) = 0;
    virtual void InitializeRandomIdle() = 0;

    NiActorManager::EventCode GenerateRandomIdleCode();

    NiActorManagerPtr m_spActorManager;
    // For application transforms
    NiNodePtr m_spCharacterRoot;
    // May be geometry or a parent node
    NiAVObjectPtr m_spSkinObject;

    float m_fSpeedMultiplier;
    float m_fHeightOffset;
    float m_fHeight;

    NiActorManager::EventCode m_eTargetAnimation;
    NiTArray<NiActorManager::EventCode>* m_pkRandomIdle;
    bool m_bIsIdling;

    ShadowGeometry* m_pkShadowGeometry;
};

typedef NiPointer<BipedCharacter> BipedCharacterPtr;

#include "BipedCharacter.inl"

#endif  //#ifndef BIPEDCHARACTER_H

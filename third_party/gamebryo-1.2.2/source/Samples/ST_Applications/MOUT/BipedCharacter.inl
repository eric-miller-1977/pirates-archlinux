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
//---------------------------------------------------------------------------
// BipedCharacter inline functions
//---------------------------------------------------------------------------
inline NiAVObject* BipedCharacter::GetSkinObject() const
{
    return m_spSkinObject;
}
//---------------------------------------------------------------------------
inline void BipedCharacter::SetSkinObject(NiAVObject* pkSkinObject)
{
    m_spSkinObject = pkSkinObject;
}
//---------------------------------------------------------------------------
inline const float BipedCharacter::GetSpeedMultiplier() const
{
    return m_fSpeedMultiplier;
}
//---------------------------------------------------------------------------
inline void BipedCharacter::SetSpeedMultiplier(float fSpeedMultiplier)
{
    m_fSpeedMultiplier = fSpeedMultiplier;
}
//---------------------------------------------------------------------------
inline NiActorManager* BipedCharacter::GetActorManager()
{
    return m_spActorManager;
}
//---------------------------------------------------------------------------
inline void BipedCharacter::SetActorManager(NiActorManager* pkActorManager)
{
    m_spActorManager = pkActorManager;
}
//---------------------------------------------------------------------------
inline NiActorManager::EventCode BipedCharacter::GetTargetAnimation() const
{
    return m_eTargetAnimation;
}
//---------------------------------------------------------------------------
inline void BipedCharacter::SetTargetAnimation(NiActorManager::EventCode eCode)
{
    if (m_eTargetAnimation != eCode)
    {
        m_eTargetAnimation = eCode;
        m_spActorManager->SetTargetAnimation(eCode);
    }
}
//---------------------------------------------------------------------------
inline NiNode* BipedCharacter::GetBoneRoot() const
{
    assert(NiIsKindOf(NiNode, 
        m_spActorManager->GetControllerManager()->GetTarget()));
    return (NiNode*)m_spActorManager->GetControllerManager()->GetTarget();
}
//---------------------------------------------------------------------------
inline NiNode* BipedCharacter::GetNIFRoot() const
{
    assert(NiIsKindOf(NiNode, m_spActorManager->GetNIFRoot()));
    return (NiNode*)m_spActorManager->GetNIFRoot();
}
//---------------------------------------------------------------------------
inline NiNode* BipedCharacter::GetCharacterRoot() const
{
    return m_spCharacterRoot;
}
//---------------------------------------------------------------------------
inline const NiPoint3& BipedCharacter::GetActorTranslate() const
{
    assert(m_spActorManager);
    return m_spActorManager->GetNIFRoot()->GetTranslate();
}
//---------------------------------------------------------------------------
inline const bool BipedCharacter::IsIdling() const
{
    return m_bIsIdling;
}
//---------------------------------------------------------------------------
inline void BipedCharacter::SetIdling(bool bIdle)
{
    m_bIsIdling = bIdle;
}
//---------------------------------------------------------------------------
inline float BipedCharacter::GetHeightOffset() const
{
    return m_fHeightOffset;
}
//---------------------------------------------------------------------------
inline void BipedCharacter::SetHeightOffset(float fOffset)
{
    m_fHeightOffset = fOffset;
}
//---------------------------------------------------------------------------
inline float BipedCharacter::GetHeight() const
{
    return m_fHeight;
}
//---------------------------------------------------------------------------
inline void BipedCharacter::SetHeight(float fHeight)
{
    m_fHeight = fHeight;
}
//---------------------------------------------------------------------------


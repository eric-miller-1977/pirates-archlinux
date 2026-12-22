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

#include "BipedCharacter.h"
#include "ShadowGeometry.h"
#include "TerrainManager.h"
#include "WorldManager.h"

//---------------------------------------------------------------------------
BipedCharacter::BipedCharacter() :
    m_fSpeedMultiplier(1.0f),
    m_eTargetAnimation(UINT_MAX),
    m_pkRandomIdle(0),
    m_bIsIdling(true),
    m_pkShadowGeometry(0)
{
    m_spCharacterRoot = new NiNode;
    assert(m_spCharacterRoot);
}
//---------------------------------------------------------------------------
BipedCharacter::~BipedCharacter()
{
    delete m_pkShadowGeometry;
    delete m_pkRandomIdle;
}
//---------------------------------------------------------------------------
bool BipedCharacter::Initialize(unsigned int uiShadowDetail, 
    unsigned int uiMaxShadowTriSize)
{
    // The character root, m_spCharacterRoot is the node that is manipulated
    // by MOUT for translation and rotation of the character.
    m_spCharacterRoot->AttachChild(GetNIFRoot());

    // Set up flags for use of the UpdateSelected system
    bool bSelectedUpdate = true;
    bool bRigid = false;
    m_spCharacterRoot->SetSelectiveUpdateFlags(bSelectedUpdate, true, bRigid);

    m_spCharacterRoot->UpdateProperties();
    m_spCharacterRoot->UpdateEffects();
    m_spCharacterRoot->Update(0.0f);
    m_spCharacterRoot->UpdateNodeBound();

    InitializeRandomIdle();

    if (uiShadowDetail != 0)
    {
        m_pkShadowGeometry = 
            ShadowGeometry::Create(uiShadowDetail, uiMaxShadowTriSize);

        if (!m_pkShadowGeometry)
        {
            WorldManager::Log("BipedCharacter::Initialize -- "
                "KFM Load Failed\n");
            return false;
        }

        m_pkShadowGeometry->SetCaster(m_spCharacterRoot);

        m_pkShadowGeometry->SetGroundSceneGraph(
            WorldManager::GetTerrainManager()->GetGroundSceneGraph());
    }

	return true;
}
//---------------------------------------------------------------------------
void BipedCharacter::Update(float fTime)
{
    // InterpretInput and UpdateBipedRootTransforms are application specific
    // and defined in derived classes.  BipedCharacter::Update assumes
    // these functions put the character in whatever state is necessary to
    // be ready for calls to the Gamebryo NiActorManager and scene graph 
    // Update calls.
    InterpretInput(fTime);
    UpdateBipedRootTransforms(fTime);

    m_spActorManager->Update(fTime);
    m_spCharacterRoot->UpdateSelected(fTime);
}
//---------------------------------------------------------------------------
void BipedCharacter::Reset()
{
    /* */
}
//---------------------------------------------------------------------------
void BipedCharacter::RenderShadow(NiCamera* pkSceneCamera)
{
    if (m_pkShadowGeometry)
    {
        // The flags here allow future expansion to support things like LOD'ed
        // shadows that might be turned off when far from the camera, etc.
        bool bShadowVisible = true;
        bool bUpdateShadowImage = true;
        m_pkShadowGeometry->Click(0.0f, pkSceneCamera, bShadowVisible, 
            bUpdateShadowImage);
    }
}
//---------------------------------------------------------------------------
void BipedCharacter::ForceRenderShadow()
{
    // Used in Win32 when ALT-TAB occurs.
    if (m_pkShadowGeometry)
    {
        m_pkShadowGeometry->ForceRender();
    }
}
//---------------------------------------------------------------------------
void BipedCharacter::DrawShadow(NiCamera* pkCamera)
{
    if (m_pkShadowGeometry)
        m_pkShadowGeometry->GetShadowGeometry()->CullShow(pkCamera);
}
//---------------------------------------------------------------------------
NiActorManager::EventCode BipedCharacter::GenerateRandomIdleCode()
{
    // Generate a random idle code based on the extents of the array
    // of event codes for all idle animations.  The array of idle
    // animations is specific to a derived class -- but the random 
    // event code generation is generic.
    float fRandomIdle = NiUnitRandom() * m_pkRandomIdle->GetSize();
    if (fRandomIdle == (float)m_pkRandomIdle->GetSize())
        fRandomIdle = (float)(m_pkRandomIdle->GetSize() - 1);

    unsigned int uiWhichIdle = (unsigned int)fRandomIdle;

    assert(uiWhichIdle < m_pkRandomIdle->GetSize());

    return m_pkRandomIdle->GetAt(uiWhichIdle);
}
//---------------------------------------------------------------------------

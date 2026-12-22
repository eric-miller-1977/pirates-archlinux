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
inline WorldManager* WorldManager::Get()
{
    return ms_pkWorldManager;
}
//---------------------------------------------------------------------------
inline TerrainManager* WorldManager::GetTerrainManager()
{
    return Get()->m_pkTerrainManager;
}
//---------------------------------------------------------------------------
inline CollisionManager* WorldManager::GetCollisionManager()
{
    return Get()->m_pkCollisionManager;
}
//---------------------------------------------------------------------------
inline Soldier* WorldManager::GetSoldier()
{
    return Get()->m_pkSoldier;
}
//---------------------------------------------------------------------------
inline CameraController* WorldManager::GetCameraController()
{
    return Get()->m_pkCameraController;
}
//---------------------------------------------------------------------------
inline NiNode* WorldManager::GetSceneRoot()
{
    return m_spScene;
}
//---------------------------------------------------------------------------
inline const NiTransform& WorldManager::GetLightTransform()
{
    assert(m_spLightTxfm);
    return m_spLightTxfm->GetWorldTransform();
}
//---------------------------------------------------------------------------
inline void WorldManager::ToggleWireframe()
{
    m_spWireframeProperty->
        SetWireframe(!m_spWireframeProperty->GetWireframe());
}
//---------------------------------------------------------------------------


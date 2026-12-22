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

#ifndef WORLDMANAGER_H
#define WORLDMANAGER_H

#include <NiMain.h>

class CameraController;
class CollisionManager;
class Soldier;
class TerrainManager;
class NiD3DShaderFactory;

NiSmartPointer(NiFastAlphaAccumulator);

/* 
 * WorldManager is the main communication hub for everything in the MOUT demo.
 * It maintains managers that are effectively globally accessible to the 
 * entire application.  It is responsible for nearly all data loading, 
 * management, and rendering of that data.
*/

class WorldManager
{
public:
    // Creation functions
    static bool Create();
    static void Destroy();

    bool LoadWorld();
    void Reset();

    // Draw/update functions
    void Draw();
	void DrawWorld(NiCamera* pkCamera);
    void Update(float fTime);

    // Misc. accessors
    NiNode* GetSceneRoot();
    const NiTransform& GetLightTransform();
    void ToggleWireframe();
    void SetAsSoldierBlocker(NiAVObject* pkBlocker, bool bFirstHit = true);

    // Manager access
    static WorldManager* Get();
    static TerrainManager* GetTerrainManager();
    static CollisionManager* GetCollisionManager();
    static Soldier* GetSoldier();
    static CameraController* GetCameraController();

    // Scene loading utilities
    static NiNodePtr OpenNif(const char* pcNifName);
    static NiNodePtr OpenNifAndPrepack(const char* pcNifName);
    static void RecursivePrepack(NiAVObject* pkObject);
    static bool ProcessBuildings(NiAVObject* pkObj);
    static void LightObject(NiNode* pkToBeLit);

    // Scene traversal utilities
    static NiAVObject* GetObjectByType(NiAVObject* pkObject, 
        const NiRTTI* pkRTTI);
    static NiAVObject* GetFirstSceneObjectByName(const char* pcName,
        NiAVObject* pkGraph);

    // Debug logging
    static void Log(const char* pacFmt, ...);

protected:
    ~WorldManager();
    WorldManager();

    bool InitializeManagers();
    void LightObjectRecurse(NiAVObject* pkLightTree, NiNode* pkToBeLit);

    // Draw buildings -- done uniquely in case buildings are marked as 
    // blockers
	void DrawBuildings(NiAVObject* pkObject, NiCamera* pkCamera, bool bOpaque);

    void ConfirmShader(NiAVObject* pkObject);
    void RecursiveConfirmShader(NiAVObject* pkObject, 
        NiD3DShaderFactory* pkFactory);

    // Sub-managers
    CameraController* m_pkCameraController;
    CollisionManager* m_pkCollisionManager;
    Soldier* m_pkSoldier;
    TerrainManager* m_pkTerrainManager;

    // Gamebryo Scene data objects
    NiFastAlphaAccumulatorPtr m_spFastAlphaSorter;
    NiWireframePropertyPtr m_spWireframeProperty;
    NiNodePtr m_spScene;
    NiNodePtr m_spSkyDome;
    NiNodePtr m_spLightRoot;
    NiAVObjectPtr m_spLightTxfm;
    NiAVObjectPtr m_spBuildings;
    NiAVObjectPtr m_spStart;

    // For rendering when objects obscure the soldier
    NiPropertyStatePtr m_spBlockedPropertyState;

    // Counter to track device resets
    unsigned int m_uiResetCount;

    NiColor m_kBackgroundColor;

    // THE WorldManager
    static WorldManager* ms_pkWorldManager;
};

#include "WorldManager.inl"

#endif // #ifndef WORLDMANAGER_H

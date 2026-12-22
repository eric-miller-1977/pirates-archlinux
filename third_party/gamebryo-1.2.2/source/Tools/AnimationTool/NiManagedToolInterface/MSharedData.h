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

#pragma once

namespace NiManagedToolInterface
{
    public __gc class MSharedData
    {
    public:
        static const unsigned int BACKGROUND_INDEX = 0;
        static const unsigned int CHARACTER_INDEX = 1;
        static const unsigned int MAIN_CAMERA_INDEX = 2;
        static const unsigned int ORBIT_INDEX = 3;
        static const unsigned int USER_INDEX_BASE = 4;

        // Events.
        __event void OnSceneAdded(unsigned int uiIndex, NiAVObject* pkScene);
        __event void OnSceneRemoved(unsigned int uiIndex,
            NiAVObject* pkScene);
        __event void OnSceneChanged(unsigned int uiIndex,
            NiAVObject* pkOldScene, NiAVObject* pkNewScene);
        __event void OnSceneArrayCompacted();
        __event void OnActorManagerChanged(NiActorManager* pkOldActorManager,
            NiActorManager* pkNewActorManager);
        __event void OnKFMToolChanged(NiKFMTool* pkOldKFMTool,
            NiKFMTool* pkNewKFMTool);

        // Properties.
        __property static MSharedData* get_Instance();

        static void Init();
        static void Shutdown();

        // Locks and unlocks data access.
        void Lock();
        void Unlock();

        // Clears the values for all data members.
        void DeleteContents();

        // Scene array access.
        unsigned int GetSceneArrayCount();
        unsigned int AddScene(NiAVObject* pkScene);
        void RemoveScene(unsigned int uiIndex);
        NiAVObject* GetScene(unsigned int uiIndex);
        void SetScene(unsigned int uiIndex, NiAVObject* pkScene);
        void CompactSceneArray();

        // Actor manager access.
        void SetActorManager(NiActorManager* pkActorManager);
        NiActorManager* GetActorManager();

        // KFMTool access.
        void SetKFMTool(NiKFMTool* pkKFMTool);
        NiKFMTool* GetKFMTool();

    protected:
        MSharedData();

        NiTArray<NiAVObject*>* m_aScenes;
        NiActorManager* m_pkActorManager;
        NiKFMTool* m_pkKFMTool;

        unsigned int m_uiLockCount;

        static MSharedData* ms_pkThis = NULL;
    };
}

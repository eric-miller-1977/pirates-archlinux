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
#ifndef ROOM_CLONE_H
#define ROOM_CLONE_H

#include "Room_SingleDoor.h"
#include "MadLabUtils.h"
#include "..\..\Utilities\NiScreenConsole.h"

class AnimMngr_Sheep;
class AnimMngr_RoomClone;
class Trigger;

#if !defined(NO_SOUND)
class NiAudioSource;
#endif  //#if !defined(NO_SOUND)

NiSmartPointer(NiControllerManager);

class Room_Clone : public Room_SingleDoor
{
public:
    enum AnimNodes
    {
        RMCLONE_ANIMNODE_INVALID = -1,
        RMCLONE_ANIMNODE_MACHINE,
        RMCLONE_ANIMNODE_COUNT
    };

    enum Animations_SheepMachine
    {
        SHEEPMACHINE_ANIM_DOWN = 0,
        SHEEPMACHINE_ANIM_UP,
        SHEEPMACHINE_ANIM_COUNT
    };

    enum Sounds
    {
        RMCLONE_SOUNDS_CLONINGMACHINE   = 0,
        RMCLONE_SOUNDS_CLONINGMACHINEHUM,
        RMCLONE_SOUNDS_FLOCK,
        RMCLONE_SOUNDS_COUNT
    };

protected:
    Room_Clone(RoomType eType);

public:
    virtual ~Room_Clone();

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    virtual bool PrePrecacheProcess(void);

    // Accessors

    // UpdateRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    virtual int UpdateRoom(float fTime);

    // Input-handling overrides
    virtual void ProcessInput();

    // Sheep spawning...
    bool SpawnSheep(float fTime);
    bool KillSheep(void);

    void InitScreenConsole();
    bool ScreenConsoleNeedsUpdate();
    void UpdateScreenConsole();

    // Animation functions
    bool ActivateAnimation(Animations_SheepMachine eAnim, float fTime);
    bool DeactivateAnimation(Animations_SheepMachine eAnim);
    static void AnimClampCB(float fTime, void* pvContext, 
        unsigned int uiContext);
    bool StartAnimationMorpher(float fTime);
    bool StopAnimationMorpher(void);

    static void SheepAnimCB(float fTime, void* pvContext, 
        unsigned int uiContext);

    static int GetMaxSheepCount();

    bool FindSheepPen(void);

protected:
    // Clone array...
    class SheepClone
    {
    public:
        int m_iIndex;
        NiNodePtr m_spSheep;
        NiNodePtr m_spBipNode;
        NiControllerManagerPtr m_spKFMngr;
        Room_Clone* m_pkRoomClone;
        NiPoint3 m_kDirection;
        bool m_bRotating;
        float m_fTargetRotation;
        float m_fCurrentRotation;

#if !defined(NO_SOUND)
        NiAudioSource* m_pkSheepSound;
        float m_fNextPlayTime;
#endif  //#if !defined(NO_SOUND)

        SheepClone();
        ~SheepClone();

        bool Initialize(int iIndex, NiNode* pkSheepSource);

        int GetIndex();
        NiNode* GetSheep();
        NiControllerManager* GetKFMngr();
        Room_Clone* GetRoomClone();

        bool CreateSheepClone(NiNode* pkSheepSource);

        // Sound Functions
        void CreateSheepSound();
        void UpdateSheepSound(float fTime);
    };

    // 
    bool FindSheepSpawnNode(void);
    bool LoadSheepSource(void);

    bool InitializeAnimationManager(void);
    bool ShutdownAnimationManager(void);

    bool InitializeCloneArray(void);
    bool ShutdownCloneArray(void);

    void SelectNextSequence(unsigned int uiCurrSequence, SheepClone* pkSheep,
        unsigned int& uiNextSequence, float& fRotAngle);
    void DetermineSheepToCenterTurn(SheepClone* pkSheep, float& fAngle,
        bool& bLeft);

    virtual void CreateSounds();
    virtual void PlayAllSounds();

    static char* m_apszAnimationNodes[RMCLONE_ANIMNODE_COUNT];

    AnimMngr_Sheep* m_pkAnimMngr_Sheep;
    AnimMngr_RoomClone* m_pkAnimMngr_RoomClone;
    static char* ms_apszAnimFloor_SeqNames[SHEEPMACHINE_ANIM_COUNT];

    // Sheep nodes...
    static char* m_pszSheepSpawnNodeName;
    NiNodePtr m_spSheepSpawnNode;

    static char* m_pszSheepModelName;
    NiNodePtr m_spSheepSource;

    static int ms_iMaxSheepCount;
    int m_iCurrentSheepCount;
    SheepClone* m_pkSheepClones;
    NiTriShapePtr m_spSheepPen;
    Trigger* m_pkSheepPenTrigger;

    bool m_bMorpherAnimating;
    int m_iPendingSheep;

    NiScreenConsolePtr m_spScreenConsole;
    bool m_bForceScreenConsoleUpdate;
    NiCameraPtr m_spCamera;
    unsigned int m_uiUpdateClicks;
    NiFrameRate* m_pkFrameRate;
    int m_iNumTrisPerSheep;
    int m_iNumVertsPerSheep;
    int m_iNumBonesPerSheep;

    //initial sheep dropping variables
    bool m_bInitialSheepDropped;
    float m_fLastSheepDropTime;

#if !defined(NO_SOUND)
    static char* ms_apszSoundFiles[RMCLONE_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)
    static int ms_iMaxSheepSoundCount;


};

#include "Room_Clone.inl"

#endif  //ROOM_CLONE_H

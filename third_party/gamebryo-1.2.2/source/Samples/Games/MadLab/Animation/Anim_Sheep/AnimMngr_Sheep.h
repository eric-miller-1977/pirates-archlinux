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
#ifndef ANIMMNGR_SHEEP_H
#define ANIMMNGR_SHEEP_H

#include "AnimationManager.h"

// A base class for animation management
class AnimMngr_Sheep : public AnimationManager
{
public:
    enum
    {
        SHEEP_ANIM_DROP = 0,
        SHEEP_ANIM_IDLE1,
        SHEEP_ANIM_IDLE2,
        SHEEP_ANIM_IDLE3,
        SHEEP_ANIM_WALK,
        SHEEP_ANIM_TURN_LEFT,
        SHEEP_ANIM_TURN_RIGHT,
        SHEEP_ANIM_COUNT
    };

    class Sheep_SeqInfo : public AnimationManager::AM_SequenceInfo
    {
    public:
        Sheep_SeqInfo();
        virtual ~Sheep_SeqInfo();

        void SetIndex(int iIndex);
        void SetKeyframeManager(NiControllerManager* pkKFMngr);
        int GetIndex(void);
        NiControllerManager* GetKeyframeManager(void);

        int m_iIndex;
        NiControllerManagerPtr m_spKFMngr;
    };

protected:
    AnimMngr_Sheep();

public:
    virtual ~AnimMngr_Sheep();

    static AnimationManager* Create(NiNode* pkRootNode);

    virtual bool Initialize(NiNode* pkRootNode);

    virtual bool AddSheep(int iIndex, NiControllerManager* pkKFMngr,
        ClampCallback pfnClampCallback, void* pvContext, 
        unsigned int uiContext);
    virtual bool RemoveSheep(int iIndex);

    virtual bool ActivateSheepSequence(int iIndex, int iSeqID, float fTime,
        bool bSetOffset = false);
    virtual bool DeactivateSheepSequence(int iIndex);

    virtual bool Update(float fTime);

protected:
    void InsertSheepIntoActiveList(Sheep_SeqInfo* pkSheepInfo);
    void RemoveSheepFromActiveList(Sheep_SeqInfo* pkSheepInfo);

    NiTArray<Sheep_SeqInfo*> m_aSheepSeqInfo;
    Sheep_SeqInfo* m_pkActiveSheep;

    static char* ms_apszKeyframeFiles[SHEEP_ANIM_COUNT];
    static char* ms_apszSequenceNames[SHEEP_ANIM_COUNT];
};

#include "AnimMngr_Sheep.inl"

#endif  //ANIMMNGR_SHEEP_H

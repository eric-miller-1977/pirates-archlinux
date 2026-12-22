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
#ifndef ANIMATION_MANAGER_H
#define ANIMATION_MANAGER_H

#include <NiAnimation.h>

// A base class for animation management
class AnimationManager
{
public:
    typedef void (*ClampCallback)(float fTime, void* pvContext,
        unsigned int uiContext);

    class AM_SequenceInfo
    {
    public:
        AM_SequenceInfo();
        virtual ~AM_SequenceInfo();

        void SetIDAndSequence(unsigned int uiID, NiControllerSequencePtr spSequence);
        void SetCallbackAndContext(ClampCallback pfnClampCallback,
            void* pvContext, unsigned int uiContext);
        void SetCycleType(NiTimeController::CycleType eCycleType);
        void SetStartTime(float fStartTime);
        bool IsDone(float fCurrTime);

        unsigned int m_uiID;
        NiControllerSequencePtr m_spSequence;
        NiTimeController::CycleType m_eCycleType;
        ClampCallback m_pfnClampCallback;
        void* m_pvContext;
        unsigned int m_uiContext;
        float m_fStartTime; // Start time for this sequence
        float m_fTotalTime; // Total time needed for this sequence

        AM_SequenceInfo* m_pkNext;
        AM_SequenceInfo* m_pkPrev;
    };

protected:
    AnimationManager();

public:
    virtual ~AnimationManager();

    static AnimationManager* Create(NiNode* pkRootNode);

    virtual bool Initialize(NiNode* pkRootNode,
        bool bCumulativeAnimations = false);

    virtual bool LoadKeyframeFile(char* pszKeyframeFile);

    virtual NiControllerSequencePtr GetSequence(unsigned int uiSequenceID);
    virtual NiControllerSequencePtr GetSequence(char* pszSequence);

    virtual bool SetSequenceCallbackAndContext(unsigned int uiSequenceID, 
        ClampCallback pfnClampCallback, void* pvContext, 
        unsigned int uiContext);
    virtual bool SetSequenceCycleType(unsigned int uiSequenceID,
        NiTimeController::CycleType m_eCycleType);
    virtual bool ActivateSequence(unsigned int uiSequenceID, float fTime);
    virtual bool ActivateSequence(char* pszSequence, float fTime);
    virtual bool DeactivateSequence(unsigned int uiSequenceID);
    virtual bool DeactivateSequence(char* pszSequence);
    virtual bool ActivateSequence_JumpToEnd(unsigned int uiSequenceID, 
        float fTime);
    virtual bool ActivateSequence_JumpToEnd(char* pszSequence, float fTime);

    virtual bool Update(float fTime);

protected:
    unsigned int GetSequenceID(char* pszSequence);

    virtual bool LoadKeyframeFiles(void);
    virtual bool RetrieveSequences(NiStream& kStream);

    void InsertSequenceInfoIntoActiveList(AM_SequenceInfo* pkSeqInfo);
    void RemoveSequenceInfoFromActiveList(AM_SequenceInfo* pkSeqInfo);

    NiNodePtr m_spRootNode;
    NiControllerManagerPtr m_spManager;
    NiTArray<AM_SequenceInfo*> m_aSeqInfo;
    NiTStringMap<unsigned int> m_mapSequenceIDs;
    NiTList<char*> m_listKeyframeFiles;

    AM_SequenceInfo* m_pkActiveList;
};

#include "AnimationManager.inl"

#endif  //ANIMATION_MANAGER_H

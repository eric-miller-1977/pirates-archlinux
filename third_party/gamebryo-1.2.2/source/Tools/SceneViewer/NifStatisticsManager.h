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

// NifStatisticsManager.h

#ifndef NIFSTATISTICSMANAGER_H
#define NIFSTATISTICSMANAGER_H

#include <NiRefObject.h>

NiSmartPointer(CNifStatisticsManager);

class CNifStatisticsManager : public NiRefObject
{
public:
    CNifStatisticsManager();
    virtual ~CNifStatisticsManager();

    // threadsafe access to the one-and-only CNifStatisticsManager object
    static void Lock();
    static CNifStatisticsManager* AccessStatisticsManager();
    static void UnLock();
    static void Destroy();

    void ResetTimers();

    void SetFrameRateSampleTime(float fSampleTime);
    float GetFrameRateSampleTime() const;

    void SampleFrameRate();
    float GetFrameRate();

    void StartUpdateTimer();
    void StartClearTimer();
    void StartClickTimer();
    void StartSwapTimer();

    void StopUpdateTimer();
    void StopClearTimer();
    void StopClickTimer();
    void StopSwapTimer();

    float GetLastUpdateTime();
    float GetLastClearTime();
    float GetLastClickTime();
    float GetLastSwapTime();

    void ResetRoots();

    void AddRoot(NiNode* pkRoot);
    void RemoveRoot(NiNode* pkRoot);

    unsigned int GetNumObjects();
    unsigned int GetNumTriangles();
    unsigned int GetNumVertices();

protected:
    struct RootInfo
    {
        NiNode* m_pkRoot;
        unsigned int m_uiNumObjects;
        unsigned int m_uiNumTriangles;
        unsigned int m_uiNumVertices;
    };

    void ResetFrameRateTimer();
    void GatherStats(NiAVObject* pkObject, RootInfo* pkInfo);

    float m_fFrameRateSampleTime;

    unsigned int m_uiNumSamples;
    float m_fTimeElapsed;
    float m_fLastTime;

    float m_fFrameRate;

    float m_fUpdateTimer;
    float m_fClearTimer;
    float m_fClickTimer;
    float m_fSwapTimer;

    float m_fLastUpdateTime;
    float m_fLastClearTime;
    float m_fLastClickTime;
    float m_fLastSwapTime;

    NiTSet<RootInfo*> m_kRoots;

    // threadsafe access to the one-and-only CNifStatisticsManager object
    static CCriticalSection ms_kCriticalSection;
    static unsigned long ms_ulThreadId;
    static CNifStatisticsManagerPtr ms_spThis;
    static bool ms_bWorking;
};

#endif  // #ifndef NIFSTATISTICSMANAGER_H

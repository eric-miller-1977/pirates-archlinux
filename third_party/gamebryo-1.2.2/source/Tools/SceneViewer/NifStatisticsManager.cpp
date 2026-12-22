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

// NifStatisticsManager.cpp

#include "stdafx.h"
#include "NifStatisticsManager.h"
#include "NifDoc.h"

CCriticalSection CNifStatisticsManager::ms_kCriticalSection;
unsigned long CNifStatisticsManager::ms_ulThreadId = 0;
CNifStatisticsManagerPtr CNifStatisticsManager::ms_spThis = 0;
bool CNifStatisticsManager::ms_bWorking = false;

//---------------------------------------------------------------------------
void CNifStatisticsManager::Lock()
{ 
    ms_bWorking = ms_kCriticalSection.Lock()? true:false;
    ms_ulThreadId = GetCurrentThreadId();
}
//---------------------------------------------------------------------------
CNifStatisticsManager* CNifStatisticsManager::AccessStatisticsManager()
{ 
    ASSERT(ms_ulThreadId != NULL);
    ASSERT(GetCurrentThreadId() == ms_ulThreadId);

    if(!ms_spThis)
    {
        ms_spThis = new CNifStatisticsManager();
    }
    return ms_spThis;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::UnLock()
{ 
    ASSERT(ms_ulThreadId != NULL);
    ASSERT(GetCurrentThreadId() == ms_ulThreadId);

    ms_bWorking = ms_kCriticalSection.Unlock() ? false : true;
    if(ms_kCriticalSection.m_sect.LockCount == -1)
        ms_ulThreadId = NULL;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::Destroy()
{
    ASSERT(ms_ulThreadId != NULL);
    ASSERT(GetCurrentThreadId() == ms_ulThreadId);

    ms_spThis = 0;
}
//---------------------------------------------------------------------------
CNifStatisticsManager::CNifStatisticsManager()
{
    ResetTimers();
    m_fFrameRateSampleTime = 1.0f;
}
//---------------------------------------------------------------------------
CNifStatisticsManager::~CNifStatisticsManager()
{
    ResetRoots();
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::ResetTimers()
{
    ResetFrameRateTimer();

    m_fFrameRate = 0.0f;

    m_fUpdateTimer = -1.0f;
    m_fClearTimer = -1.0f;
    m_fClickTimer = -1.0f;
    m_fSwapTimer = -1.0f;

    m_fLastUpdateTime = 0.0f;
    m_fLastClearTime = 0.0f;
    m_fLastClickTime = 0.0f;
    m_fLastSwapTime = 0.0f;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::ResetFrameRateTimer()
{
    m_uiNumSamples = 0;
    m_fTimeElapsed = 0.0f;
    m_fLastTime = -1.0f;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::SetFrameRateSampleTime(float fSampleTime)
{
    if (fSampleTime > 0.0f)
    {
        m_fFrameRateSampleTime = fSampleTime;
    }
}
//---------------------------------------------------------------------------
float CNifStatisticsManager::GetFrameRateSampleTime() const
{
    return m_fFrameRateSampleTime;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::SampleFrameRate()
{
    float fCurrentTime = NiGetCurrentTimeInSec();
    if (m_fLastTime == -1.0f)
    {
        m_fLastTime = fCurrentTime;
    }
    float fDelta = fCurrentTime - m_fLastTime;
    m_fLastTime = fCurrentTime;
    m_uiNumSamples++;
    m_fTimeElapsed += fDelta;

    if (m_fTimeElapsed > m_fFrameRateSampleTime)
    {
        m_fFrameRate = ((float) m_uiNumSamples) / m_fTimeElapsed;
        ResetFrameRateTimer();
    }
}
//---------------------------------------------------------------------------
float CNifStatisticsManager::GetFrameRate()
{
    return m_fFrameRate;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StartUpdateTimer()
{
    if (m_fUpdateTimer == -1.0f)
    {
        m_fUpdateTimer = NiGetCurrentTimeInSec();
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StartClearTimer()
{
    if (m_fClearTimer == -1.0f)
    {
        m_fClearTimer = NiGetCurrentTimeInSec();
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StartClickTimer()
{
    if (m_fClickTimer == -1.0f)
    {
        m_fClickTimer = NiGetCurrentTimeInSec();
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StartSwapTimer()
{
    if (m_fSwapTimer == -1.0f)
    {
        m_fSwapTimer = NiGetCurrentTimeInSec();
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StopUpdateTimer()
{
    if (m_fUpdateTimer != -1.0f)
    {
        m_fLastUpdateTime = NiGetCurrentTimeInSec() - m_fUpdateTimer;
        m_fUpdateTimer = -1.0f;
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StopClearTimer()
{
    if (m_fClearTimer != -1.0f)
    {
        m_fLastClearTime = NiGetCurrentTimeInSec() - m_fClearTimer;
        m_fClearTimer = -1.0f;
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StopClickTimer()
{
    if (m_fClickTimer != -1.0f)
    {
        m_fLastClickTime = NiGetCurrentTimeInSec() - m_fClickTimer;
        m_fClickTimer = -1.0f;
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::StopSwapTimer()
{
    if (m_fSwapTimer != -1.0f)
    {
        m_fLastSwapTime = NiGetCurrentTimeInSec() - m_fSwapTimer;
        m_fSwapTimer = -1.0f;
    }
}
//---------------------------------------------------------------------------
float CNifStatisticsManager::GetLastUpdateTime()
{
    return m_fLastUpdateTime;
}
//---------------------------------------------------------------------------
float CNifStatisticsManager::GetLastClearTime()
{
    return m_fLastClearTime;
}
//---------------------------------------------------------------------------
float CNifStatisticsManager::GetLastClickTime()
{
    return m_fLastClickTime;
}
//---------------------------------------------------------------------------
float CNifStatisticsManager::GetLastSwapTime()
{
    return m_fLastSwapTime;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::ResetRoots()
{
    for (unsigned int ui = 0; ui < m_kRoots.GetSize(); ui++)
    {
        RootInfo* pkInfo = m_kRoots.GetAt(ui);
        delete pkInfo;
    }
    m_kRoots.RemoveAll();
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::AddRoot(NiNode* pkRoot)
{
    CNifDoc* pkDoc = CNifDoc::GetDocument();
    if (pkDoc)
    {
        RootInfo* pkInfo = new RootInfo;
        pkInfo->m_pkRoot = pkRoot;
        pkInfo->m_uiNumObjects = 0;
        pkInfo->m_uiNumTriangles = 0;
        pkInfo->m_uiNumVertices = 0;

        pkDoc->Lock();
        GatherStats(pkRoot, pkInfo);
        pkDoc->UnLock();

        m_kRoots.Add(pkInfo);
    }
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::RemoveRoot(NiNode* pkRoot)
{
    unsigned int uiIndex;
    for (uiIndex = 0; uiIndex < m_kRoots.GetSize(); uiIndex++)
    {
        if (m_kRoots.GetAt(uiIndex)->m_pkRoot == pkRoot)
        {
            break;
        }
    }
    RootInfo* pkInfo = m_kRoots.GetAt(uiIndex);
    delete pkInfo;
    m_kRoots.RemoveAt(uiIndex);
}
//---------------------------------------------------------------------------
unsigned int CNifStatisticsManager::GetNumObjects()
{
    unsigned int uiNumObjects = 0;

    for (unsigned int ui = 0; ui < m_kRoots.GetSize(); ui++)
    {
        uiNumObjects += m_kRoots.GetAt(ui)->m_uiNumObjects;
    }

    return uiNumObjects;
}
//---------------------------------------------------------------------------
unsigned int CNifStatisticsManager::GetNumTriangles()
{
    unsigned int uiNumTriangles = 0;

    for (unsigned int ui = 0; ui < m_kRoots.GetSize(); ui++)
    {
        uiNumTriangles += m_kRoots.GetAt(ui)->m_uiNumTriangles;
    }

    return uiNumTriangles;
}
//---------------------------------------------------------------------------
unsigned int CNifStatisticsManager::GetNumVertices()
{
    unsigned int uiNumVertices = 0;

    for (unsigned int ui = 0; ui < m_kRoots.GetSize(); ui++)
    {
        uiNumVertices += m_kRoots.GetAt(ui)->m_uiNumVertices;
    }

    return uiNumVertices;
}
//---------------------------------------------------------------------------
void CNifStatisticsManager::GatherStats(NiAVObject* pkObject,
    RootInfo* pkInfo)
{
    pkInfo->m_uiNumObjects++;
    if (NiIsKindOf(NiGeometry, pkObject))
    {
        pkInfo->m_uiNumVertices += ((NiGeometry*) pkObject)->GetVertexCount();
    }
    if (NiIsKindOf(NiTriBasedGeom, pkObject))
    {
        pkInfo->m_uiNumTriangles +=
            ((NiTriBasedGeom*) pkObject)->GetTriangleCount();
    }

    // Recurse over children.
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                GatherStats(pkChild, pkInfo);
            }
        }
    }
}
//---------------------------------------------------------------------------

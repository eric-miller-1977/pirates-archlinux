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

// NifTimeManager.h

#ifndef NIFTIMEMANAGER_H
#define NIFTIMEMANAGER_H

class CNifTimeManager
{
public:
    enum TimeMode
    {
        LOOP = 0,
        CONTINUOUS,
        NUM_MODES
    };

    enum 
    {
        TM_SCALE_FACTOR = 0,
        TM_START_TIME,
        TM_END_TIME,
        TM_TIME_MODE,
        TM_ENABLING
    };

    CNifTimeManager();

    float GetCurrentTime();
    void SetCurrentTime(float fTime);

    float GetScaleFactor() const;
    void SetScaleFactor(float fScale);

    float IncrementTime(float fIncrement);

    float GetStartTime() const;
    void SetStartTime(float fStart);
    
    float GetEndTime() const;
    void SetEndTime(float fEnd);

    bool IsEnabled() const;
    void Enable();
    void Disable();

    TimeMode GetTimeMode() const;
    void SetTimeMode(TimeMode eMode);

protected:
    float m_fAccumTime;
    float m_fScaleFactor;
    float m_fStartTime;
    float m_fEndTime;
    bool m_bTimingEnabled;
    TimeMode m_eTimeMode;

    float m_fLastTime;
};

#include "NifTimeManager.inl"

#endif  // #ifndef NIFTIMEMANAGER_H

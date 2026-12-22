//
// Based directly on the "Scheduling Game Events" Gem from 
// Game Programming Gems 3, which requires:
//
// Copyright (c) 2002, Intel Corporation.
// All rights reserved. 
// 
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions are met
// * Redistributions of source code must retain the above copyright notice, 
// this list of conditions and the following disclaimer. 
// * Redistributions in binary form must reproduce the above copyright 
// notice, this list of conditions and the following disclaimer in the 
// documentation and/or other materials provided with the distribution. 
// * Neither the name of Intel Corporation nor the names of its contributors
// may be used to endorse or promote products derived from this software
// without specific prior written permission. 
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// ''AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A 
// PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE INTEL CORPORATION
// OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, 
// EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, 
// PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR 
// PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
// LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING 
// NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS 
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. EXPORT LAWS:
// THIS LICENSE ADDS NO RESTRICTIONS TO THE EXPORT LAWS OF YOUR JURISDICTION.
// It is each licensee's responsibility to comply with any export regulations
// applicable in each licensee's jurisdiction.
//

#include "Clock.h"
#include <NiSystem.h>

//
// This class manages time for the scheduler
//
// For clarity, this keeps tracks of both real time and virtual time.
//
// System time ....... real time (zero-based)
// Simulation time ... virtual time (zero-based)
// Frame ............. current frame
//

//---------------------------------------------------------------------------
Clock::Clock() : m_fScale(1.0f), m_fMinFrameTime(0.0f), 
    m_bFrameTimeLocked(false), m_bConstantFrameLengthEnabled(false), 
    m_fConstantFrameLength(1.0f/60.0f)
{
    Reset();
}
//---------------------------------------------------------------------------
Clock::~Clock()
{
    /* */
}
//---------------------------------------------------------------------------
void Clock::Reset()
{
    m_bRunning = false;

    m_fThisTime = NiGetCurrentTimeInSec();
    m_fLastTime = m_fLastFrameTime = m_fThisTime;

    m_fSystemTime = 0.0f;
    m_fPauseTime = 0.0f;
    m_fSystemOffset = m_fThisTime;

    m_uiFrameCount = 0;
    m_fFrameStart = 0.0f;
    m_fFrameEnd = 0.0f;

    m_fSimTime = 0.0f;
    m_fSimOffset = 0.0f;
}
//---------------------------------------------------------------------------
void Clock::Run()
{
    if (!m_bRunning)
    {
        Update();

        m_fSimOffset += (m_fSystemTime - m_fPauseTime);
        /*
        printf("Clock: started, %u ms elapsed since last stop\n", 
            m_systemTime - m_pauseTime);
        */
    }

    m_bRunning = true;
}
//---------------------------------------------------------------------------
void Clock::Stop()
{
    if (m_bRunning)
    {
        Update();

        m_fPauseTime = m_fSystemTime;
        /*
        printf("Clock: stopped, paused at %u ms\n", m_pauseTime);
        */
    }

    m_bRunning = false;
}
//---------------------------------------------------------------------------
void Clock::Update()
{
    m_fLastTime = m_fThisTime;
    m_fThisTime = NiGetCurrentTimeInSec();

    // convert to elapsed time, also handle rollover
    float fElapsed;
    if (m_fThisTime < m_fLastTime)
        fElapsed = m_fLastTime - m_fThisTime;
    else
        fElapsed = m_fThisTime - m_fLastTime;

    // system time is scaled real or fixed time. it never pauses.
    m_fSystemTime += fElapsed * m_fScale;
}
//---------------------------------------------------------------------------
void Clock::BeginFrame()
{
    // Begin a new frame. This method is normally called
    // immediately AFTER rendering the previous frame, and
    // sets the context for all work which will be rendered
    // on the next frame.
    //
    // This method increments the frame count and samples real
    // time to determine the elapsed time since the last frame.
    //
    // <Render frame n>
    // <Begin frame n+1>
    // <Task1>
    // <Task2>
    // <Task3...>
    // <Render frame n+1>
    //
    
    // If running with a locked frame time, determine how much time
    // to sleep (in milliseconds), if any, and sleep this thread.
    // Note that this code uses the real clock directly.
    if (m_bFrameTimeLocked && !m_bConstantFrameLengthEnabled) 
    {
        float fCurrentFrameTime = NiGetCurrentTimeInSec();

        float fElapsed;
        if (fCurrentFrameTime < m_fLastFrameTime)
            fElapsed = m_fLastFrameTime - fCurrentFrameTime;
        else
            fElapsed = fCurrentFrameTime - m_fLastFrameTime;

        float fRemain = m_fMinFrameTime - fElapsed;
        unsigned int uiSleepMS = 0;

        if (fRemain > 0.0f)
        {
            unsigned int uiSleepMS = (unsigned int)(fRemain * 1000.0f);

            if (uiSleepMS > 0)
            {
                NiSleep(uiSleepMS);
            }
        }

        m_fLastFrameTime = NiGetCurrentTimeInSec();
    }
   
    m_uiFrameCount++;

    // update system time
    Update(); 

    if (m_bRunning)
    {
        // start of this frame = end of last frame
        m_fFrameStart = m_fFrameEnd; 
        // end of this frame = current time
        m_fFrameEnd = m_fSystemTime - m_fSimOffset; 
        // set simulation time to start of frame
        if (m_bConstantFrameLengthEnabled)
            m_fSimTime += m_fConstantFrameLength;
        else
            m_fSimTime = m_fFrameStart; 
    }
    /*
    printf("Clock: begin frame %u (begin %u, end %u), sys=%u, sim=%u (%u)\n", 
        m_frameCount, m_frameStart, m_frameEnd, 
        m_systemTime, m_simTime, m_simOffset);
    */
}
//---------------------------------------------------------------------------
void Clock::AdvanceTo(float fNewTime)
{
    if (m_bRunning && fNewTime >= m_fSimTime)
    {
        m_fSimTime = fNewTime;
        // printf("<CLOCK> advance to %u\n", m_simTime);
    }
}
//---------------------------------------------------------------------------
void Clock::AdvanceToEnd()
{
    if (m_bRunning)
    {
        m_fSimTime = m_fFrameEnd;
        // printf("<CLOCK> advance to %u (end)\n", m_simTime);
    }
}
//---------------------------------------------------------------------------

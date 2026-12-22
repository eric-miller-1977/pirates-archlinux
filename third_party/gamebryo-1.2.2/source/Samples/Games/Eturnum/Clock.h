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

//
// This class manages time for the scheduler
//
// For clarity, this keeps tracks of both real time and virtual time.
//
// System time ....... real time (zero-based)
// Simulation time ... virtual time (zero-based)
// Frame ............. current frame
//

#ifndef CLOCK_H
#define CLOCK_H

class Clock 
{
public:
    Clock();
    ~Clock();

    void Reset();
    void Run();
    void Stop();
    bool IsRunning() const;

    void Update();
    void BeginFrame();

    float GetSystem();
    float GetTime() const;
    unsigned int GetFrame() const;
    float GetFrameStart() const;
    float GetFrameEnd() const;

    void AdvanceTo(float fNewTime);
    void AdvanceToEnd();

    // scale system time
    void SetScale(float fScale);

    // framerate limiting mode
    void GetMinFrameTime(bool& bOn, float& fMinFrameTime);
    void SetMinFrameTime(bool bOn, float fMinFrameTime = (1.0f / 60.0f));

    //Constant frame time functions
    float GetConstantFrameLength();
    void SetConstantFrameLength(float fLength);

    bool IsConstantLengthEnabled();
    void EnableConstantLength(bool bEnable);

protected:
    bool m_bRunning;

    float m_fThisTime;
    float m_fLastTime;

    float m_fSystemTime;
    float m_fSystemOffset;
    float m_fPauseTime;

    unsigned int m_uiFrameCount;
    float m_fFrameStart;
    float m_fFrameEnd;

    float m_fSimTime;
    float m_fSimOffset;

    float m_fScale;
    float m_fMinFrameTime;
    float m_fLastFrameTime;
    bool m_bFrameTimeLocked;

    bool m_bConstantFrameLengthEnabled;
    float m_fConstantFrameLength;
};

#include "Clock.inl"

#endif

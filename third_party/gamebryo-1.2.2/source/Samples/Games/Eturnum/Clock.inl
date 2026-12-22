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

//---------------------------------------------------------------------------
inline bool Clock::IsRunning() const
{ 
    return m_bRunning; 
}
//---------------------------------------------------------------------------
inline float Clock::GetSystem() 
{ 
    Update(); 

    return m_fSystemTime; 
}
//---------------------------------------------------------------------------
inline float Clock::GetTime() const
{ 
    return m_fSimTime; 
}
//---------------------------------------------------------------------------
inline unsigned int Clock::GetFrame() const
{ 
    return m_uiFrameCount; 
}
//---------------------------------------------------------------------------
inline float Clock::GetFrameStart() const
{ 
    return m_fFrameStart; 
}
//---------------------------------------------------------------------------
inline float Clock::GetFrameEnd() const
{ 
    return m_fFrameEnd; 
}
//---------------------------------------------------------------------------
inline void Clock::SetScale(float fScale)
{
    m_fScale = fScale;
}
//---------------------------------------------------------------------------
inline void Clock::GetMinFrameTime(bool& bOn, float& fMinFrameTime)
{
    bOn = m_bFrameTimeLocked;
    m_fMinFrameTime = fMinFrameTime;
}
//---------------------------------------------------------------------------
inline void Clock::SetMinFrameTime(bool bOn, float fMinFrameTime)
{
    m_fMinFrameTime = fMinFrameTime;
    m_bFrameTimeLocked = bOn;
}
//---------------------------------------------------------------------------
inline float Clock::GetConstantFrameLength()
{
    return m_fConstantFrameLength;
}
//---------------------------------------------------------------------------
inline void Clock::SetConstantFrameLength(float fLength)
{
    m_fConstantFrameLength = fLength;
}
//---------------------------------------------------------------------------
inline bool Clock::IsConstantLengthEnabled()
{
    return m_bConstantFrameLengthEnabled;
}
//---------------------------------------------------------------------------
inline void Clock::EnableConstantLength(bool bEnable)
{
    m_bConstantFrameLengthEnabled = bEnable;
}
//---------------------------------------------------------------------------


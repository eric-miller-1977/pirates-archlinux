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

#include <eekernel.h>
#include <assert.h>

// SignalSema and WaitSema are very expensive function calls, so this code
// only calls them if one thread tries to enter a critical section while
// it is locked by another thread.

//---------------------------------------------------------------------------
#if !defined(NI_MULTITHREADED)
inline NiCriticalSection::NiCriticalSection()
{
    // An inline stub for high performance single threaded compilation.
    // The regular function is defined in NiCriticalSection.cpp.
}
#endif
//---------------------------------------------------------------------------
inline NiCriticalSection::~NiCriticalSection()
{ 
#if defined(NI_MULTITHREADED)
    DeleteSema(m_iCriticalSema);
#endif
}
//---------------------------------------------------------------------------
#if !defined(NI_MULTITHREADED)
inline void NiCriticalSection::Lock()
{
    // An inline stub for high performance single threaded compilation.
    // The regular function is defined in NiCriticalSection.cpp.
}
#endif
//---------------------------------------------------------------------------
#if !defined(NI_MULTITHREADED)
inline void NiCriticalSection::Unlock()
{ 
    // An inline stub for high performance single threaded compilation.
    // The regular function is defined in NiCriticalSection.cpp.
}
#endif
//---------------------------------------------------------------------------
inline unsigned int NiCriticalSection::GetOwningThreadID() const
{ 
#if defined(NI_MULTITHREADED)
    return m_iThreadOwner;
#else
    return 0;
#endif
}
//---------------------------------------------------------------------------
inline unsigned int NiCriticalSection::GetCurrentLockCount() const
{ 
#if defined(NI_MULTITHREADED)
    return m_uiLockCount;
#else
    return 0;
#endif
}
//---------------------------------------------------------------------------
// Fast Critical Section Methods
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
inline NiFastCriticalSection::NiFastCriticalSection()
{
#if defined(NI_MULTITHREADED)
    SemaParam kSema;

    kSema.initCount = 0;
    kSema.maxCount = 0;
    m_iCriticalSema = CreateSema(&kSema);
    assert(m_iCriticalSema != -1);
    m_iCount = 1;
#endif
}
//---------------------------------------------------------------------------
inline NiFastCriticalSection::~NiFastCriticalSection()
{ 
#if defined(NI_MULTITHREADED)
    DeleteSema(m_iCriticalSema);
#endif
}
//---------------------------------------------------------------------------
inline void NiFastCriticalSection::Lock()
{
#if defined(NI_MULTITHREADED)
    DI();
    
    bool bWait = (--m_iCount < 0);
    
    EI();
            
    if (bWait)
    {
        WaitSema(m_iCriticalSema);
    }
#endif
}
//---------------------------------------------------------------------------
inline void NiFastCriticalSection::Unlock()
{ 
#if defined(NI_MULTITHREADED)
    DI();
    
    bool bSignal = (++m_iCount <= 0);
    
    EI();

    if (bSignal)
    {
        SignalSema(m_iCriticalSema);
    }        
#endif
}
//---------------------------------------------------------------------------

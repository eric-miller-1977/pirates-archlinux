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

//---------------------------------------------------------------------------
inline unsigned int NiGetPerformanceCounter()
{
    unsigned int uiTime;

    asm __volatile__("mfc0 %0, $9" : "=r" (uiTime));

    return uiTime;
}

#ifndef NDEBUG
//---------------------------------------------------------------------------
inline void NiWriteToStdErr(char* pcText)
{
    fputs(pcText, stderr);   
}
//---------------------------------------------------------------------------
#ifndef REPLACE_NIOUTPUTDEBUGSTRING_WITH_NILOG
inline void NiOutputDebugString(const char* pcOut)
{
    fputs(pcOut, stderr);
}
#endif // #ifndef REPLACE_NIOUTPUTDEBUGSTRING_WITH_NILOG
//---------------------------------------------------------------------------
#endif

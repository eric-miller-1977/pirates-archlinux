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

#include "NiBatchExecutionResult.h"

NiImplementRTTI(NiBatchExecutionResult, NiExecutionResult);

//---------------------------------------------------------------------------
NiBatchExecutionResult::NiBatchExecutionResult(ReturnCode eReturnCode) :
    NiExecutionResult(eReturnCode)
{
}
//---------------------------------------------------------------------------
bool NiBatchExecutionResult::WasSuccessful()
{
    for (unsigned int ui = 0; ui < m_pkPluginResults.GetSize(); ui++)
    {
        NiExecutionResult* pkPluginResult = m_pkPluginResults.GetAt(ui);
        if (pkPluginResult && pkPluginResult->m_eReturnCode != 
            NiExecutionResult::EXECUTE_SUCCESS)
            return false;
    }
    return true;
}
//---------------------------------------------------------------------------

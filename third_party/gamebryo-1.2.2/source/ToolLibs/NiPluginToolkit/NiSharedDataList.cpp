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

#include "NiSharedDataList.h"

NiSharedDataList* NiSharedDataList::ms_pkThis = NULL;

//---------------------------------------------------------------------------
void NiSharedDataList::CreateInstance()
{
    assert(ms_pkThis == NULL);
    ms_pkThis = new NiSharedDataList;
}
//---------------------------------------------------------------------------
void NiSharedDataList::DestroyInstance()
{
    assert(ms_pkThis != NULL);
    delete ms_pkThis;
    ms_pkThis = NULL;
}
//---------------------------------------------------------------------------
NiSharedDataList* NiSharedDataList::GetInstance()
{
    return ms_pkThis;
}
//---------------------------------------------------------------------------
void NiSharedDataList::LockSharedData()
{
    assert(ms_pkThis != NULL);
    ms_pkThis->Lock();
}
//---------------------------------------------------------------------------
void NiSharedDataList::UnlockSharedData()
{
    assert(ms_pkThis != NULL);
    ms_pkThis->Unlock();
}
//---------------------------------------------------------------------------
void NiSharedDataList::Lock()
{
    m_kCriticalSection.Lock();
}
//---------------------------------------------------------------------------
void NiSharedDataList::Unlock()
{
    m_kCriticalSection.Unlock();
}
//---------------------------------------------------------------------------
NiSharedDataList::ErrorCode NiSharedDataList::Insert(NiSharedData* pkNewData)
{
    assert(m_kCriticalSection.GetOwningThreadID() == GetCurrentThreadId());

    NiSharedDataPtr spTemp;
    if (m_kSharedDataObjects.GetAt(pkNewData->GetType(), spTemp))
    {
        m_eLastError = DUPLICATE_OBJECT;
        return DUPLICATE_OBJECT;
    }

    m_kSharedDataObjects.SetAt(pkNewData->GetType(), pkNewData);
    m_eLastError = SUCCESS;
    return SUCCESS;
}
//---------------------------------------------------------------------------
NiSharedDataList::ErrorCode NiSharedDataList::Delete(NiSharedDataType pkType)
{
    assert(m_kCriticalSection.GetOwningThreadID() == GetCurrentThreadId());

    NiSharedDataPtr spSharedData;
    m_kSharedDataObjects.GetAt(pkType, spSharedData);

    if (!m_kSharedDataObjects.RemoveAt(pkType))
    {
       m_eLastError = OBJECT_NOT_FOUND;
       return OBJECT_NOT_FOUND;
    }
    m_eLastError = SUCCESS;
    return SUCCESS;
}
//---------------------------------------------------------------------------
NiSharedDataList::ErrorCode 
NiSharedDataList::DeleteAll()
{
    assert(m_kCriticalSection.GetOwningThreadID() == GetCurrentThreadId());

    NiSharedDataType pkType;
    NiSharedDataPtr spSharedData;

    NiTMapIterator kIterator = m_kSharedDataObjects.GetFirstPos();
    while (!m_kSharedDataObjects.IsEmpty())
    {
        m_kSharedDataObjects.GetNext(kIterator, pkType, spSharedData);
        Delete(pkType);
    }
    m_eLastError = SUCCESS;
    return SUCCESS;
}
//---------------------------------------------------------------------------
NiSharedData* NiSharedDataList::Get(NiSharedDataType pkType)
{
    assert(m_kCriticalSection.GetOwningThreadID() == GetCurrentThreadId());

    NiSharedDataPtr spTemp = NULL;
    if (!m_kSharedDataObjects.GetAt(pkType, spTemp))
    {
        m_eLastError = OBJECT_NOT_FOUND;
        return NULL;
    }

    m_eLastError = SUCCESS;

    return spTemp;
}
//---------------------------------------------------------------------------
/// Get the total number of shared data pieces
unsigned int NiSharedDataList::GetSharedDataCount()
{
    return m_kSharedDataObjects.GetCount();
}

//---------------------------------------------------------------------------
/// Get the piece of shared data at a particular location
NiSharedData* NiSharedDataList::GetSharedDataAt(unsigned int uiWhichData)
{
    assert(m_kCriticalSection.GetOwningThreadID() == GetCurrentThreadId());
    NiSharedDataPtr spSharedData = NULL;
    unsigned int uiCount = GetSharedDataCount();
    if (uiWhichData >= uiCount)
    {
        return NULL;
    }
    else
    {
        NiTMapIterator kIterator = m_kSharedDataObjects.GetFirstPos();
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            if (kIterator != NULL)
            {
                NiSharedDataType eType;
                m_kSharedDataObjects.GetNext(kIterator, eType, spSharedData);
                if (ui == uiWhichData)
                    return spSharedData;
            }
            
        }    
    }

    return NULL;
}
//---------------------------------------------------------------------------
/// The last error code generated by this object.
NiSharedDataList::ErrorCode NiSharedDataList::GetLastError()
{
    return m_eLastError;
}

//---------------------------------------------------------------------------

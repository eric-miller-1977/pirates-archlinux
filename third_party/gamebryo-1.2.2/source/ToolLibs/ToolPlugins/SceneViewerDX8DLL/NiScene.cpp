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


#include "NiScene.h"

//---------------------------------------------------------------------------
NiScene::NiScene()
{
#if defined (WIN32)
    m_hIOMutex = NULL;
#endif
    m_spScene = NULL;
}
//---------------------------------------------------------------------------
NiScene::~NiScene()
{
#if defined (WIN32)
    CloseHandle(m_hIOMutex);
#endif
}
//---------------------------------------------------------------------------
bool NiScene::CheckOutSceneGraph(NiNode*& pkSceneRoot, bool bReturnImmediately)
{
#if defined (WIN32)
    pkSceneRoot = NULL;
    if (m_hIOMutex == NULL)
        m_hIOMutex= CreateMutex (NULL, FALSE, NULL);

    if (m_hIOMutex == NULL)
        return false;
    if (bReturnImmediately)
    {
        if (WaitForSingleObject(m_hIOMutex, 0) == WAIT_TIMEOUT)
            return false;
    }
    else
    {
        WaitForSingleObject( m_hIOMutex, INFINITE );
    }
#endif
    pkSceneRoot = m_spScene;
    return true;
}
//---------------------------------------------------------------------------
bool NiScene::CheckInSceneGraph(NiNode*& pkSceneRoot)
{
    m_spScene = pkSceneRoot;
    pkSceneRoot = NULL;
#if defined (WIN32)
    if (m_hIOMutex != NULL)
    {
        ReleaseMutex(m_hIOMutex);
        CloseHandle(m_hIOMutex);
        m_hIOMutex = NULL;
    }
#endif
    return true;
}
//---------------------------------------------------------------------------
void NiScene::DeleteScene()
{
#if defined (WIN32)
    if (m_hIOMutex != NULL)
        WaitForSingleObject(m_hIOMutex, INFINITE);
#endif
    //assert(m_spScene != NULL && m_spScene->GetRefCount() == 1);
    m_spScene = NULL;
}
//---------------------------------------------------------------------------

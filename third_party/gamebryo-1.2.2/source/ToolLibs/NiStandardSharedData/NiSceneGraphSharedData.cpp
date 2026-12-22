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

#include "NiSceneGraphSharedData.h"
#include "NiTimerSharedData.h"
#include "NiSharedDataList.h"
#include "NiRendererSharedData.h"

NiImplementRTTI(NiSceneGraphSharedData, NiSharedData);

//---------------------------------------------------------------------------
NiSceneGraphSharedData::NiSceneGraphSharedData() 
{
    m_spMainRoot = new NiNode;
    m_spMainRoot->SetSelectiveUpdate(true);
    m_spMainRoot->SetSelectiveUpdateTransforms(true);
    m_spMainRoot->SetSelectiveUpdatePropertyControllers(true);
    m_spMainRoot->SetSelectiveUpdateRigid(false);

    UpdateAssociatedSharedData();
}
//---------------------------------------------------------------------------
NiSceneGraphSharedData::~NiSceneGraphSharedData()
{
    NiSharedDataList::LockSharedData();
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    NiSharedDataList* pkSharedData = NiSharedDataList::GetInstance();
    if (!pkSharedData)
    {
        return;
    }

    NiRendererSharedData* pkRendererData = (NiRendererSharedData*) 
        pkSharedData->Get(NiGetSharedDataType(NiRendererSharedData));

    if (pkRendererData)
        pkRendererData->PurgeRendererData(m_spMainRoot);
    NiSharedDataList::UnlockSharedData();

    m_spMainRoot = NULL;
    m_kSceneRoots.RemoveAll();
    m_kNodeInfoMap.RemoveAll();
}
//---------------------------------------------------------------------------
void NiSceneGraphSharedData::AddRoot(NiNode* pkRoot, const char* pcName,
    bool bStreamable, NiPluginToolkitRenderer ePlatform)
{
    if (pkRoot)
    {
        m_spMainRoot->AttachChild(pkRoot);
        m_kSceneRoots.Add(pkRoot);
        NodeInfo* pkInfo = new NodeInfo(pcName, bStreamable, ePlatform);
        m_kNodeInfoMap.SetAt(pkRoot, pkInfo);

        pkRoot->Update(GetLastUpdateTime(pkRoot));
        pkRoot->UpdateProperties();
        pkRoot->UpdateEffects();

        UpdateAssociatedSharedData();
    }
}
//---------------------------------------------------------------------------
NiNodePtr NiSceneGraphSharedData::RemoveRoot(NiNode* pkRoot)
{
    if (!pkRoot)
    {
        return 0;
    }

    NiNodePtr spOriginalRoot = 0;

    for (unsigned int ui = 0; ui < m_kSceneRoots.GetSize(); ui++)
    {
        if (m_kSceneRoots.GetAt(ui) == pkRoot)
        {
            NiRenderer* pkRenderer = NiRenderer::GetRenderer();
            if (pkRenderer)
                pkRenderer->PurgeAllRendererData(pkRoot);

            spOriginalRoot = pkRoot;
            m_spMainRoot->DetachChild(pkRoot);
            m_kSceneRoots.OrderedRemoveAt(ui);
            m_kNodeInfoMap.RemoveAt(pkRoot);
            break;
        }
    }

    return spOriginalRoot;
}
//---------------------------------------------------------------------------
void NiSceneGraphSharedData::RemoveAllRoots()
{
    for (unsigned int ui = 0; ui < m_kSceneRoots.GetSize(); ui++)
    {
        NiNode* pkRoot = m_kSceneRoots.GetAt(ui);
        RemoveRoot(pkRoot);
    }
}
//---------------------------------------------------------------------------
void NiSceneGraphSharedData::UpdateAll(float fTime)
{
    for (unsigned int ui = 0; ui < m_kSceneRoots.GetSize(); ui++)
    {
        NiNode* pkRoot = m_kSceneRoots.GetAt(ui);
        UpdateRoot(pkRoot, fTime);
    }

    NiSharedDataList* pkSharedData = NiSharedDataList::GetInstance();
    if (!pkSharedData)
    {
        return;
    }

    NiTimerSharedData* pkTimerData = (NiTimerSharedData*) 
        pkSharedData->Get(NiGetSharedDataType(NiTimerSharedData));
    if (!pkTimerData)
    {
        pkTimerData = new NiTimerSharedData;
        pkSharedData->Insert(pkTimerData);
    }

    pkTimerData->SetCurrentTime(fTime);
}
//---------------------------------------------------------------------------
void NiSceneGraphSharedData::UpdateRoot(NiNode* pkRoot, float fTime)
{
    pkRoot->Update(fTime);

    NodeInfoPtr spInfo;
    if (m_kNodeInfoMap.GetAt(pkRoot, spInfo))
    {
        spInfo->m_fLastUpdateTime = fTime;
    }
}
//---------------------------------------------------------------------------
unsigned int NiSceneGraphSharedData::GetRootCount()
{
    return m_kSceneRoots.GetSize();
}
//---------------------------------------------------------------------------
NiNode* NiSceneGraphSharedData::GetRootAt(unsigned int uiIndex)
{
    if (uiIndex >= m_kSceneRoots.GetSize())
    {
        return NULL;
    }

    return m_kSceneRoots.GetAt(uiIndex);
}
//---------------------------------------------------------------------------
NiString NiSceneGraphSharedData::GetRootName(NiNode* pkRoot)
{
    NiString strRootName;

    if (!pkRoot)
    {
        return strRootName;
    }

    NodeInfoPtr spInfo;
    if (m_kNodeInfoMap.GetAt(pkRoot, spInfo))
    {
        strRootName = spInfo->m_strName;
    }

    return strRootName;
}
//---------------------------------------------------------------------------
bool NiSceneGraphSharedData::IsRootStreamable(NiNode* pkRoot)
{
    if (!pkRoot)
    {
        return false;
    }

    NodeInfoPtr spInfo;
    if (m_kNodeInfoMap.GetAt(pkRoot, spInfo))
    {
        return spInfo->m_bStreamable;
    }

    return false;
}
//---------------------------------------------------------------------------
float NiSceneGraphSharedData::GetLastUpdateTime(NiNode* pkRoot)
{
    if (!pkRoot)
    {
        return -1.0f;
    }

    NodeInfoPtr spInfo;
    if (m_kNodeInfoMap.GetAt(pkRoot, spInfo))
    {
        return spInfo->m_fLastUpdateTime;
    }

    return -1.0f;
}
//---------------------------------------------------------------------------
NiNodePtr NiSceneGraphSharedData::GetFullSceneGraph()
{
    return m_spMainRoot;
}
//---------------------------------------------------------------------------
void NiSceneGraphSharedData::UpdateAssociatedSharedData()
{
    NiSharedDataList* pkSharedData = NiSharedDataList::GetInstance();
    if (!pkSharedData)
    {
        return;
    }

    NiTimerSharedData* pkTimerData = (NiTimerSharedData*) 
        pkSharedData->Get(NiGetSharedDataType(NiTimerSharedData));
    if (pkTimerData)
    {
        pkTimerData->CollectData(GetFullSceneGraph());
    }

}
//---------------------------------------------------------------------------
NiPluginToolkitRenderer NiSceneGraphSharedData::GetRootPlatform(
    NiNode* pkRoot)
{
    if (!pkRoot)
    {
        return RENDER_UNKNOWN;
    }

    NodeInfoPtr spInfo;
    if (m_kNodeInfoMap.GetAt(pkRoot, spInfo))
    {
        return spInfo->m_ePlatform;
    }
    return RENDER_UNKNOWN;
}
//---------------------------------------------------------------------------

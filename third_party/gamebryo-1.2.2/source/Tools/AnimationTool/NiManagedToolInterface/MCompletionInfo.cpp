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

#include "stdafx.h"
#include "MCompletionInfo.h"
#include "MFramework.h"

using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MCompletionInfo::MCompletionInfo(
    NiActorManager::CompletionInfo* pkCompletionInfo) :
    m_pkCompletionInfo(NULL)
{
    assert(pkCompletionInfo);
    SetCompletionInfo(pkCompletionInfo);
    BuildChainCompletionInfoArray();
}
//---------------------------------------------------------------------------
void MCompletionInfo::SetCompletionInfo(
    NiActorManager::CompletionInfo* pkCompletionInfo)
{
    if (m_pkCompletionInfo)
    {
        m_pkCompletionInfo->DecRefCount();
    }
    m_pkCompletionInfo = pkCompletionInfo;
    if (m_pkCompletionInfo)
    {
        m_pkCompletionInfo->IncRefCount();
    }
}
//---------------------------------------------------------------------------
void MCompletionInfo::BuildChainCompletionInfoArray()
{
    m_aChainCompletionInfo = NULL;

    unsigned int uiCount = m_pkCompletionInfo->m_kChainCompletionInfoSet
        .GetSize();
    if (uiCount > 0)
    {
        m_aChainCompletionInfo = new MChainCompletionInfo*[uiCount];
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            m_aChainCompletionInfo[ui] = new MChainCompletionInfo(
                m_pkCompletionInfo->m_kChainCompletionInfoSet.GetAt(ui));
        }
    }
}
//---------------------------------------------------------------------------
float MCompletionInfo::get_FrameInDestWhenTransitionCompletes()
{
    return m_pkCompletionInfo->m_fFrameInDestWhenTransitionCompletes;
}
//---------------------------------------------------------------------------
float MCompletionInfo::get_TimeToCompleteTransition()
{
    return m_pkCompletionInfo->m_fTimeToCompleteTransition;
}
//---------------------------------------------------------------------------
float MCompletionInfo::get_FrameTransitionOccursInSrc()
{
    return m_pkCompletionInfo->m_fFrameTransitionOccursInSrc;
}
//---------------------------------------------------------------------------
float MCompletionInfo::get_TimeForChainToComplete()
{
    return m_pkCompletionInfo->m_fTimeForChainToComplete;
}
//---------------------------------------------------------------------------
MTransition::MBlendPair* MCompletionInfo::get_BlendPair()
{
    return new MTransition::MBlendPair(m_pkCompletionInfo->m_pkBlendPair);
}
//---------------------------------------------------------------------------
MChainCompletionInfo* MCompletionInfo::get_ChainCompletionInfo()[]
{
    return m_aChainCompletionInfo;
}
//---------------------------------------------------------------------------
MChainCompletionInfo::MChainCompletionInfo(
    NiActorManager::ChainCompletionInfo* pkChainCompletionInfo) :
    m_pkChainCompletionInfo(NULL)
{
    assert(pkChainCompletionInfo != NULL);
    SetChainCompletionInfo(pkChainCompletionInfo);
}
//---------------------------------------------------------------------------
void MChainCompletionInfo::SetChainCompletionInfo(
    NiActorManager::ChainCompletionInfo* pkChainCompletionInfo)
{
    if (m_pkChainCompletionInfo)
    {
        m_pkChainCompletionInfo->DecRefCount();
    }
    m_pkChainCompletionInfo = pkChainCompletionInfo;
    if (m_pkChainCompletionInfo)
    {
        m_pkChainCompletionInfo->IncRefCount();
    }
}
//---------------------------------------------------------------------------
float MChainCompletionInfo::get_SeqStart()
{
    return m_pkChainCompletionInfo->m_fSeqStart;
}
//---------------------------------------------------------------------------
float MChainCompletionInfo::get_TransStart()
{
    return m_pkChainCompletionInfo->m_fTransStart;
}
//---------------------------------------------------------------------------
float MChainCompletionInfo::get_TransEnd()
{
    return m_pkChainCompletionInfo->m_fTransEnd;
}
//---------------------------------------------------------------------------
float MChainCompletionInfo::get_InSeqBeginFrame()
{
    return m_pkChainCompletionInfo->m_fInSeqBeginFrame;
}
//---------------------------------------------------------------------------
String* MChainCompletionInfo::get_Name()
{
    return m_pkChainCompletionInfo->m_pcName;
}
//---------------------------------------------------------------------------
String* MChainCompletionInfo::get_NextName()
{
    return m_pkChainCompletionInfo->m_pcNextName;
}
//---------------------------------------------------------------------------
MTransition::TransitionType MChainCompletionInfo::get_TransitionType()
{
    return MTransition::TranslateTransitionType(
        m_pkChainCompletionInfo->m_pkTransition->GetType(),
        new MTransition(MFramework::Instance->Animation,
        m_pkChainCompletionInfo->m_uiSrcID,
        m_pkChainCompletionInfo->m_uiDesID,
        m_pkChainCompletionInfo->m_pkTransition));
}
//---------------------------------------------------------------------------

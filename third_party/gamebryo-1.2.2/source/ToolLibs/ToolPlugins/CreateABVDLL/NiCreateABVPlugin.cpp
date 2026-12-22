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

#include <StdAfx.h>
#include "NiCreateABVPlugin.h"
#include "NiCreateABVDialog.h"
#include "CreateABVResultsDialog.h"

NiImplementRTTI(NiCreateABVPlugin, NiPlugin);

//---------------------------------------------------------------------------
const char* FindSubString(const char* pcStr, const char* pcKey,
    bool bFindTermination = 0 )
{
    if (pcStr == NULL)
        return NULL;

    // looks for the first ocurrance of the given string key in the main 
    // string, returning a pointer to the start of that substring if found
    unsigned int uiLength = strlen(pcKey);

    while(pcStr && pcStr[0])
    {
        if(!strncmp(pcStr, pcKey, uiLength))
        {
            if (bFindTermination)
            {
                pcStr += uiLength;

                while (*pcStr == ' ')
                    pcStr++;
            }

            return pcStr;
        }
        pcStr++;
    }

    return NULL;
}
//---------------------------------------------------------------------------
bool ParseWireframeABVStr(char* pcStr, char* pcType, float* pafColor, 
    float& fMult, char* pcName)
{
    char acTag[256] ="";
    char acUpperTag[256] = "";
    strcpy(pcName,"");

    const char* pcEndStr = FindSubString(pcStr,"\n");
    unsigned int uiLen = strlen(pcStr);
    if (pcEndStr)
       uiLen -= strlen(pcEndStr);

    if (uiLen == 0 || uiLen >= 256)   
        return false;

    strncpy(acTag,pcStr,uiLen);
    strncpy(acUpperTag,pcStr,uiLen);
    strupr( acUpperTag );

    const char* pcMatch;
    pcMatch = FindSubString(acUpperTag,"NDL_WIREFRAME");
    pcMatch = FindSubString(pcMatch,"=",true);
    
    if (!pcMatch)
        return false;  

    sscanf(pcMatch,"%s %f %f %f %f",pcType,
        &pafColor[0], &pafColor[1], &pafColor[2], &fMult);
    pcMatch = FindSubString(acTag,"=",true);
    pcMatch = pcMatch + strlen(pcType);

    const char* pcNamePtr = FindSubString(pcMatch,"\"",true);
    
    if (pcNamePtr == NULL)
        return false; // opening not found.

    const char* pcEndPtr = FindSubString(pcNamePtr,"\""); // ending
    
    if (pcEndPtr == NULL)
        return false; // closing not found

    unsigned int len = 0;
    
    if (pcNamePtr)
        len = strlen(pcNamePtr);
    if (pcEndPtr)
        len -= strlen(pcEndPtr);
    strncpy(pcName,pcNamePtr,len);

    return true;
}
//---------------------------------------------------------------------------
void CreateSelectionBox(NiNode* pkNode, NiColor kColor, float fMult,
    char *pcSelectName)
{
    NiNode* pkProxy = NiOptimizeABV::GetNodeByFirstToken(pkNode, "NDLCD");

    assert(pkProxy);

    if (pkProxy == NULL)
        return;

    NiOptimizeABV::CreateWireABVProxy(pkProxy, kColor, fMult, pcSelectName);

    NiNode* pkNodeA = pkProxy->GetParent();
    NiNode* pkNode3 = (NiNode*)pkNodeA->GetObjectByName(pcSelectName);
    pkNode3->SetAppCulled(true);
    pkNode3->SetSelectiveUpdate(false);
}
//---------------------------------------------------------------------------
void ExecuteWireframeABVInstruction(NiNodePtr spNode, char* pcType,
    float*  pafColor, float fMult, char* pcName, bool bABV, bool bABVProxy, 
    bool bSelection)
{
    if (bABV && strcmp(pcType,"ABV")==0)
    {
        NiOptimizeABV::CreateWireABV(spNode,
            NiColor(pafColor[0], pafColor[1], pafColor[2] ),
            fMult, pcName, false);
    }
    else if (bABVProxy && strcmp(pcType,"ABVPROXY")==0)
    {
       NiOptimizeABV::CreateWireABVProxy(spNode,
           NiColor(pafColor[0], pafColor[1], pafColor[2]),
           fMult, pcName);
    }
    else if (bSelection && strcmp(pcType,"ABVSELECTION")==0)
    {
        unsigned int uiChildCnt = spNode->GetChildCount();

        unsigned int uiChild;
        for(uiChild=0;uiChild < uiChildCnt; uiChild++)
        {
            NiNode* pkSel = (NiNode*)spNode->GetAt(uiChild);
            CreateSelectionBox(pkSel,
                NiColor(pafColor[0],pafColor[1],pafColor[2]), fMult,
                (char*)pcName);
        }
    }
    else
    {
        assert(0);
    }
}
//---------------------------------------------------------------------------
void CreateUserDefinedWireFrames(NiNodePtr spNode, bool bABV, bool bABVProxy,
    bool bSelection)
{
    unsigned int uiCnt = 0;
    const char* pcStr = NULL;
            
    // user define?
    NiObjectNET* pkObj = NiSmartPointerCast(NiObjectNET,spNode);

    for (uiCnt=0; uiCnt < pkObj->GetExtraDataSize(); uiCnt++)
    {
        NiExtraData* pkExtra = pkObj->GetExtraDataAt(uiCnt);

        if(NiIsKindOf(NiStringExtraData,pkExtra))
        {
            const char* pcExtra = ((NiStringExtraData*)pkExtra)->GetValue();
            char* pcNewExtra = NULL;
            if (pcExtra)
            {
                pcNewExtra = new char[strlen(pcExtra) + 1];
                strcpy(pcNewExtra,pcExtra);
            }
            char* pcCurr = pcNewExtra;

            const char* pcNext = NULL;
            
            while(pcCurr)
            {
                char* pcNext = (char*)FindSubString(pcCurr,"\n");
                char pcType[80] = "";
                char pcName[256] = "";
                float afColor[3];
                float fMult = 0.0f;

                if (ParseWireframeABVStr(pcCurr, pcType, afColor, fMult, 
                    pcName))
                {
                    ExecuteWireframeABVInstruction(spNode, pcType, afColor,
                        fMult, pcName, bABV, bABVProxy, bSelection);

                    if (pcNext)
                    {
                        // delete the portion of the string data.
                        unsigned int uiLenNext = strlen(pcNext);
                        strcpy(pcCurr,pcNext+1);
                        pcNext = pcCurr + uiLenNext;
                        pcNext = pcCurr;
                    }
                    else
                    {
                        strcpy(pcCurr,"");
                    }
                                   
                    pcCurr = pcNext;
                }
                else
                {
                    pcCurr = pcNext;
                    if (pcCurr)
                        pcCurr++;
                }
            }

            if (strcmp(pcExtra,pcNewExtra) != 0)
            {
                // some string data can be removed.
                pkObj->RemoveExtraDataAt(uiCnt);

                if (pcNewExtra && (strcmp(pcNewExtra,"") != 0) &&
                    strcmp(pcNewExtra,"\r\n") != 0)
                    pkObj->AddExtraData(new NiStringExtraData(pcNewExtra));

                // We effect the count, so adjust.
                if (uiCnt)
                    uiCnt--;
            }
            delete [] pcNewExtra;
        }
    }

    unsigned int uiNumChildren = spNode->GetChildCount();
    for (uiCnt = 0; uiCnt < uiNumChildren; uiCnt++)
    {
        NiAVObject* pkObj = spNode->GetAt(uiCnt);

        if (NiIsKindOf(NiNode, pkObj))
            CreateUserDefinedWireFrames((NiNode*)pkObj, bABV, bABVProxy,
            bSelection);
    }
}
//---------------------------------------------------------------------------
NiCreateABVPlugin::NiCreateABVPlugin() :
    NiPlugin("Create ABV", "1.0", 
    "Turn geometry into an alternate bounding volume.",
    "Turn geometry into an alternate bounding volume.")
{
}
//---------------------------------------------------------------------------
bool NiCreateABVPlugin::CanExecute(NiPluginInfo* pkInfo)
{
    if (pkInfo->GetClassName() == "NiCreateABVPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiCreateABVPlugin::Execute(
    const NiPluginInfo* pkInfo)
{
    // Get the Scene graph from the shared data
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);


    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*)
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));
    if (!pkSGSharedData)
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // Check the PluginInfo to double check the type
    if(pkInfo->GetType() != "PROCESS")
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    for (unsigned int ui = 0; ui < pkSGSharedData->GetRootCount(); ui++)
    {
        NiNodePtr spScene = pkSGSharedData->GetRootAt(ui);
        spScene->Update(0.0f);

        assert(spScene);
        if (spScene)
        {
            NiTPointerList<char*> pkCharErrors;

            if (pkInfo->GetValue("CreateABV") == "TRUE")
                NiOptimizeABV::CreateABVFromProxy(spScene, &pkCharErrors);


            // Convert Char Errors to NiString Errors.
            while (!pkCharErrors.IsEmpty())
            {
                NiString* pkString = new NiString(pkCharErrors.GetHead());
                m_pkErrors.AddTail(pkString);

                delete[] pkCharErrors.RemoveHead();
            }

            bool bABV = (pkInfo->GetValue("CreateWireframeABV") == "TRUE");
            bool bABVProxy = (pkInfo->GetValue("CreateWireframeABVProxy")
                == "TRUE");
            bool bSelected = (pkInfo->GetValue("CreateWireframeSelection")
                == "TRUE");

            if (bABV || bABVProxy || bSelected)
                CreateUserDefinedWireFrames(spScene,bABV,bABVProxy,bSelected);

            if (pkInfo->GetValue("RemoveProxyGeometry") == "TRUE")
                NiOptimizeABV::RemoveByFirstToken(spScene, "NDLCD");

            // Show any errors which have occured.
            ShowAllErrors();

        }
    }

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
NiPluginInfo* NiCreateABVPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiPluginInfo();
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NiCreateABVPlugin");
    pkPluginInfo->SetType("PROCESS");
        
    pkPluginInfo->SetBool("CreateABV", true);
    pkPluginInfo->SetBool("CreateWireframeABVProxy", false);
    pkPluginInfo->SetBool("CreateWireframeABV", false);
    pkPluginInfo->SetBool("CreateWireframeSelection", false);
    pkPluginInfo->SetBool("RemoveProxyGeometry", true);

    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NiCreateABVPlugin::HasManagementDialog()
{
    return true;
}
//---------------------------------------------------------------------------
bool NiCreateABVPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
        NiWindowRef hWndParent)
{
    NiCreateABVDialog kDialog(m_hModule, hWndParent, pkInitialInfo);

    switch(kDialog.DoModal())
    {
    case IDOK:
        // Copy over the results
        pkInitialInfo->RemoveAllParameters();
        kDialog.GetResults()->Clone(pkInitialInfo);
        break;
    case IDCANCEL:
        return false;
        break;
    default:
        assert(false);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiCreateABVPlugin::ClearAllErrors()
{
    // remove all errors deleting the strings
    while (!m_pkErrors.IsEmpty())
    {
        delete m_pkErrors.RemoveHead();
    }
}
//---------------------------------------------------------------------------
void NiCreateABVPlugin::ClearAllSectionErrors()
{
    // remove all errors deleting the strings
    while (!m_pkSectionErrors.IsEmpty())
    {
        delete m_pkSectionErrors.RemoveHead();
    }
}
//---------------------------------------------------------------------------
void NiCreateABVPlugin::AppendAllSectionErrors()
{
    // remove all errors deleting the strings
    while (!m_pkSectionErrors.IsEmpty())
    {
        m_pkErrors.AddTail( m_pkSectionErrors.RemoveHead() );;
    }
}
//---------------------------------------------------------------------------
void NiCreateABVPlugin::ShowAllErrors()
{
    if (m_pkErrors.IsEmpty())
        return;


    CreateABVResultsDialog kDialog(m_hModule, NULL, &m_pkErrors );

    kDialog.DoModal();

    ClearAllErrors();
    ClearAllSectionErrors();
}
//---------------------------------------------------------------------------

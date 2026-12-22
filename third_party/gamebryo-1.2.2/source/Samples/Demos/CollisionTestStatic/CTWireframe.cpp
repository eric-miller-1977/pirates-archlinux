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

#include <NiColor.h>
#include "CTWireframe.h"

static char acProxyName[9] = "ProxyABV";
static char acABVName[8] = "WireABV";
static char acFlashName[9] = "FlashABV";

//---------------------------------------------------------------------------
void CountByName(NiAVObject* pkObject, const char* pcName, 
    unsigned int& uiCount)
{
    if (!pkObject)
        return;

    if (pkObject->GetName())
    {
        if (!strcmp(pcName, pkObject->GetName()))
            uiCount++;
    }

    // If pkObject is a node, recurse over children.
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
            {
                CountByName(pkChild, pcName, uiCount);
            }
        }
    }
}
//---------------------------------------------------------------------------
void StoreNodesWithName(NiAVObject* pkObject,
    const char* pcName, NiNode** ppkArray, unsigned int& uiIndex)
{
    if (!pkObject)
        return;

    if (pkObject->GetName())
    {
        if (!strcmp((const char*)pcName, pkObject->GetName()))
        {
            ppkArray[uiIndex] = (NiNode*)pkObject;
            uiIndex++;
        }
    }

    // If pkObject is a node, recurse over children.
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
            {
                StoreNodesWithName(pkChild, pcName, ppkArray, uiIndex);
            }
        }
    }
}
//---------------------------------------------------------------------------
NiNode* GetProxyNode(NiNode* pkNode)
{
    const char* pcName = pkNode->GetName();
    if (strcmp(pcName,"Soldier01")==0)
          return (NiNode*)(pkNode->GetObjectByName("Bip01"));
    else if (strcmp(pcName,"Soldier02")==0)
          return (NiNode*)(pkNode->GetObjectByName("Bip02"));
    return pkNode; 
}
//---------------------------------------------------------------------------
CTWireframe::CTWireframe()
{
    m_bToggleSomething = false;
    m_bToggleShowAnyWireFrames = false;
    m_bToggleWireABVs = false;
    m_bToggleWireProxies = false;
    m_bToggleWireFlashes = false;

    m_bShowWireFlashes = true;
    m_bShowWireABVProxies = false;
    m_bShowWireABVs = false;

    m_pkCurrSelect = 0;
    m_uiHitCount = 0;
    m_uiNumModels = 0;
    m_uiObjectCount = 0;

    m_pkFlashMap = new NiTMap<NiNode*, FlashRec*>(111);

    m_kCollideRec.m_pkFlashMap = m_pkFlashMap;

    return;
}
//---------------------------------------------------------------------------
CTWireframe::~CTWireframe()
{
    delete [] m_pkWireABVs;
    delete [] m_pkWireProxies;
    delete [] m_pkWireFlashes;
    delete [] m_pkWireSelects;        
    delete [] m_ppkHits;

    NiTMapIterator kPos = m_pkFlashMap->GetFirstPos();  
    while(kPos)
    {
        NiNode* pkNode;
        CTWireframe::FlashRec* pkRecord;
        m_pkFlashMap->GetNext(kPos, pkNode, pkRecord);
        delete pkRecord;
    }

    m_pkFlashMap->RemoveAll();

    delete m_pkFlashMap;

    unsigned int i;
    for (i = 0; i < m_uiNumModels; i++)
        m_pspModel[i] = 0;

    delete [] m_pspModel;
}
//---------------------------------------------------------------------------
void CTWireframe::Initialize(NiNode* pkNode, 
    unsigned int uiColliders,
    unsigned int uiCollidees)
{
    // Allocate memory for Wire Selects.
    m_uiNumModels = uiColliders + uiCollidees; 
    m_uiColliders = uiColliders;

    // Create Selection Boxes for each collider
    NiNode* pkColliders = (NiNode*)(pkNode->GetObjectByName("Colliders"));
    m_pkWireSelects = new WireRec[uiColliders]; 
    
    unsigned int i;
    for (i=0; i < uiColliders; i++)
        CreateSelectionBox((NiNode*)(pkColliders->GetAt(i)));

    NiNode* pkCollidees = (NiNode*)(pkNode->GetObjectByName("Collidees"));
    
    m_pspModel = new NiNodePtr[m_uiNumModels];     
    for (i=0; i < m_uiNumModels; i++)
    {
        if (i < uiColliders) 
        {
            NiNode* pkNode2 = (NiNode*)(pkColliders->GetAt(i));
            NiNode* pkNode3 = GetProxyNode(pkNode2);
            m_pspModel[i] = pkNode3;
        }
        else
        {

            NiNode* pkNode2 = (NiNode*)(pkCollidees->GetAt(i-uiColliders));
            NiNode* pkNode3 = GetProxyNode(pkNode2); 
            m_pspModel[i] = pkNode3;
        }
    }

    
    CreateWireframePointerTables(pkNode);

    m_uiCurrentModel = uiColliders-1;
    SelectModel();
}
//---------------------------------------------------------------------------
void CTWireframe::CreateSelectionBox(NiNode* pkNode)
{
    const char* pcSelectName = "Select Box";

    m_pkWireSelects[m_uiObjectCount].pkNode = pkNode;
    m_pkWireSelects[m_uiObjectCount].spWire = 
        (NiNode*)m_pkWireSelects[m_uiObjectCount].pkNode->GetObjectByName(
        pcSelectName);
    
    m_uiObjectCount++;
}
//---------------------------------------------------------------------------
void CTWireframe::HandleWireToggles()
{
    // determine if we need to change status of any wireframes
    if (m_bToggleSomething)
    {
        unsigned int i;
        m_bToggleSomething = false;
        if (m_bToggleShowAnyWireFrames)
            m_bToggleShowAnyWireFrames = false;

        if (m_bToggleWireABVs)
        {
            m_bToggleWireABVs = false;
            m_bShowWireABVs = !m_bShowWireABVs;

            if (m_bShowWireABVs)
            {
                for (i = 0; i < m_uiNumABVs; i++)
                {
                    m_pkWireABVs[i].spWire->SetAppCulled(false);
                    m_pkWireABVs[i].spWire->SetSelectiveUpdate(true);
                }
            }
            else
            {
                for (i = 0; i < m_uiNumABVs; i++)
                {
                    m_pkWireABVs[i].spWire->SetAppCulled(true);
                    m_pkWireABVs[i].spWire->SetSelectiveUpdate(false);
                }
            }
        }

        if (m_bToggleWireProxies)
        {
            m_bToggleWireProxies = false;
            m_bShowWireABVProxies = !m_bShowWireABVProxies;

            if (m_bShowWireABVProxies)
            {
                for (i = 0; i < m_uiNumABVs; i++)
                {
                    m_pkWireProxies[i].spWire->SetAppCulled(false);
                    m_pkWireProxies[i].spWire->SetSelectiveUpdate(true);
                }
            }
            else
            {
                for (i = 0; i < m_uiNumABVs; i++)
                {
                    m_pkWireProxies[i].spWire->SetAppCulled(true);
                    m_pkWireProxies[i].spWire->SetSelectiveUpdate(false);
                }
            }
        }

        if (m_bToggleWireFlashes)
        {
            m_bToggleWireFlashes = false;
            m_bShowWireFlashes = !m_bShowWireFlashes;
        }
    }
}
//---------------------------------------------------------------------------
void CTWireframe::CreateWireframePointerTables(NiNode* pkNode)
{
    // count wireProxies & allocate pointer arrays to ABV & proxy wireframes 
    m_uiNumABVs = 0;
    CountByName(pkNode, acABVName, m_uiNumABVs);

    // store pointers to all the wireABVproxies & their parents 
    m_pkWireProxies = (CTWireframe::WireRec*)StoreWireframeInfo(
        acProxyName, pkNode);
    m_pkWireABVs = (CTWireframe::WireRec*)StoreWireframeInfo(
        acABVName, pkNode);
    m_pkWireFlashes = (CTWireframe::WireRec*)StoreWireframeInfo(
        acFlashName, pkNode);

    // create array for storing displayed wireflashes
    m_ppkHits = new CTWireframe::WireRec*[m_uiNumABVs];

    // initialize the m_pkFlashMap hash table
    CTWireframe::FlashRec* pkRecord;
    
    unsigned int i;
    for (i = 0; i < m_uiNumABVs; i++)
    {
        pkRecord = new CTWireframe::FlashRec(&m_pkWireFlashes[i],
            CTWireframe::FlashRec::OFF);
        m_pkFlashMap->SetAt(m_pkWireFlashes[i].pkNode, pkRecord);
    }
}
//---------------------------------------------------------------------------
void* CTWireframe::StoreWireframeInfo(const char* pcName, NiNode* pkNode)
{
    unsigned int i = 0;
    CTWireframe::WireRec* pkStore = new CTWireframe::WireRec[m_uiNumABVs];
    NiNode** ppkTemp = new NiNode*[m_uiNumABVs];
    memset(ppkTemp, 0, sizeof(NiNode*) * m_uiNumABVs);

    StoreNodesWithName(pkNode, pcName, ppkTemp, i); 

    for (i = 0; i < m_uiNumABVs; i++)
    {
        if (ppkTemp[i])
        {
            pkStore[i].spWire = ppkTemp[i];
            pkStore[i].pkNode = ppkTemp[i]->GetParent();

            pkStore[i].spWire->SetAppCulled(true);
            pkStore[i].spWire->SetSelectiveUpdate(false);
        }
        else
        {
            pkStore[i].spWire = 0;
            pkStore[i].pkNode = 0;
        }
    }

    delete [] ppkTemp;
    return (void*)pkStore;
}

void CTWireframe::Update()
{
    // Update the wire flashes
    // need to do this even if not displaying flashes in case they're toggled
    // reset hit count for flash array (no need to clear members)
    if (m_bShowWireFlashes)
    {
        unsigned int i;
        for (i = 0; i < m_uiHitCount; i++)
        {
            m_ppkHits[i]->spWire->SetAppCulled(true);
            m_ppkHits[i]->spWire->SetSelectiveUpdate(false);
        }
    }

    m_uiHitCount = 0;

    // iterate through all WireFlash models
    unsigned int i;
    for (i = 0; i < m_uiNumABVs; i++)
    {
        CTWireframe::FlashRec* pkFlashRec;
        m_pkFlashMap->GetAt(m_pkWireFlashes[i].pkNode, pkFlashRec);

        if (pkFlashRec->m_eState == CTWireframe::FlashRec::ON_NEW)
        {
            // add to flash display array and set state for next round
            pkFlashRec->m_eState = CTWireframe::FlashRec::ON_OLD;
            m_ppkHits[m_uiHitCount++] = pkFlashRec->m_pkWireRec;
            
            m_ppkHits[m_uiHitCount-1]->spWire->SetAppCulled(false);
            m_ppkHits[m_uiHitCount-1]->spWire->SetSelectiveUpdate(true);
            m_ppkHits[m_uiHitCount-1]->spWire->Update(0.0f);
        }
        else
        {
            // just set state for next round
            pkFlashRec->m_eState = CTWireframe::FlashRec::OFF;
        }
    }

    HandleWireToggles();
}
//---------------------------------------------------------------------------
void CTWireframe::SelectModel()
{
    m_uiCurrentModel = (m_uiCurrentModel + 1) % (m_uiColliders);

    assert(m_uiCurrentModel <= m_uiColliders);

    if (m_pkCurrSelect) // erase old
    {
        m_pkCurrSelect->spWire->SetAppCulled(true);
        m_pkCurrSelect->spWire->SetSelectiveUpdate(false);
    }

    if (m_uiCurrentModel < m_uiColliders)
        m_pkCurrSelect = &m_pkWireSelects[m_uiCurrentModel];
    else
        m_pkCurrSelect = 0;

    if (m_pkCurrSelect) // show new
    {
        m_pkCurrSelect->spWire->SetAppCulled(false);
        m_pkCurrSelect->spWire->SetSelectiveUpdate(true);
    }
}
//---------------------------------------------------------------------------
void CTWireframe::UpdateWireSelect(float fTime)
{
    if (m_pkCurrSelect)
        m_pkCurrSelect->spWire->Update(fTime);
}
//---------------------------------------------------------------------------

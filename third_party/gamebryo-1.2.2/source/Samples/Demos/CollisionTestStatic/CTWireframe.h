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

#ifndef CTWIREFRAME_H
#define CTWIREFRAME_H

#include <NiNode.h>
#include <NiCollisionGroup.h>

class CTWireframe
{
public:
    CTWireframe();
    ~CTWireframe();

    // accessors
    NiNode* GetModel(unsigned int uiIndex);
    NiNode* GetSelectedModel();
    unsigned int GetNumModels();

    // functions
    void ToggleShowAnyWireFrames();
    void ToggleWireABVProxies(); 
    void ToggleWireFlashes();
    void ToggleWireABVs();

    void Initialize(NiNode* pkNode, 
        unsigned int uiColliders,
        unsigned int uiCollidees);
    void CreateSelectionBox(NiNode* pkNode);
    void HandleWireToggles();
    void* StoreWireframeInfo(const char* pcName, NiNode *pkNode);
    void CreateWireframeObjects(NiNode* pkNode);
    void CreateWireframePointerTables(NiNode* pkNode);

    void Update();
    void UpdateWireSelect(float fTime);
    void SelectModel();

    enum { MAX_WIRE_ABVS = 150 };

    class WireRec 
    {
    public:
        NiNode* pkNode;
        NiNodePtr spWire;

        ~WireRec() { spWire = 0; }
    };
     
    class FlashRec 
    {
    public:
        enum FlashState { OFF, ON_OLD, ON_NEW };
        FlashState m_eState;
        WireRec* m_pkWireRec;
        FlashRec() { }

        FlashRec(WireRec* pkWireRec, FlashState eState)
        { 
            m_eState = eState; 
            m_pkWireRec = pkWireRec;
        }
    };

    class CollisionRecord 
    {
    public:
        NiTMap<NiNode*, FlashRec*>* m_pkFlashMap;
    };

    CollisionRecord m_kCollideRec;

protected:
    unsigned int m_uiNumABVs;
    bool m_bShowWireABVProxies;
    bool m_bShowWireFlashes;
    bool m_bShowWireABVs;
    bool m_bToggleSomething;
    bool m_bToggleShowAnyWireFrames;
    bool m_bToggleWireFlashes;
    bool m_bToggleWireProxies;
    bool m_bToggleWireABVs;

    WireRec* m_pkWireABVs;
    WireRec* m_pkWireProxies;
    WireRec* m_pkWireFlashes;
    WireRec* m_pkWireSelects;

    WireRec* m_pkCurrSelect;

    // Records indexable by node pointer
    NiTMap<NiNode*, FlashRec*>* m_pkFlashMap;

    // this is an array of currently-displayed wireflashes
    WireRec** m_ppkHits;

    unsigned int m_uiHitCount;
    unsigned int m_uiNumModels;
    unsigned int m_uiColliders;
    unsigned int m_uiCurrentModel;
    unsigned int m_uiObjectCount;

    NiNodePtr* m_pspModel;
};

#include "CTWireframe.inl"

#endif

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

// ATLCtrl.h : Declaration of the CATLCtrl

#ifndef __ATLCTRL_H_
#define __ATLCTRL_H_

#include <NiMain.h>
#include "NiRendererCreator.h"

#include "resource.h"       // main symbols
#include <atlctl.h>

/////////////////////////////////////////////////////////////////////////////
// CATLCtrl
class ATL_NO_VTABLE CATLCtrl : 
    public CComObjectRootEx<CComSingleThreadModel>,
    public IDispatchImpl<IATLCtrl, &IID_IATLCtrl, &LIBID_ATLDEMOLib>,
    public CComControl<CATLCtrl>,
    public IPersistStreamInitImpl<CATLCtrl>,
    public IOleControlImpl<CATLCtrl>,
    public IOleObjectImpl<CATLCtrl>,
    public IOleInPlaceActiveObjectImpl<CATLCtrl>,
    public IViewObjectExImpl<CATLCtrl>,
    public IOleInPlaceObjectWindowlessImpl<CATLCtrl>,
    public IPersistStorageImpl<CATLCtrl>,
    public ISpecifyPropertyPagesImpl<CATLCtrl>,
    public IQuickActivateImpl<CATLCtrl>,
    public IDataObjectImpl<CATLCtrl>,
    public IProvideClassInfo2Impl<&CLSID_ATLCtrl, NULL, &LIBID_ATLDEMOLib>,
    public CComCoClass<CATLCtrl, &CLSID_ATLCtrl>
{
public:
    CATLCtrl();
    ~CATLCtrl();

    NiCameraPtr         m_spCamera;
    NiRendererCreator*  m_pRenderCreator;
    NiRendererPtr       m_spRenderer;
    bool                m_bFailed;
    unsigned int        m_uiTimerID;
    ATL_DRAWINFO        m_di;

    bool CreateCamera();
    bool CreateRenderer();

DECLARE_REGISTRY_RESOURCEID(IDR_ATLCTRL)

DECLARE_PROTECT_FINAL_CONSTRUCT()

BEGIN_COM_MAP(CATLCtrl)
    COM_INTERFACE_ENTRY(IATLCtrl)
    COM_INTERFACE_ENTRY(IDispatch)
    COM_INTERFACE_ENTRY(IViewObjectEx)
    COM_INTERFACE_ENTRY(IViewObject2)
    COM_INTERFACE_ENTRY(IViewObject)
    COM_INTERFACE_ENTRY(IOleInPlaceObjectWindowless)
    COM_INTERFACE_ENTRY(IOleInPlaceObject)
    COM_INTERFACE_ENTRY2(IOleWindow, IOleInPlaceObjectWindowless)
    COM_INTERFACE_ENTRY(IOleInPlaceActiveObject)
    COM_INTERFACE_ENTRY(IOleControl)
    COM_INTERFACE_ENTRY(IOleObject)
    COM_INTERFACE_ENTRY(IPersistStreamInit)
    COM_INTERFACE_ENTRY2(IPersist, IPersistStreamInit)
    COM_INTERFACE_ENTRY(ISpecifyPropertyPages)
    COM_INTERFACE_ENTRY(IQuickActivate)
    COM_INTERFACE_ENTRY(IPersistStorage)
    COM_INTERFACE_ENTRY(IDataObject)
    COM_INTERFACE_ENTRY(IProvideClassInfo)
    COM_INTERFACE_ENTRY(IProvideClassInfo2)
END_COM_MAP()

BEGIN_PROP_MAP(CATLCtrl)
    PROP_DATA_ENTRY("_cx", m_sizeExtent.cx, VT_UI4)
    PROP_DATA_ENTRY("_cy", m_sizeExtent.cy, VT_UI4)
    // Example entries
    // PROP_ENTRY("Property Description", dispid, clsid)
    // PROP_PAGE(CLSID_StockColorPage)
END_PROP_MAP()

BEGIN_MSG_MAP(CATLCtrl)
    MESSAGE_HANDLER(WM_SIZE,OnSize);
    CHAIN_MSG_MAP(CComControl<CATLCtrl>)
    DEFAULT_REFLECTION_HANDLER()
    MESSAGE_HANDLER(WM_TIMER, OnTimer)
    MESSAGE_HANDLER(WM_CREATE, OnCreate)
END_MSG_MAP()
// Handler prototypes:
//  LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
//  LRESULT CommandHandler(WORD wNotifyCode, WORD wID, HWND hWndCtl, BOOL& bHandled);
//  LRESULT NotifyHandler(int idCtrl, LPNMHDR pnmh, BOOL& bHandled);



// IViewObjectEx
    DECLARE_VIEW_STATUS(VIEWSTATUS_SOLIDBKGND | VIEWSTATUS_OPAQUE)

// IATLCtrl
public:
    LRESULT OnSize(UINT uMsg,WPARAM wParam, LPARAM lParam, BOOL& bHandled);
    HRESULT OnDraw(ATL_DRAWINFO& di);
    LRESULT OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
    LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
};

#endif //__ATLCTRL_H_

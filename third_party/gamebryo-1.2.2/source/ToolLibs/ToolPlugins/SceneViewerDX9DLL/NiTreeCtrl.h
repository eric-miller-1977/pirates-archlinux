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

#ifndef NITREECTRL_H
#define NITREECTRL_H

#include <windows.h>
#include <commctrl.h>

class NiAVObject;
class NiGeometryData;
class NiObject;

class NiTreeCtrl
{
public:
    NiTreeCtrl(HINSTANCE hInstance, HWND hParentWnd, NiAVObject* pkObject,
        char* pcTitle, int iXPos,  int iYPos, int iWidth, int iHeight);

    ~NiTreeCtrl();

    void OnIdle();

protected:
    void CreateWindows(int iXPos, int iYPos, int iWidth, int iHeight);
    void CreateImageList();
    void CreateTree();
    void CreateTreeRecursive(HTREEITEM hParent, NiAVObject* pkObject);
    void CreateTree(HTREEITEM hParent, NiGeometryData* pkData);
    void AddViewerStrings(NiObject* pkObject, TV_INSERTSTRUCT& tvs);

    void DestroyWindows();
    void DestroyImageList();
    void DestroyTree();

    static LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT uiMsg,
        WPARAM wParam, LPARAM lParam);

    HINSTANCE m_hInstance;
    HWND m_hParentWnd;
    static HWND m_hTreeWnd;
    static HWND m_hTreeView;
    HTREEITEM m_hTreeRoot;
    HIMAGELIST m_hImageList;

    NiAVObject* m_pkObject;
    char* m_pcName;

    enum
    {
        TI_WORLD,
        TI_CAMERA,
        TI_LIGHT,
        TI_NODE,
        TI_GEOMETRY,
        TI_ATTRIBUTE,
        TI_ATTRITEM,
        TI_GEOMETRYDATA,
        TI_NUMIMAGES
    };

    static int ms_aiImageIndex[];
    static int ms_aiImageID[];
    static char ms_acWindowClassName[];
};

#endif // NITREECTRL_H

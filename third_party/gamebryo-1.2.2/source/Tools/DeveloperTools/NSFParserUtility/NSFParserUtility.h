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

// NSFParserUtility.h : main header file for the NSFPARSERUTILITY application
//

#if !defined(AFX_NSFPARSERUTILITY_H__608809BE_D5A1_46D6_B6BB_B85010146D8B__INCLUDED_)
#define AFX_NSFPARSERUTILITY_H__608809BE_D5A1_46D6_B6BB_B85010146D8B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
    #error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// NSFParserUtilityApp:
// See NSFParserUtility.cpp for the implementation of this class
//

class NSFParserUtilityApp : public CWinApp
{
public:
    NSFParserUtilityApp();

// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(NSFParserUtilityApp)
    public:
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    //}}AFX_VIRTUAL

// Implementation

    //{{AFX_MSG(NSFParserUtilityApp)
        // NOTE - the ClassWizard will add and remove member functions here.
        //    DO NOT EDIT what you see in these blocks of generated code !
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NSFPARSERUTILITY_H__608809BE_D5A1_46D6_B6BB_B85010146D8B__INCLUDED_)

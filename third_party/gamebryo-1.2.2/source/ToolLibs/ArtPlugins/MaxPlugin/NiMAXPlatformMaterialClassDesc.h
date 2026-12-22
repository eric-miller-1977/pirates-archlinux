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

#ifndef NIMAXPLATFORMMATERIALCLASSDESC_H
#define NIMAXPLATFORMMATERIALCLASSDESC_H

//---------------------------------------------------------------------------
class NiMAXPlatformMaterialClassDesc : public ClassDesc2 
{
public:
    int             IsPublic();
    void *          Create(BOOL loading);
    const TCHAR *   ClassName();
    SClass_ID       SuperClassID();
    Class_ID        ClassID();
    const TCHAR*    Category();

    const TCHAR*    InternalName();
    HINSTANCE       HInstance();
};

//---------------------------------------------------------------------------
//  Inline include
#include "NiMAXPlatformMaterialClassDesc.inl"
//---------------------------------------------------------------------------
#endif
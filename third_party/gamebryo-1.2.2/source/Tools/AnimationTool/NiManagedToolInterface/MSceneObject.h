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

#pragma once

namespace NiManagedToolInterface
{
    public __gc class MSceneObject
    {
    public:
        MSceneObject(NiAVObject* pkObject);

        // Properties.
        __property String* get_Name();
        __property String* get_RTTIName();

        MSceneObject* GetChildren()[];

        NiAVObject* GetObject();

        static bool IsToolOnlyObject(NiAVObject* pkObject);
        static void SetToolOnlyObject(NiAVObject* pkObject, bool bIsToolOnly);

    protected:
        NiAVObject* m_pkObject;
    };
}

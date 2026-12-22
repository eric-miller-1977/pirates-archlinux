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

// MyiRotData.h

#ifndef MYIROTDATA_H
#define MYIROTDATA_H

#include "MyiObject.h"
#include <NiEulerRotKey.h>
#include <NiBezFloatKey.h>

class MyiRotData : public MyiObject
{
    public:
        MyiRotData(int iComponentID);

        ~MyiRotData();

        NiEulerRotKey* GetRotData();

        bool MakeCurve(int iComponentID, int axis);

    protected:
        void CheckKeys(const char *pName);
        int m_iKeys[3];
        NiFloatKey *m_pNiKeys[3];
        
        NiEulerRotKey *m_pEuler;
};
//---------------------------------------------------------------------------
inline NiEulerRotKey *MyiRotData::GetRotData()
{
    return m_pEuler;
}
//---------------------------------------------------------------------------

#endif
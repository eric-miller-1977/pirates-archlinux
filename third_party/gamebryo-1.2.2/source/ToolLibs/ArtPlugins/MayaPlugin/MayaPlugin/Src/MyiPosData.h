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

#ifndef MYIPOSDATA_H
#define MYIPOSDATA_H

#include <NiPosKey.h>
#include "MyiObject.h"

class MyiPosData : public MyiObject
{
    public:
        void GetPosData(NiPosKey *&pPosKeys, int &iKeys);
        MyiPosData( int iComponentID );

        ~MyiPosData( void );

    protected:
        bool FillNiKeys( int iComponentID );

        int m_iKeys;
        NiPosKey *m_pNiKeys;
};

//---------------------------------------------------------------------------
inline void MyiPosData::GetPosData(NiPosKey *&pPosKeys, int &iKeys)
{
    pPosKeys = m_pNiKeys;
    iKeys = m_iKeys;
}
//---------------------------------------------------------------------------

#endif
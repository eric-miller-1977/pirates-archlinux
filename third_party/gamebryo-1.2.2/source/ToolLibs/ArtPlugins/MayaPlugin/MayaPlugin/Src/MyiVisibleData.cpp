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

// Precompiled Headers
#include "MayaPluginPCH.h"


//---------------------------------------------------------------------------
MyiVisibleData::MyiVisibleData( int iComponentID )
{
    // Get the combined keys
    m_iKeys = gAnimDataGetNumKeyFrames( iComponentID, 9); // 9=>Visible


    if (!FillNiKeys( iComponentID ))
        return;

    m_bFail = false;
}
//---------------------------------------------------------------------------
MyiVisibleData::~MyiVisibleData( void )
{
}
//---------------------------------------------------------------------------
bool MyiVisibleData::FillNiKeys( int iComponentID )
{
    int k;

    m_pNiKeys = new NiStepBoolKey[m_iKeys];
    if (m_pNiKeys == NULL)
        return false;

    for (k = 0; k < m_iKeys; k++)
    {
        float fTime;
        fTime =(float)gAnimDataGetKeyFrameTime(iComponentID,9, k);

        bool bValue = ((float)gAnimDataGetKeyFrameValue(iComponentID,9, k) != 0.0f);

        m_pNiKeys[k].SetTime(fTime);
        m_pNiKeys[k].SetBool(bValue);

        // 0=TranslateX, 1=TranslateY, 2=TranslateZ
        // Times should be the same - but might have to
        // do some preprocessing later - just in case.
        //fTime = gAnimDataGetKeyFrameTime(iShapeID, 0, k); 
        //fValue[0] = (float)gAnimDataGetKeyFrameValue( iShapeID, 0, k);
        //fValue[1] = (float)gAnimDataGetKeyFrameValue( iShapeID, 1, k);
        //fValue[2] = (float)gAnimDataGetKeyFrameValue( iShapeID, 2, k);


        //m_ppNiKeys[k] = new NiLinPosKey( fTime,
        //                               NiPoint3(fValue[0], fValue[1], fValue[2]));

    }

    return true;
}
//---------------------------------------------------------------------------

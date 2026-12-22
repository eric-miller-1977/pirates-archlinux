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

#ifndef MYICAMERA_H
#define MYICAMERA_H

#include <NiSmartPointer.h>
#include <windows.h>

// define vitural letter keys that we'll use
#define VK_I    0x0049
#define VK_J    0x004A
#define VK_K    0x004B
#define VK_M    0x004D
#define VK_O    0x004F
#define VK_P    0x0050

NiSmartPointer(NiCamera);

class MyiCamera
{
    public:
        MyiCamera();
        MyiCamera(int iCameraID);
        MyiCamera::MyiCamera(NiCameraPtr pNiCamera);
        ~MyiCamera();
        NiCamera *GetCamera();
        
        int m_iCameraID;

    protected:

        void SetTransformation();
        void SetProjection();

        NiCameraPtr m_spCamera;
};
//---------------------------------------------------------------------------
inline NiCamera *MyiCamera::GetCamera()
{
    return m_spCamera;
}
//---------------------------------------------------------------------------

#endif // MYICAMERA_H

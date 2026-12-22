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

#ifndef NIMAXCAMERACONVERTER_H
#define NIMAXCAMERACONVERTER_H

#include "NiMAX.h"
#include "NiMAXConverter.h"

//---------------------------------------------------------------------------

class NiMAXCameraConverter
{
public:

    NiMAXCameraConverter(TimeValue animStart, TimeValue animEnd);
    ~NiMAXCameraConverter() {};

    // the CameraInfo is a struct MI uses to keep
    // track of a scene graph's cameras. It has
    // NiCamera (pCam), the NiNode used to move
    // the camera around (pCamNode) and whether
    // the hither & yon fields are fix or can
    // vary (bCameraFixed)
    class CameraInfo
    {
    public:
        CameraInfo();
        ~CameraInfo();

        NiCameraPtr spCam;
        NiNodePtr   spCamNode;
        bool      bCameraFixed;
        bool      bIsCurrent;
    };

    int Convert(Interface *pIntf,
                INode *pNode,
                Object *pObj, 
                NiNode *pCurNode, 
                TimeValue animStart);
    static int ConvertDefaultCamera(Interface* pIntf, NiNode* pRoot, 
                                    CameraInfo* pResult, float fAnimStart,
                                    NiPoint3& offset);

    static void SetConvertCameras(bool bConvertCameras)
                    { m_bConvertCameras = bConvertCameras; }
    static bool GetConvertCameras() { return m_bConvertCameras; }

    static NiTPointerList<CameraInfo *> &GetCamList() { return m_camList; }

    static void Init();
    static void Shutdown();

private:
    TimeValue m_animStart, m_animEnd;

    static bool m_bConvertCameras;
    static NiTPointerList<CameraInfo *> m_camList;

    static void *m_pUserData;

};
//---------------------------------------------------------------------------


#endif

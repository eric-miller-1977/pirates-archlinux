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

#include <NiObject.h>

NiSmartPointer(NiPS2GeometryStreamer);

class NiPS2GeometryStreamer : public NiObject
{
    NiDeclareRTTI;

public:
    static NiObject* CreateObject();
    virtual void LoadBinary(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);

    // *** begin NDL internal use only ***
    static void _SDMInit();
    static void _SDMShutdown();
    // *** end NDL internal use only ***

protected:
    NiPS2GeometryStreamer();
    static NiPS2GeometryStreamerPtr ms_spLoader;
};
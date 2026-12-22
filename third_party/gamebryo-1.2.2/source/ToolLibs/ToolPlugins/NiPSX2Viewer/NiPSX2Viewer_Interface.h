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
//---------------------------------------------------------------------------
#ifndef NIPSX2VIEWER_INTERFACE_H
#define NIPSX2VIEWER_INTERFACE_H

int NiPS2TMViewer_Run(const char* pcTargetName,
    const char* pcViewerDLLPath, int argc, const char** argv);

const char* NiPS2TMViewer_PickTarget();
int NiPS2TMViewer_Shutdown();

#endif  // NIPSX2VIEWER_INTERFACE_H

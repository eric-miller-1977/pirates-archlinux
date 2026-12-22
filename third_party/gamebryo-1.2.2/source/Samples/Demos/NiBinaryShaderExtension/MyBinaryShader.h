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

#ifndef MYBINARYSHADER_H
#define MYBINARYSHADER_H

#if defined(WIN32) && !defined(_XBOX)
    #include <NiDirectXVersion.h>
#endif  //#if defined(WIN32) && !defined(_XBOX)
#include <NiBinaryShader.h>

class MyBinaryShader : public NiBinaryShader
{
    NiDeclareRTTI;
public:
    MyBinaryShader();
    virtual ~MyBinaryShader();

    // The D3DShaderInterface functions
    virtual bool Initialize(NiD3DRenderer* pkRenderer);

    // *** begin NDL internal use only
    // *** end NDL internal use only

protected:
};

#include "MyBinaryShader.inl"

#endif  //MYBINARYSHADER_H

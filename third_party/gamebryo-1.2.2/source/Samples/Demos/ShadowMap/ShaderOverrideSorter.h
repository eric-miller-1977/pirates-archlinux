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

#ifndef SHADEROVERRIDESORTER_H
#define SHADEROVERRIDESORTER_H

#include <NiAccumulator.h>
#include <NiShader.h>

class ShaderOverrideSorter : public NiAccumulator
{
    NiDeclareRTTI;
    NiDeclareAbstractClone(ShaderOverrideSorter);
    NiDeclareAbstractStream;

public:
    ShaderOverrideSorter();
    virtual ~ShaderOverrideSorter() { /**/ }

    // *** begin NDL internal use only ***

    virtual bool RegisterObject(NiGeometry* pkObject);

    void SetShader(NiShader* pkShader);
    void SetSkinnedShader(NiShader* pkShader);

    // *** end NDL internal use only ***

protected:
    NiShaderPtr m_spOverrideShader;
    NiShaderPtr m_spOverrideSkinnedShader;
};

typedef NiPointer<ShaderOverrideSorter> ShaderOverrideSorterPtr;

#endif //SHADEROVERRIDESORTER_H


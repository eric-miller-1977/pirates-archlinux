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

#ifndef NIPS2ADREGISTER_H
#define NIPS2ADREGISTER_H

#include <eetypes.h>

class NiPS2ADRegister
{
public:
    NiPS2ADRegister(unsigned long ulVal, unsigned long ulAddr);
    operator u_long128() const;

protected:
    u_long128 m_uqData;
};

#include "NiPS2ADRegister.inl"

#endif // NIPS2ADREGISTER_H

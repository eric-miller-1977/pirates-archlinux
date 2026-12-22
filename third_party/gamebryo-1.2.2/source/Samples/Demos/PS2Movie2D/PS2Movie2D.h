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

#ifndef PS2MOVIE_H
#define PS2MOVIE_H

#include "NiApplication.h"
#include "IPUMovie.h"

class PS2Movie : public NiApplication
{
public:
    PS2Movie();

    virtual void OnIdle();
    virtual void Terminate();

protected:
    virtual bool CreateScene();

    IPUMovie m_kMovie;
    NiBltSourcePtr m_spBlt;
    unsigned int m_uiX, m_uiY;
    NiPS2VramTxfr* m_pkTxfr;
};

#endif // PS2MOVIE_H

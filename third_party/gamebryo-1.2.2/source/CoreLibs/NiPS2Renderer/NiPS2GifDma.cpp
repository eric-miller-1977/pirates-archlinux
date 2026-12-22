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

#include "NiPS2GifDma.h"
#include "NiPS2GifTag.h"
#include <eestruct.h>

void NiPS2GifDma::EndTransfer()
{
    OpenTag(2);
    AddQuad(NiPS2GifTag(1, 1, SCE_GIF_PACKED, 1, SCE_GIF_PACKED_AD));
    AddADQuad(0, SCE_GS_TEXFLUSH);
    CloseEndTag();
}

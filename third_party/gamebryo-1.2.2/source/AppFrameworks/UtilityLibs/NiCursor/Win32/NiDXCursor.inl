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
// NiDXCursor inline functions
//---------------------------------------------------------------------------
inline NiDXCursor::NiDXCursor(NiRenderer* pkRenderer) :
    NiCursor(pkRenderer), 
    m_pkD3DSurface(0)
{
    assert(m_spRenderer);

    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)pkRenderer;
    m_pkD3DDevice = pkD3DRenderer->GetD3DDevice();
    D3D_POINTER_REFERENCE(m_pkD3DDevice);
}
//---------------------------------------------------------------------------

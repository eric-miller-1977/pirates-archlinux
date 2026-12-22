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

#include <NiAlphaProperty.h>
#include <NiCamera.h>
#include <NiGeometry.h>
#include <NiPropertyState.h>

//---------------------------------------------------------------------------
inline NiFastAlphaAccumulator::NiFastAlphaAccumulator()
{
    /* */
}
//---------------------------------------------------------------------------
inline NiFastAlphaAccumulator::~NiFastAlphaAccumulator()
{
    /* */
}
//---------------------------------------------------------------------------
inline void NiFastAlphaAccumulator::FinishAccumulating()
{
    if (!m_pkCamera)
        return;

    while (m_kItems.GetSize())
    {
        NiGeometry* pkGeom = m_kItems.RemoveHead();
        assert(pkGeom);
        pkGeom->RenderImmediate(NiRenderer::GetRenderer());
    }

    while (m_kNoTestItems.GetSize())
    {
        NiGeometry* pkGeom = m_kNoTestItems.RemoveHead();
        assert(pkGeom);
        pkGeom->RenderImmediate(NiRenderer::GetRenderer());
    }

    NiAccumulator::FinishAccumulating();
}
//---------------------------------------------------------------------------
inline bool NiFastAlphaAccumulator::RegisterObject(NiGeometry* pkObject)
{
    assert(m_pkCamera);
    assert(pkObject);

    const NiAlphaProperty* pkAlpha = pkObject->GetPropertyState()->GetAlpha();

    // If alpha blended, then add to the list - otherwise,
    // draw immediately
    if (pkAlpha->GetAlphaBlending() && (pkAlpha->GetTestRef() != 255))
    {
        if (pkAlpha->GetAlphaTesting())
            m_kItems.AddTail(pkObject);
        else
            m_kNoTestItems.AddTail(pkObject);

        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------


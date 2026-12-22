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

#include "NiTriBasedGeomColorizer.h"

//---------------------------------------------------------------------------
NiTriBasedGeomColorizer::NiTriBasedGeomColorizer(
    NiTriBasedGeomConnectivity* pkConn)
: m_kTrav(pkConn)
{
    m_bReverse = false;
}
//---------------------------------------------------------------------------
NiTriBasedGeomColorizer::~NiTriBasedGeomColorizer()
{
    /* */
}
//---------------------------------------------------------------------------
void NiTriBasedGeomColorizer::Update(float fStep)
{
    const float fHalfStep = fStep * 0.5f;

    const NiConnectivityTraversal::FrontierVert* pkFrontier 
        = m_kTrav.GetFrontier();

    // Complete all Frontier vertices
    if (pkFrontier)
    {
        if (m_bReverse)
        {
            if (pkFrontier->m_pkVert->m_pkData->GetColors()[
                pkFrontier->m_pkVert->m_usIndex].a < (1.0f - fHalfStep))        
            {
                const NiConnectivityTraversal::FrontierVert* pkVert 
                    = pkFrontier;
                while (pkVert)
                {
                    pkVert->m_pkVert->m_pkData->GetColors()[
                        pkVert->m_pkVert->m_usIndex] 
                        += NiColorA(0.0f, 0.0f, 0.0f, fStep);
         
                    pkVert->m_pkVert->m_pkData->MarkAsChanged(
                        NiGeometryData::COLOR_MASK);
         
                    pkVert = pkVert->m_pkNext;
                }

    
                return;
            }
        }
        else
        {
            if (pkFrontier->m_pkVert->m_pkData->GetColors()[
                pkFrontier->m_pkVert->m_usIndex].a > fHalfStep)        
            {
                const NiConnectivityTraversal::FrontierVert* pkVert 
                    = pkFrontier;
                while (pkVert)
                {
                    pkVert->m_pkVert->m_pkData->GetColors()[
                        pkVert->m_pkVert->m_usIndex] 
                        -= NiColorA(0.0f, 0.0f, 0.0f, fStep);
         
                    pkVert->m_pkVert->m_pkData->MarkAsChanged(
                        NiGeometryData::COLOR_MASK);
         
                    pkVert = pkVert->m_pkNext;
                }
    
                return;
            }
        }
    }

    m_kTrav.AdvanceFrontier();
}
//---------------------------------------------------------------------------

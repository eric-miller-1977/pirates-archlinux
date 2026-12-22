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

#include "NiStripifyVertex.h"
#include "NiStripifyEdge.h"

//---------------------------------------------------------------------------
// return edge originating at this and terminating at usVert, if one exists.
NiStripifyEdge* NiStripifyVertex::GetEdge(unsigned short usVert)
{
    unsigned int i;

    for (i = 0; i < m_kEdges.GetSize(); i++)
    {
        NiStripifyEdge* pkEdge = m_kEdges.GetAt(i);

        assert(pkEdge->GetVert(0) == m_usVert);

        if (pkEdge->GetVert(1) == usVert)
        {
            return pkEdge;
        }
    }

    return NULL;
}


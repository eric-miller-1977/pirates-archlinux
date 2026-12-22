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

#include "NiTriBasedGeomConnectivity.h"

#include <NiTriBasedGeom.h>

//---------------------------------------------------------------------------
NiTriBasedGeomConnectivity::NiTriBasedGeomConnectivity(
    NiTriBasedGeom** ppkGeom, unsigned int uiGeomCount)
{
    unsigned int i, j;

    m_uiGeomCount = uiGeomCount;
    m_ppkGeoms = new NiTriBasedGeomData*[m_uiGeomCount];
    m_pusGeomBaseVert = new unsigned short[m_uiGeomCount];

    m_uiTotalVerts = 0;
    unsigned int uiTotalTris = 0;

    for (i = 0; i < m_uiGeomCount; i++)
    {
        m_ppkGeoms[i] 
            = (NiTriBasedGeomData*)(ppkGeom[i]->GetModelData());

        m_pusGeomBaseVert[i] = m_uiTotalVerts;

        m_uiTotalVerts += m_ppkGeoms[i]->GetVertexCount();
        uiTotalTris += m_ppkGeoms[i]->GetTriangleCount();
    }

    // Generate the list of nearby vertices from different shapes


    // need to generate a list of incident vertices


    m_pkVertexAdj = new AdjacencyHeader[m_uiTotalVerts];
    memset(m_pkVertexAdj, 0, m_uiTotalVerts * sizeof(AdjacencyHeader));

    // Count the max storage required for each list - this may be off
    // by 2x if the object is manifold, as each shared edge will be
    // counted the number of times there is a triangle on the edge
    unsigned int uiTotalLength = 0;

    for (i = 0; i < m_uiGeomCount; i++)
    {
        NiTriBasedGeomData* pkData = m_ppkGeoms[i];
        const unsigned int uiTris = pkData->GetTriangleCount();
        const unsigned int uiBaseGeomOffset = m_pusGeomBaseVert[i];

        for (j = 0; j < uiTris; j++)
        {
            unsigned short usV0, usV1, usV2;
            pkData->GetTriangleIndices(j, usV0, usV1, usV2);

            m_pkVertexAdj[uiBaseGeomOffset + usV0].m_uiAdjCount += 2;
            m_pkVertexAdj[uiBaseGeomOffset + usV1].m_uiAdjCount += 2;
            m_pkVertexAdj[uiBaseGeomOffset + usV2].m_uiAdjCount += 2;

            uiTotalLength += 6;
        }
    }

    // avoid allocating a whole lot of small arrays by allocating a single
    // array for the entire set.  This means that in the destructor, we must
    // delete only the first array element
    m_ppkAdjArray = new AdjacencyHeader*[uiTotalLength];
    unsigned int uiAdjOffset = 0;
    for (j = 0; j < m_uiGeomCount; j++)
    {
        NiTriBasedGeomData* pkData = m_ppkGeoms[j];
        const unsigned int uiVerts = pkData->GetVertexCount();
        const unsigned int uiBaseGeomOffset = m_pusGeomBaseVert[j];

        for (i = 0; i < uiVerts; i++)
        {
            // allocate the arrays
            AdjacencyHeader& kHeader = m_pkVertexAdj[uiBaseGeomOffset + i];
            kHeader.m_ppkAdjArray = m_ppkAdjArray + uiAdjOffset;
            uiAdjOffset += kHeader.m_uiAdjCount;

            // clear the count, as the code below will update it as it adds the
            // actual data to the lists
            kHeader.m_uiAdjCount = 0;

            kHeader.m_usIndex = i;
            kHeader.m_pkData = pkData;
            kHeader.m_uiArrayIndex = uiBaseGeomOffset + i;

            kHeader.m_pkEquivNext = &kHeader;
        }
    }

    // This case handles the intra-shape connectivity.  It does not handle
    // the inter-shape connectivites (which are comparatively rare)
    for (i = 0; i < m_uiGeomCount; i++)
    {
        NiTriBasedGeomData* pkData = m_ppkGeoms[i];
        const unsigned int uiTris = pkData->GetTriangleCount();

        for (j = 0; j < uiTris; j++)
        {
            unsigned short usV0, usV1, usV2;
            pkData->GetTriangleIndices(j, usV0, usV1, usV2);
        
            if (usV0 != usV1 && usV1 != usV2 && usV0 != usV2)
            {
                AddVertexAdjacency(usV0, i, usV1, i);
                AddVertexAdjacency(usV0, i, usV2, i);

                AddVertexAdjacency(usV1, i, usV0, i);
                AddVertexAdjacency(usV1, i, usV2, i);

                AddVertexAdjacency(usV2, i, usV0, i);
                AddVertexAdjacency(usV2, i, usV1, i);
            }
        }
    }

    // Now, create the equivalence classes between vertices
    FindEqualVertices();

    // The connectivity array is now set
}
//---------------------------------------------------------------------------
NiTriBasedGeomConnectivity::~NiTriBasedGeomConnectivity()
{
    delete[] m_ppkGeoms;
    delete[] m_pusGeomBaseVert;

    delete[] m_pkVertexAdj;
    delete[] m_ppkAdjArray;
}
//---------------------------------------------------------------------------
void NiTriBasedGeomConnectivity::AddVertexAdjacency(unsigned short usSrcVert, 
    unsigned int uiSrcGeom, unsigned short usDestVert, 
    unsigned int uiDestGeom)

{
    // search for the new dest vertex in the source vert's array
    unsigned int uiArrayIndex = usSrcVert + m_pusGeomBaseVert[uiSrcGeom];
    AdjacencyHeader& kHeader = m_pkVertexAdj[uiArrayIndex];
    NiTriBasedGeomData* pkDestGeom = m_ppkGeoms[uiDestGeom];
    const unsigned int uiArrayCount = kHeader.m_uiAdjCount;
    AdjacencyHeader** pkArray = kHeader.m_ppkAdjArray;
    unsigned short i;
    for (i = 0; i < uiArrayCount; i++)
    {
        // found the vertex - skip out
        if (((*pkArray)->m_pkData == pkDestGeom) 
            && ((*pkArray)->m_usIndex == usDestVert))
        {
            return;
        }

        pkArray++;
    }
    
    // not found - add vertex
    (*pkArray) = m_pkVertexAdj + usDestVert + m_pusGeomBaseVert[uiDestGeom];
    kHeader.m_uiAdjCount++;
}
//---------------------------------------------------------------------------
bool NiTriBasedGeomConnectivity::FindSharedVertices(unsigned int uiGeom1,
    unsigned int uiGeom2, unsigned short& usMatch1, unsigned short& usMatch2)
{
    const float fMaxDist = 10.0f;

    float fMinDist = fMaxDist;

    unsigned short us1, us2;
    bool bFound = false;

    const unsigned short usVertCount1 = m_ppkGeoms[uiGeom1]->GetVertexCount();
    const unsigned short usVertCount2 = m_ppkGeoms[uiGeom2]->GetVertexCount();
    const NiPoint3* pkV1 = m_ppkGeoms[uiGeom1]->GetVertices();
    const NiPoint3* pkV2 = m_ppkGeoms[uiGeom2]->GetVertices();
    for (us1 = 0; us1 < usVertCount1; us1++)
    {
        for (us2 = us1 + 1; us2 < usVertCount2; us2++)
        {
            float fDist = (pkV1[us1] - pkV2[us2]).SqrLength();
            if ((fMaxDist > fDist) && (fMinDist > fDist))
            {
                bFound = true;
                usMatch1 = us1;
                usMatch2 = us2;
            }
        }
    }

    return bFound;
}
//---------------------------------------------------------------------------
void NiTriBasedGeomConnectivity::FindEqualVertices()
{
    unsigned short us1, us2;

    for (us1 = 0; us1 < m_uiTotalVerts; us1++)
    {
        // find all of the vertices that are equivalent to us1
        AdjacencyHeader& kVert1 = m_pkVertexAdj[us1];
        const NiPoint3& kV1 = kVert1.m_pkData->GetVertices()
            [kVert1.m_usIndex];

        // Only check pairs that have not yet been checked
        for (us2 = us1 + 1; us2 < m_uiTotalVerts; us2++)
        {
            AdjacencyHeader& kVert2 = m_pkVertexAdj[us2];
            const NiPoint3& kV2 = kVert2.m_pkData->GetVertices()
                [kVert2.m_usIndex];

//            float fDist = (pkV[us1] - pkV[us2]).SqrLength();
//            if (fDist < fMinDist)
            if (kV1 == kV2)
            {
                // Link the two lists
                AdjacencyHeader* pkTemp = kVert1.m_pkEquivNext;
                kVert1.m_pkEquivNext = kVert2.m_pkEquivNext;
                kVert2.m_pkEquivNext = pkTemp;
            }
        }
    }   
}
//---------------------------------------------------------------------------

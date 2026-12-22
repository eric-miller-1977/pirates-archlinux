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
#include "NiTangentSpaceExtraData.h"


//---------------------------------------------------------------------------
NiTangentSpaceExtraData::NiTangentSpaceExtraData()
{
    m_pkPPL_TangentSpace = NULL;
}

//---------------------------------------------------------------------------
NiTangentSpaceExtraData::~NiTangentSpaceExtraData()
{
    delete m_pkPPL_TangentSpace;
    m_pkPPL_TangentSpace = NULL;
}

//---------------------------------------------------------------------------
NiTangentSpaceExtraData* NiTangentSpaceExtraData::Create(NiTriShape* pkTriShape)
{
    unsigned int uiDataStreamCount = 3;
    NiTangentSpaceExtraData* pkRED = new NiTangentSpaceExtraData();
    if (pkRED)
    {
        pkRED->m_uiDataStreamCount = uiDataStreamCount;
        pkRED->m_pkDataStreamEntries = 
            new NiREDDataStream[uiDataStreamCount];
        if (pkRED->m_pkDataStreamEntries == 0)
        {
            delete pkRED;
            pkRED = 0;
        }
    }

    CreateTangentSpace(pkTriShape, &pkRED->m_pkPPL_TangentSpace);

    unsigned int uiVertCount = pkTriShape->GetVertexCount();

    //  Set the Tangent vector extra data entry
    pkRED->SetDataStream(0, 
        (unsigned char*)&(pkRED->m_pkPPL_TangentSpace[0].m_kTangent), 
        RED_NITYPE_FLOAT3, uiVertCount, 
        sizeof(NiPoint3), sizeof(TangentSpace));
    //  Set the Binormal vector extra data entry
    pkRED->SetDataStream(1, 
        (unsigned char*)&(pkRED->m_pkPPL_TangentSpace[0].m_kBinormal), 
        RED_NITYPE_FLOAT3, uiVertCount, 
        sizeof(NiPoint3), sizeof(TangentSpace));
    //  Set the Normal vector extra data entry
    pkRED->SetDataStream(2, 
        (unsigned char*)&(pkRED->m_pkPPL_TangentSpace[0].m_kNormal), 
        RED_NITYPE_FLOAT3, uiVertCount, 
        sizeof(NiPoint3), sizeof(TangentSpace));

    return pkRED;
}

//---------------------------------------------------------------------------

void NiTangentSpaceExtraData::CreateTangentSpace(NiTriShape* pTriShape,
    NiTangentSpaceExtraData::TangentSpace** ppkTangentSpace)
{

    unsigned int uiNumVertices = pTriShape->GetVertexCount();
    unsigned int uiNumIndices  = pTriShape->GetTriListLength();//pTriShape->GetActiveTriangleCount();

    NiPoint3* pkVertices = pTriShape->GetVertices();
    NiPoint3* pkNormals = pTriShape->GetNormals();
    NiPoint2* pkTextures = pTriShape->GetTextures();

    unsigned short* pusIndices = pTriShape->GetTriList();
    
    *ppkTangentSpace = CreateBasisMatrices(uiNumVertices, pkVertices, 
        pkNormals, pkTextures, uiNumIndices, pusIndices);
}
//---------------------------------------------------------------------------
NiTangentSpaceExtraData::TangentSpace* 
NiTangentSpaceExtraData::CreateBasisMatrices(
    unsigned int uiNumVertices, NiPoint3* pkVertices, NiPoint3* pkNormals, 
    NiPoint2* pkTextures, unsigned int uiNumIndices, 
    unsigned short* pusIndices)
{
    assert(pkVertices);
    assert(pkNormals);
    assert(pkTextures);
    assert(pusIndices);

    unsigned short usI, usJ;

    //  Allocate the tangent space data...
   TangentSpace* pkTangentSpace = new TangentSpace[uiNumVertices];
    assert(pkTangentSpace);

    // Clear out the tangent space area
    ZeroMemory(pkTangentSpace, 
        uiNumVertices * sizeof(TangentSpace));

    NiPoint3* v0;
    NiPoint3* v1;
    NiPoint3* v2;
    NiPoint3* n0;
    NiPoint3* n1;
    NiPoint3* n2;
    NiPoint2* uv0;
    NiPoint2* uv1;
    NiPoint2* uv2;

    // Loop through all triangles, accumulating du and dv offsets to build
    // basis vectors
    for (usI = 0; usI < uiNumIndices; usI += 3)
    {       
        unsigned short i0 = pusIndices[usI + 0];
        unsigned short i1 = pusIndices[usI + 1];
        unsigned short i2 = pusIndices[usI + 2];

        if (i0 < uiNumVertices && i1 < uiNumVertices  && i2 < uiNumVertices)
        { 
            v0 = &(pkVertices[i0]);
            n0 = &(pkNormals[i0]);
            uv0 = &(pkTextures[i0]);

            v1 = &(pkVertices[i1]);
            n1 = &(pkNormals[i1]);
            uv1 = &(pkTextures[i1]);
            
            v2 = &(pkVertices[i2]);
            n2 = &(pkNormals[i2]);
            uv2 = &(pkTextures[i2]);

            NiPoint3 du, dv;
            NiPoint3 cp;

            // Skip degnerate triangles
            if (fabs(v0->x - v1->x) < 1e-6 && 
                fabs(v0->y - v1->y) < 1e-6 && 
                fabs(v0->z - v1->z) < 1e-6)
            {
                continue;
            }
            if (fabs(v1->x - v2->x) < 1e-6 && 
                fabs(v1->y - v2->y) < 1e-6 && 
                fabs(v1->z - v2->z) < 1e-6)
            {
                continue;
            }
            if (fabs(v2->x - v0->x) < 1e-6 && 
                fabs(v2->y - v0->y) < 1e-6 && 
                fabs(v2->z - v0->z) < 1e-6)
            {
                continue;
            }

            NiPoint3 edge01;
            NiPoint3 edge02;

            edge01 = NiPoint3(v1->x - v0->x, uv1->x - uv0->x, uv1->y - uv0->y);
            edge02 = NiPoint3(v2->x - v0->x, uv2->x - uv0->x, uv2->y - uv0->y);
            cp = edge01.Cross(edge02);
            if (fabs(cp.x) > 1e-8)
            {
                du.x = -cp.y / cp.x;        
                dv.x = -cp.z / cp.x;
            }

            edge01 = NiPoint3(v1->y - v0->y, uv1->x - uv0->x, uv1->y - uv0->y);
            edge02 = NiPoint3(v2->y - v0->y, uv2->x - uv0->x, uv2->y - uv0->y);
            cp = edge01.Cross(edge02);
            if (fabs(cp.x) > 1e-8)
            {
                du.y = -cp.y / cp.x;
                dv.y = -cp.z / cp.x;
            }

            edge01 = NiPoint3(v1->z - v0->z, uv1->x - uv0->x, uv1->y - uv0->y);
            edge02 = NiPoint3(v2->z - v0->z, uv2->x - uv0->x, uv2->y - uv0->y);
            cp = edge01.Cross(edge02);
            if (fabs(cp.x) > 1e-8)
            {
                du.z = -cp.y / cp.x;
                dv.z = -cp.z / cp.x;
            }

            pkTangentSpace[i0].m_kTangent += du;
            pkTangentSpace[i1].m_kTangent += du;
            pkTangentSpace[i2].m_kTangent += du;

            pkTangentSpace[i0].m_kNormal  += dv;
            pkTangentSpace[i1].m_kNormal  += dv;
            pkTangentSpace[i2].m_kNormal  += dv;
        }
    }

    for (usI = 0; usI < uiNumVertices; usI++)
    {
        // vBinormal = vTangent x vNormal
        pkTangentSpace[usI].m_kTangent.Unitize();
        pkTangentSpace[usI].m_kNormal.Unitize();

        pkTangentSpace[usI].m_kBinormal = pkTangentSpace[usI].m_kTangent.Cross(
            pkTangentSpace[usI].m_kNormal);

        // Get the vertex normal (make sure it's normalized)
        NiPoint3 kNormal = pkNormals[usI];
        kNormal.Unitize();

        // Make sure the basis vector and normal point in the same direction
        if (pkTangentSpace[usI].m_kBinormal.Dot(kNormal) < 0.0f)
        {
            pkTangentSpace[usI].m_kBinormal = 
                -pkTangentSpace[usI].m_kBinormal;
        }
    }

    // Find duplicate vertices in the mesh, and average their tangent spaces
    // together. This is necessary to avoid discontinuities at the seams.
    NiPoint3 vT;
    NiPoint3 vB;
    NiPoint3 vN;
    NiPoint3 kDiff;
    float dist;

    for (usI = 0; usI < uiNumVertices; usI++)
    {
        vT = pkTangentSpace[usI].m_kTangent;
        vB = pkTangentSpace[usI].m_kBinormal;
        vN = pkTangentSpace[usI].m_kNormal;

        for (usJ = usI + 1; usJ < uiNumVertices; usJ++)
        {
            kDiff = pkVertices[usI] - pkVertices[usJ];
            dist = kDiff.SqrLength();

            if (dist < 1.0e-8f)
            {
                vT += pkTangentSpace[usJ].m_kTangent;
                vB += pkTangentSpace[usJ].m_kBinormal;
                vN += pkTangentSpace[usJ].m_kNormal;
            }
        }

        // Normalize the vectors of the basis matrix
        vT.Unitize();
        vB.Unitize();
        vN.Unitize();

        for (usJ = usI; usJ < uiNumVertices; usJ++)
        {
            kDiff = pkVertices[usI] - pkVertices[usJ];
            dist = kDiff.SqrLength();

            if (dist < 1.0e-8f)
            {
                pkTangentSpace[usJ].m_kTangent = vT;
                pkTangentSpace[usJ].m_kBinormal = vB;
                pkTangentSpace[usJ].m_kNormal = vN;
            }
        }
    }

    return pkTangentSpace;
}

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

#ifndef NITRIBASEDGEOMCONNECTIVITY
#define NITRIBASEDGEOMCONNECTIVITY

class NiTriBasedGeom;
class NiTriBasedGeomData;

class NiTriBasedGeomConnectivity
{
public:
    NiTriBasedGeomConnectivity(NiTriBasedGeom** ppkGeom, unsigned int uiGeomCount);
    ~NiTriBasedGeomConnectivity();

    class AdjacencyHeader
    {
    public:
        unsigned int m_uiArrayIndex;
        unsigned short m_usIndex;
        NiTriBasedGeomData* m_pkData;
        unsigned int m_uiAdjCount;
        AdjacencyHeader** m_ppkAdjArray;

        AdjacencyHeader* m_pkEquivNext;
    };

    const AdjacencyHeader& GetAdjacentVerts(unsigned int uiVert)
    {
        return m_pkVertexAdj[uiVert];
    }

    NiTriBasedGeomData* GetGeom(unsigned int uiIndex) 
    { return m_ppkGeoms[uiIndex]; }
    
    unsigned int GetGeomCount() { return m_uiGeomCount; }

    unsigned short GetGeomBaseVertIndex(unsigned int uiIndex) 
    { return m_pusGeomBaseVert[uiIndex]; }
    
    unsigned int GetTotalVertexCount() { return m_uiTotalVerts; }

protected:
    void AddVertexAdjacency(unsigned short usSrcVert, unsigned int uiSrcGeom,
        unsigned short usDestVert, unsigned int uiDestGeom);
    bool FindSharedVertices(unsigned int uiGeom1, unsigned int uiGeom2, 
        unsigned short& usMatch1, unsigned short& usMatch2);
    void FindEqualVertices();

    unsigned int m_uiGeomCount;
    NiTriBasedGeomData** m_ppkGeoms;
    unsigned short* m_pusGeomBaseVert;

    AdjacencyHeader* m_pkVertexAdj;
    AdjacencyHeader** m_ppkAdjArray;

    unsigned int m_uiTotalVerts;
};

#endif

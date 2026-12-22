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

#include "NiSkinParticleLinkup.h"

#include <NiTriShape.h>
#include <NiTriStrips.h>

//---------------------------------------------------------------------------
NiSkinParticleLinkup::NiSkinParticleLinkup(NiTriBasedGeom** ppkGeoms,
    unsigned int uiGeomCount)
{
    m_iPhase = 0;

    m_uiGeomCount = uiGeomCount;

    m_ppkOrigObjs = new NiTriBasedGeom*[m_uiGeomCount];
    m_pspSkinObjs = new NiTriBasedGeomPtr[m_uiGeomCount];
    m_ppkGeoms = new NiTriBasedGeomData*[m_uiGeomCount];
    m_ppkSkins = new NiSkinInstance*[m_uiGeomCount];

    unsigned int uiTotalVerts = 0;

    unsigned int i;
    for (i = 0; i < m_uiGeomCount; i++)
    {
        m_ppkOrigObjs[i] = ppkGeoms[i];
        m_pspSkinObjs[i] = (NiTriBasedGeom*)m_ppkOrigObjs[i]->Clone();
        m_ppkSkins[i] = m_ppkOrigObjs[i]->GetSkinInstance();

        // Remove skin instance from original; they will get the result of
        // Deform call rather than getting skinned by the renderer.
        ppkGeoms[i]->SetSkinInstance(NULL);

        // Create a new copy of the model data for the array of geometry
        // that will get skinned
        m_ppkGeoms[i] = CreateNewModelData(ppkGeoms[i]->GetModelData());
        m_pspSkinObjs[i]->SetModelData(m_ppkGeoms[i]);

        if (m_ppkSkins[i])
            uiTotalVerts += m_ppkGeoms[i]->GetVertexCount();
    }

    m_pkVerts = new NiPoint3[uiTotalVerts];

    NiPoint3* pkVerts = new NiPoint3[uiTotalVerts];
    m_spPoints = new NiParticles(uiTotalVerts, pkVerts, NULL, NULL);

    NiBound kBound;
    kBound.SetCenter(NiPoint3::ZERO);
    kBound.SetRadius(100.0f);
    m_spPoints->SetModelBound(kBound);

    Update(0.0f, true, true);

    memcpy(m_spPoints->GetVertices(), m_pkVerts, 
        uiTotalVerts * sizeof(NiPoint3));
}
//---------------------------------------------------------------------------
NiSkinParticleLinkup::~NiSkinParticleLinkup()
{
    m_spPoints = 0;

    delete[] m_ppkOrigObjs;
    delete[] m_pspSkinObjs;
    delete[] m_ppkGeoms;
    delete[] m_ppkSkins;
    delete[] m_pkVerts;
}
//---------------------------------------------------------------------------
void NiSkinParticleLinkup::Update(float fTime, float fDeltaTime, 
    bool bLinkParticles, bool bFull)
{
    NiPoint3* pkSrcPoints = m_pkVerts;

    unsigned int i;
    for (i = 0; i < m_uiGeomCount; i++)
    {
        if (!m_ppkSkins[i])
            continue;

        NiTriBasedGeomData* pkGeom = m_ppkGeoms[i];
        NiSkinInstance* pkSkin = m_ppkSkins[i];

        const unsigned int uiVertexCount = pkGeom->GetVertexCount();
        NiGeometryData* pkData = m_ppkOrigObjs[i]->GetModelData();
        assert (uiVertexCount == pkData->GetVertexCount());

        NiPoint3* pkVertices = pkData->GetVertices();
        NiPoint3* pkNormals = NULL;
        NiPoint3* pkBinormals = NULL;
        NiPoint3* pkTangents = NULL;
        if (pkData->GetNormals())
        {
            pkNormals = pkData->GetNormals();
            NiGeometryData::DataFlags eNBTMethod = 
                pkData->GetNormalBinormalTangentMethod();
            if (eNBTMethod != NiGeometryData::NBT_METHOD_NONE)
            {
                pkBinormals = pkNormals + uiVertexCount;
                pkTangents = pkBinormals + uiVertexCount;
            }
        }

        // Deform clone directly into original's model data
        pkSkin->Deform(pkGeom, pkVertices, pkNormals, pkBinormals, pkTangents,
            sizeof(*pkVertices));
        pkData->MarkAsChanged(
            NiGeometryData::VERTEX_MASK | NiGeometryData::NORMAL_MASK);
        
        if (bLinkParticles)
        {
            // Save copy of vert locations for pkSrcPoints
            memcpy(pkSrcPoints, pkVertices, 
                uiVertexCount * sizeof(*pkVertices));

            pkSrcPoints += uiVertexCount;
        }
    }

    if (!bLinkParticles)
        return;

    const NiMatrix3& kWorldRot = m_ppkOrigObjs[0]->GetWorldRotate();
    const float fWorldScale = m_ppkOrigObjs[0]->GetWorldScale();

    NiPoint3 kUp;
    kWorldRot.GetRow(2, kUp);

    kUp *= fDeltaTime * 60.0f / fWorldScale;

    NiPoint3* pkDestPoints = m_spPoints->GetVertices();

    unsigned int uiVerts = m_spPoints->GetVertexCount();
    for (i = 0; i < uiVerts; i++)
    {
        pkDestPoints[i] += kUp;
    }

    if (bFull)
    {
        for (i = 0; i < uiVerts; i++)
        {
            pkDestPoints[i] = m_pkVerts[i];
        }
    }
    else
    {
        for (i = m_iPhase; i < uiVerts; i += 12)
        {
            pkDestPoints[i] = m_pkVerts[i];
        }
    }

    m_iPhase = (m_iPhase + 1) % 12;

    m_spPoints->GetModelData()->MarkAsChanged(
        NiGeometryData::COLOR_MASK |
        NiGeometryData::VERTEX_MASK);
         
    m_spPoints->Update(fTime);
}
//---------------------------------------------------------------------------
void NiSkinParticleLinkup::Reset()
{
    memset(m_spPoints->GetVertices(), 0, 
        sizeof(NiPoint3) * m_spPoints->GetVertexCount());
}
//---------------------------------------------------------------------------
NiTriBasedGeomData* NiSkinParticleLinkup::CreateNewModelData(
    NiGeometryData* pkData)
{
    unsigned short usVertexCount = pkData->GetVertexCount();
    NiPoint3* pkVertices = new NiPoint3[usVertexCount];
    memcpy(pkVertices, pkData->GetVertices(), 
        usVertexCount * sizeof(*pkVertices));

    NiPoint3* pkNormals = NULL;
    NiGeometryData::DataFlags eNBTMethod = 
        pkData->GetNormalBinormalTangentMethod();
    if (pkData->GetNormals())
    {
        unsigned int uiFactor = 
            (eNBTMethod == NiGeometryData::NBT_METHOD_NONE ? 1 : 3);
        pkNormals = new NiPoint3[uiFactor * usVertexCount];
        memcpy(pkNormals, pkData->GetNormals(), 
            uiFactor * usVertexCount * sizeof(*pkNormals));
    }

    NiTriBasedGeomData* pkReturnData = NULL;
    if (NiIsKindOf(NiTriShapeData, pkData))
    {
        pkReturnData = new NiTriShapeData(usVertexCount, pkVertices, 
            pkNormals, NULL, NULL, 0, eNBTMethod, 0, NULL);
    }
    else if (NiIsKindOf(NiTriStripsData, pkData))
    {
        pkReturnData = new NiTriStripsData(usVertexCount, pkVertices, 
            pkNormals, NULL, NULL, 0, eNBTMethod, 0, 0, NULL, NULL);
    }
    else
    {
        delete[] pkVertices;
        delete[] pkNormals;
    }

    return pkReturnData;
}
//---------------------------------------------------------------------------

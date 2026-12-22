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

#ifndef NISKINPARTICLELINKUP_H
#define NISKINPARTICLELINKUP_H

#include <NiParticles.h>

class NiSkinInstance;
class NiTriBasedGeomData;

NiSmartPointer(NiTriBasedGeom);

class NiSkinParticleLinkup
{
public:
    NiSkinParticleLinkup(NiTriBasedGeom** ppkGeoms,
        unsigned int uiGeomCount);
    ~NiSkinParticleLinkup();

    void Update(float fTime, float fDeltaTime, bool bLinkParticles, 
        bool bFull = false);

    void Reset();

    NiTriBasedGeom* GetGeom(unsigned int uiIndex) 
    { return m_ppkOrigObjs[uiIndex]; }
    
    NiSkinInstance* GetSkin(unsigned int uiIndex) 
    { return m_ppkSkins[uiIndex]; }
    
    unsigned int GetGeomCount() { return m_uiGeomCount; }

    NiParticles* GetParticlesObject() { return m_spPoints; }

    NiPoint3* GetVertexPositions() { return m_pkVerts; }

protected:
    NiTriBasedGeomData* CreateNewModelData(NiGeometryData* pkData);

    int m_iPhase;

    NiParticlesPtr m_spPoints;

    unsigned int m_uiGeomCount;
    NiTriBasedGeomPtr* m_pspSkinObjs;
    NiTriBasedGeom** m_ppkOrigObjs;
    NiTriBasedGeomData** m_ppkGeoms;
    NiSkinInstance** m_ppkSkins;
    NiPoint3* m_pkVerts;
};


#endif

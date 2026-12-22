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
#ifndef NITANGENTSPACEEXTRADATA_H
#define NITANGENTSPACEEXTRADATA_H

// For D3D version
#include <NiApplication.h>

#include <NiRendererExtraData.h>
#include <NiTriShape.h>

class NiTangentSpaceExtraData : public NiRendererExtraData
{
    public:
        class TangentSpace
        {
        public:
            NiPoint3 m_kTangent;
            NiPoint3 m_kBinormal;
            NiPoint3 m_kNormal;
        };

        virtual ~NiTangentSpaceExtraData();

        static NiTangentSpaceExtraData* Create(NiTriShape* pkTriShape);
    protected:
        NiTangentSpaceExtraData();
        static void CreateTangentSpace(NiTriShape* pTriShape,
            TangentSpace** ppkTangentSpace);

        static TangentSpace* CreateBasisMatrices(unsigned int uiNumVertices, 
            NiPoint3* pkVertices, NiPoint3* pkNormals, 
            NiPoint2* pkTextures, unsigned int uiNumIndices, 
            unsigned short* pusIndices);

        TangentSpace* m_pkPPL_TangentSpace;
};

#endif

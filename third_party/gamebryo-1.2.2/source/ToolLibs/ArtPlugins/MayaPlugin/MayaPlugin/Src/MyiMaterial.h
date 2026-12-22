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

// MyiMaterial.h

#ifndef MYIMATERIAL_H
#define MYIMATERIAL_H

#include <NiSmartPointer.h>
#include <NiVertexColorProperty.h>
#include <NiShader.h>
#include <NiNode.h>
#include <NiGeometryData.h>

#include <maya/MFnDependencyNode.h>
#include "MyiObject.h"

NiSmartPointer(NiMaterialProperty);
class MyiPixelShader;
class NiShaderAttributeDesc;

class MyiMaterial : public MyiObject
{
    public:
        MyiMaterial( int iMaterialID);
        NiMaterialProperty *GetMaterial();
        int GetShadingModel( void ) const;

        MyiPixelShader* CreatePixelShader();

    protected:

        void CreateAnimatedMaterialColors();
        void CreateAnimatedDiffuseColor();
        void CreateAnimatedSpecularColor();
        void CreateAnimatedAmbientColor();
        void CreateAnimatedEmittanceColor();
        void CreateAnimatedAlpha();

        bool CreatePixelShaderAttribute(NiNodePtr spNode, 
                const char* pcShaderName, const NiShaderAttributeDesc* pkDesc,
                MFnDependencyNode& kNode);

        void CreateAttributeName(const char* pcShaderName, 
                const NiShaderAttributeDesc* pkDesc, char* pcBuffer);

        void CreateFloatsAnimation(MPlug kMPlug, 
                NiFloatsExtraData* pkData, int iIndex, NiNodePtr spNode );


        NiMaterialPropertyPtr m_spMaterial;
        int m_iShadingModel;
        int m_iMaterialID;
};



class MyiPixelShader
{
public:
    MyiPixelShader()
    {
        m_spShader = NULL;
        m_spAttributeNode = NULL;
        m_eNBTMethod = NiGeometryData::NBT_METHOD_NONE;

    }

    ~MyiPixelShader()
    {
        m_spShader = NULL;
        m_spAttributeNode = NULL;
    }

    NiShaderPtr m_spShader;
    NiNodePtr m_spAttributeNode;
    NiGeometryData::DataFlags m_eNBTMethod;

};

//---------------------------------------------------------------------------
inline NiMaterialProperty *MyiMaterial::GetMaterial()
{
    return m_spMaterial;
}

//---------------------------------------------------------------------------
inline int MyiMaterial::GetShadingModel() const
{
    return m_iShadingModel;
}
//---------------------------------------------------------------------------

#endif
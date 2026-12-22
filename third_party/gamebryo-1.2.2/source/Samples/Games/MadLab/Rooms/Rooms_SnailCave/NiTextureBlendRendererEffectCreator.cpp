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

#include <NiSystem.h>
#include "NiTextureBlendRendererEffectCreator.h"
#include "NiD3DRendererEffectUtil.h"
#include <NiD3DShaderFactory.h>
#include "TextureBlendShader.h"
#include <NiStringExtraData.h>

#if defined(_DX8)
#include <NiDX8PropertyData.h>
#elif defined(_DX9)
#include <NiDX9PropertyData.h>
#elif defined(_XBOX)
#include <NiXBoxPropertyData.h>
#endif

//---------------------------------------------------------------------------
NiTextureBlendRendererEffectCreator::NiTextureBlendRendererEffectCreator(
    NiRenderer* pkRenderer) :
    NiD3DRendererEffectCreator(pkRenderer)
{
    NiOutputDebugString("NiTextureBlendRendererEffectCreator::Created\n");

    const char* const pcName = "NiTextureBlendRendererEffectCreator";

    if (m_pcName == NULL)
        m_pcName = new char[strlen(pcName) + 1];
    
    strcpy(m_pcName, pcName);
}
//---------------------------------------------------------------------------
NiTextureBlendRendererEffectCreator::~NiTextureBlendRendererEffectCreator()
{
    ResetSharedObjects();
    NiOutputDebugString("NiTextureBlendRendererEffectCreator::Destroyed\n");
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty* 
NiTextureBlendRendererEffectCreator::CreateRendererSpecificProperty(
    NiAVObject* pkObject, bool bCreateUnique)
{
   return new NiRendererSpecificProperty();
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty::RendererData* 
NiTextureBlendRendererEffectCreator::CreateRendererData(NiAVObject* pkObject, 
    bool bCreateUnique)
{
#if defined(_DX8)
    return new NiDX8PropertyData;
#elif defined(_DX9)
    return new NiDX9PropertyData;
#elif defined(_XBOX)
    return new NiXBoxPropertyData;
#endif
}
//---------------------------------------------------------------------------
NiRendererEffectCreator::CreationResult 
NiTextureBlendRendererEffectCreator::PerformAttachment(NiAVObject* pkObject, 
    bool bCreateUnique)
{
    bCreateUnique = true;
    assert(NiIsKindOf(NiGeometry, pkObject));

    NiGeometry* pkGeom = (NiGeometry*)pkObject;

    // Create or use the shared RendererSpecificProperty
    NiRendererSpecificProperty* pkRendererSpecProp = 
        CreateRendererSpecificProperty(pkObject, bCreateUnique);

    if (!pkRendererSpecProp)
    {
        assert(pkRendererSpecProp);
        return FAILED;
    }

    // Create or use the shared RendererData
    NiRendererSpecificProperty::RendererData* pkPropData = 
        CreateRendererData(pkObject, bCreateUnique);
    if (!pkPropData)
        return FAILED;
#if defined(_DX8)
    NiDX8PropertyData* pkD3DPropData = (NiDX8PropertyData*) pkPropData;
#elif defined(_DX9)
    NiDX9PropertyData* pkD3DPropData = (NiDX9PropertyData*) pkPropData;
#elif defined(_XBOX)
    NiXBoxPropertyData* pkD3DPropData = (NiXBoxPropertyData*) pkPropData;
#endif
    
    pkRendererSpecProp->SetRendererData(pkD3DPropData);

    // Create the ExtraData
    NiRendererExtraData* pkExtraData = CreateRendererExtraData(pkObject);
    assert(pkD3DPropData->GetExtraData() == NULL);

    // Create or use the shared Shader Declaration
#if defined(_DX8)
    NiDX8ShaderDeclaration* pkShaderDecl = CreateShaderDeclaration(pkObject,
#elif defined(_DX9)
    NiDX9ShaderDeclaration* pkShaderDecl = CreateShaderDeclaration(pkObject,
#elif defined(_XBOX)
    NiXBoxShaderDeclaration* pkShaderDecl = CreateShaderDeclaration(pkObject,
#endif
        bCreateUnique);
    assert(pkShaderDecl);

    // Create or use a shared CTD
    NiD3DShader* pkShader = CreateShader(pkObject, pkShaderDecl, 
        bCreateUnique);
    assert(pkShader);

    // if bCreateUnique == false, we should be writing 
    // the same values over again
    pkShader->SetShaderDecl(pkShaderDecl);
    pkD3DPropData->SetExtraData(pkExtraData);
    NiD3DShaderFactory::AttachShader(pkGeom, pkShader);

    pkObject->AttachProperty(pkRendererSpecProp);
    
    bool bSuccessful = NiD3DRendererEffectUtil::PreCacheGeom(
        m_pkD3DRenderer, pkGeom, pkRendererSpecProp);

    m_pkD3DRenderer->PerformPrecache();

    if (bSuccessful)
        return SUCCEEDED;
    else
        return FAILED;
}
//---------------------------------------------------------------------------
NiD3DShader* NiTextureBlendRendererEffectCreator::CreateShader(
    NiAVObject* pkObject, NiD3DShaderDeclaration* pkDecl, bool bCreateUnique)
{
    BaseShader* pkShader = new TextureBlendShader(m_pkD3DRenderer, pkDecl);
    return pkShader;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration::ShaderParameter 
NiTextureBlendRendererEffectCreator::GetShaderParam(
    NiTexturingProperty::Map* pkMap)
{
    if (pkMap == NULL)
        return NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD0;
    
    unsigned int uiWhichSet = pkMap->GetTextureIndex();

    NiD3DShaderDeclaration::ShaderParameter eParam;
    switch(uiWhichSet)
    {
        case 0:
            eParam = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD0;
            break;
        case 1:
            eParam = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD1;
            break;
        case 2:
            eParam = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD2;
            break;
        case 3:
            eParam = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD3;
            break;
        default:
            eParam = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD0;
            break;
    };

    return eParam;
}
//---------------------------------------------------------------------------
#if defined(_DX8)
NiDX8ShaderDeclaration* 
#elif defined(_DX9)
NiDX9ShaderDeclaration* 
#elif defined(_XBOX)
NiXBoxShaderDeclaration* 
#endif//#if defined(_DX8)
NiTextureBlendRendererEffectCreator::CreateShaderDeclaration(
    NiAVObject* pkObject, bool bCreateUnique)
{
    //  Create the shader declaration instance
#if defined(_DX8)
    NiDX8ShaderDeclaration* pkDecl = NiDX8ShaderDeclaration::Create(
        m_pkD3DRenderer, false, 7);
#elif defined(_DX9)
    NiDX9ShaderDeclaration* pkDecl = NiDX9ShaderDeclaration::Create(
        m_pkD3DRenderer,7);
#elif defined(_XBOX)
    NiXBoxShaderDeclaration* pkDecl = NiXBoxShaderDeclaration::Create(
        m_pkD3DRenderer, false, 7);
#endif

    //  Set our data entries

    //  POSITION
    pkDecl->SetEntry(0, 0, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_POSITION,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3);

    //  NORMAL
    pkDecl->SetEntry(1, 3, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_NORMAL,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3);

    //  VERTEX COLORS
    pkDecl->SetEntry(2, 5, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_COLOR,
        NiD3DShaderDeclaration::SPTYPE_UBYTECOLOR);

    //  UV SET 0 - base map
    pkDecl->SetEntry(3, 7, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD0,
        NiD3DShaderDeclaration::SPTYPE_FLOAT2);

    //  UV SET 1 - detail map
    pkDecl->SetEntry(4, 8, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD1, 
        NiD3DShaderDeclaration::SPTYPE_FLOAT2);

    //  UV SET 2 - decal map
    pkDecl->SetEntry(5, 9, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD2, 
        NiD3DShaderDeclaration::SPTYPE_FLOAT2);

    //  UV SET 3 - dark map
    pkDecl->SetEntry(6, 10, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD3, 
        NiD3DShaderDeclaration::SPTYPE_FLOAT2);

    return pkDecl;
}
//---------------------------------------------------------------------------
bool NiTextureBlendRendererEffectCreator::IsValidTarget(NiAVObject* pkObject)
{
    if (!NiIsKindOf(NiGeometry, pkObject))
        return false;

    NiGeometry* pkGeom = (NiGeometry*) pkObject;
    if (pkGeom)
    {
        NiSkinInstance* pkSkin = pkGeom->GetSkinInstance();
        if (pkSkin)
            return false;
        if (ContainsStringExtraData("CTD::TextureBlend", pkObject))
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void NiTextureBlendRendererEffectCreator::ResetSharedObjects()
{
}
//---------------------------------------------------------------------------
bool NiTextureBlendRendererEffectCreator::ContainsStringExtraData(char* pcStr, 
    NiAVObject* pkObj)
{
    if (pkObj == NULL)
        return false;

    if (pkObj->GetExtraDataSize() == 0)
    {
        return ContainsStringExtraData(pcStr, pkObj->GetParent());
    }

    for (unsigned int i=0; i < pkObj->GetExtraDataSize(); i++)
    {
        NiExtraData* pkExtraData = pkObj->GetExtraDataAt(i);

        if (NiIsKindOf(NiStringExtraData, pkExtraData))
        {
            NiStringExtraData* pkStrExtraData = 
                (NiStringExtraData*) pkExtraData;
            const char* pcEDString = pkStrExtraData->GetValue();
            const char* pcFoundStr = strstr(pcEDString, pcStr);

            if (pcFoundStr != NULL)
                return true;
        }
    }

    return ContainsStringExtraData(pcStr, pkObj->GetParent());       
}
//---------------------------------------------------------------------------

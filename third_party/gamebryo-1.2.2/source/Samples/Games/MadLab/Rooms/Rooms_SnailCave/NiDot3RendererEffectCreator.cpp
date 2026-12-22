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
#include "NiDot3RendererEffectCreator.h"
#include "NiD3DRendererEffectUtil.h"
#include "Dot3BumpShader.h"
#include <NiStringExtraData.h>
#include <NiTriShape.h>
#include <NiLight.h>
#include <NiDirectionalLight.h>
#include "NiTangentSpaceExtraData.h"

#include <NiD3DShaderFactory.h>
#if defined(_DX8)
#include <NiDX8PropertyData.h>
#elif defined(_DX9)
#include <NiDX9PropertyData.h>
#elif defined(_XBOX)
#include <NiXBoxPropertyData.h>
#endif

//#define BUMP_AS_BASE
//---------------------------------------------------------------------------
NiDot3RendererEffectCreator::NiDot3RendererEffectCreator(
    NiRenderer* pkRenderer) :
    NiD3DRendererEffectCreator(pkRenderer),
    m_pkPropData(NULL),
    m_bSameLight(false),
    m_pcLightName(NULL)
{
    if (m_pcName == NULL)
        m_pcName = new char[256];

    strcpy(m_pcName, "NiDot3RendererEffectCreator");
}
//---------------------------------------------------------------------------
NiDot3RendererEffectCreator::~NiDot3RendererEffectCreator()
{
    // m_pcName will be destroyed NiRendererEffectCreator destructor
    ResetSharedObjects();
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty* 
NiDot3RendererEffectCreator::CreateRendererSpecificProperty(
    NiAVObject* pkObject, bool bCreateUnique)
{
    if (bCreateUnique)
        return new NiRendererSpecificProperty();
    else if (m_pkPropData == NULL)
        m_spDot3Property = new NiRendererSpecificProperty();

    return m_spDot3Property;
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty::RendererData* 
NiDot3RendererEffectCreator::CreateRendererData(NiAVObject* pkObject, 
    bool bCreateUnique)
{
#if defined(_DX8)
    if (bCreateUnique)
        return new NiDX8PropertyData();
    else if (m_pkPropData == NULL)
        m_pkPropData = new NiDX8PropertyData();
#elif defined(_DX9)
    if (bCreateUnique)
        return new NiDX9PropertyData();
    else if (m_pkPropData == NULL)
        m_pkPropData = new NiDX9PropertyData();
#elif defined(_XBOX)
    if (bCreateUnique)
        return new NiXBoxPropertyData();
    else if (m_pkPropData == NULL)
        m_pkPropData = new NiXBoxPropertyData();
#endif

    return m_pkPropData;
}
//---------------------------------------------------------------------------
NiRendererEffectCreator::CreationResult 
NiDot3RendererEffectCreator::PerformAttachment(NiAVObject* pkObject, 
    bool bCreateUnique)
{
    bCreateUnique = true;
    assert(NiIsKindOf(NiGeometry, pkObject));

    NiGeometry* pkGeom = (NiGeometry*) pkObject;

    bool bNameNull = (m_pcLightName == NULL);

    NiLight* pkLight = FindLight(pkObject);
    assert(pkLight != NULL);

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

    assert(pkD3DPropData);
    pkRendererSpecProp->SetRendererData(pkPropData);

    // Create the ExtraData
    NiRendererExtraData* pkExtraData = CreateRendererExtraData(pkObject);
    assert(pkExtraData);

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
    if (pkShaderDecl == NULL)
        return FAILED;

    NiPointLight* pkPtLight = NULL;

    if (NiIsKindOf(NiPointLight, pkLight))
        pkPtLight = (NiPointLight*) pkLight;

    // Create or use a shared CTD
    NiD3DShader* pkShader = CreateShader(pkObject, pkShaderDecl,
        bCreateUnique, pkPtLight);

    assert(pkShader);
    if (pkShader == NULL)
        return FAILED;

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
NiD3DShader* NiDot3RendererEffectCreator::CreateShader(NiAVObject* pkObject, 
    NiD3DShaderDeclaration* pkDecl, bool bCreateUnique, NiPointLight* pkPtLight)
{
    Dot3BumpShader* pkShader = NULL;

    NiTexture* pkBumpTex = NULL;
    NiTexture* pkBaseTex = NULL;
    NiTexturingProperty* pkProp = (NiTexturingProperty*)
        pkObject->GetProperty(NiTexturingProperty::GetType());

    bool bConvert = true;
    if (pkProp == NULL)
        return NULL;

    NiTexturingProperty::Map* pkBumpMap = pkProp->GetDarkMap();
    
    if (pkBumpMap == NULL)
    {
        pkBumpMap = pkProp->GetDetailMap();
        bConvert = false;
    }
    
    if (pkBumpMap == NULL)
        return NULL;

    pkBaseTex = pkProp->GetBaseTexture();
    pkBumpTex = pkBumpMap->GetTexture();

    if (!bCreateUnique)
    {    
        pkShader = new Dot3BumpShader(m_pkD3DRenderer, pkDecl);
        m_spDot3Shader = pkShader;
        pkShader->SetPointLight(pkPtLight);
        pkShader->SetBaseTexture(pkBaseTex);
        pkShader->SetBumpTexture(pkBumpTex, bConvert);
        return m_spDot3Shader;
    }
    else
    {
        pkShader = new Dot3BumpShader(m_pkD3DRenderer,pkDecl);
#ifndef BUMP_AS_BASE
        pkShader->SetPointLight(pkPtLight);
        pkShader->SetBaseTexture(pkBaseTex);
        pkShader->SetBumpTexture(pkBumpTex, bConvert);
#else
        if (bConvert)
            Dot3BumpShader::ConvertBumpToNormalMap((NiSourceTexture*)pkBumpTex);
        ((Dot3BumpShader*)pkShader)->SetBaseTexture(pkBumpTex);
#endif
    }

    return pkShader;
}
//---------------------------------------------------------------------------
#if defined(_DX8)
NiDX8ShaderDeclaration* 
#elif defined(_DX9)
NiDX9ShaderDeclaration* 
#elif defined(_XBOX)
NiXBoxShaderDeclaration* 
#endif//#if defined(_DX8)
NiDot3RendererEffectCreator::CreateShaderDeclaration(NiAVObject* pkObject, 
    bool bCreateUnique)
{
#if defined(_DX8)
    NiDX8ShaderDeclaration* pkShaderDecl = NiDX8ShaderDeclaration::Create(
        m_pkD3DRenderer, false, 5);
#elif defined(_DX9)
    NiDX9ShaderDeclaration* pkShaderDecl = NiDX9ShaderDeclaration::Create(
        m_pkD3DRenderer, 5);
#elif defined(_XBOX)
    NiXBoxShaderDeclaration* pkShaderDecl = NiXBoxShaderDeclaration::Create(
        m_pkD3DRenderer, false, 5);
#endif//#if defined(_DX8)

    assert(pkShaderDecl);
    //  Set our data entries
    //  POSITION
    pkShaderDecl->SetEntry(0, 0, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_POSITION,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3);
    //  UV SET 0
    pkShaderDecl->SetEntry(1, 7, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD0,
        NiD3DShaderDeclaration::SPTYPE_FLOAT2);
    //  Tangent vector
    NiD3DShaderDeclaration::ShaderParameter eInput = 
        (NiD3DShaderDeclaration::ShaderParameter)
        (NiD3DShaderDeclaration::SHADERPARAM_EXTRA_DATA_MASK | 0);
    pkShaderDecl->SetEntry(0, 2, 8, eInput, 
        NiD3DShaderDeclaration::SPTYPE_FLOAT3,
        NiD3DShaderDeclaration::SPUSAGE_TANGENT, 0,
        NiD3DShaderDeclaration::SPTESS_DEFAULT);
    //  Binormal vector
    eInput = (NiD3DShaderDeclaration::ShaderParameter)
        (NiD3DShaderDeclaration::SHADERPARAM_EXTRA_DATA_MASK | 1);
    pkShaderDecl->SetEntry(0, 3, 9, eInput,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3,
        NiD3DShaderDeclaration::SPUSAGE_BINORMAL, 0,
        NiD3DShaderDeclaration::SPTESS_DEFAULT);
    //  Normal vector
    eInput = (NiD3DShaderDeclaration::ShaderParameter)
        (NiD3DShaderDeclaration::SHADERPARAM_EXTRA_DATA_MASK | 2);
    pkShaderDecl->SetEntry(0, 4, 10, eInput,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3,
        NiD3DShaderDeclaration::SPUSAGE_NORMAL, 1,
        NiD3DShaderDeclaration::SPTESS_DEFAULT);

    return pkShaderDecl;
}
//---------------------------------------------------------------------------
bool NiDot3RendererEffectCreator::IsValidTarget(NiAVObject* pkObject)
{
    if(!NiIsKindOf(NiTriShape, pkObject))
        return false;

    NiTriShape* pkGeom = (NiTriShape*) pkObject;
    if (pkGeom)
    {
        NiSkinInstance* pkSkin = pkGeom->GetSkinInstance();
        if (pkSkin)
            return false;
        if (ContainsStringExtraData("CTD::Dot3", pkObject))
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void NiDot3RendererEffectCreator::ResetSharedObjects()
{
    m_spDot3Shader = NULL;
    m_pkPropData = NULL;
    m_spDot3Property = NULL;
    delete m_pcLightName;
    m_pcLightName = NULL;
}
//---------------------------------------------------------------------------
bool NiDot3RendererEffectCreator::ContainsStringExtraData(char* pcStr, 
    NiAVObject* pkObj)
{
    if (pkObj == NULL)
        return false;

    if (pkObj->GetExtraDataSize() == 0)
    {
        return ContainsStringExtraData(pcStr, pkObj->GetParent());
    }

    for (unsigned int i = 0; i < pkObj->GetExtraDataSize(); i++)
    {
        NiExtraData* pkExtraData = pkObj->GetExtraDataAt(i);

        if (NiIsKindOf(NiStringExtraData, pkExtraData))
        {
            NiStringExtraData* pkStrExtraData = 
                (NiStringExtraData*)pkExtraData;
            const char* pcEDString = pkStrExtraData->GetValue();
            const char* pcFoundStr = strstr(pcEDString, pcStr);

            if (pcFoundStr != NULL)
                return true;
        }
    }

    return ContainsStringExtraData(pcStr, pkObj->GetParent());       
}
//---------------------------------------------------------------------------
NiLight* NiDot3RendererEffectCreator::FindLight(NiAVObject* pkObj)
{
    if (pkObj == NULL)
        return NULL;

    if (pkObj->GetExtraDataSize() == 0)
    {
        return FindLight(pkObj->GetParent());
    }

    for (unsigned int i = 0; i < pkObj->GetExtraDataSize(); i++)
    {
        NiExtraData* pkExtraData = pkObj->GetExtraDataAt(i);

        if (NiIsKindOf(NiStringExtraData, pkExtraData))
        {
            NiStringExtraData* pkStrExtraData = 
                (NiStringExtraData*)pkExtraData;
            const char* pcEDString = pkStrExtraData->GetValue();
            const char cSearchChar = '\"';
            const char* pcBeginStr = strchr(pcEDString, cSearchChar);
            const char* pcEndStr = pcBeginStr;

            pcEndStr++;
            pcEndStr = strchr(pcEndStr, cSearchChar);
            assert(pcEndStr);
            assert(pcEndStr != pcBeginStr + 1);

            char* pcLightName = new char[256];
            strncpy(pcLightName, pcBeginStr+1, pcEndStr - pcBeginStr);
            pcLightName[pcEndStr - 1 - pcBeginStr] = '\0';

            if (m_pcLightName == NULL)
                m_bSameLight = false;
            else if (strcmp(m_pcLightName, pcLightName) == 0)
                m_bSameLight = true;

            delete[] m_pcLightName;
            m_pcLightName = pcLightName;
            NiAVObject* pkLightObj = GetRoot(pkObj)->GetObjectByName(pcLightName);

            if (NiIsKindOf(NiLight, pkLightObj))
            {
                return (NiLight*) pkLightObj;
            }
            else if (NiIsKindOf(NiNode, pkLightObj))
            {
                NiNode* pkNode = (NiNode*) pkLightObj;
                for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
                {
                    if (NiIsKindOf(NiLight, pkNode->GetAt(ui)))
                        return (NiLight*) pkNode->GetAt(ui);
                }
            }
            else
            {
                return NULL;
            }
        }
    }

    return FindLight(pkObj->GetParent());
}
//---------------------------------------------------------------------------
NiAVObject* NiDot3RendererEffectCreator::GetRoot(NiAVObject* pkObj)
{
    if (pkObj->GetParent() != NULL)
        return GetRoot(pkObj->GetParent());
    else
        return (NiNode*) pkObj;
}
//---------------------------------------------------------------------------
NiRendererExtraData* NiDot3RendererEffectCreator::CreateRendererExtraData(
    NiAVObject* pkObject)
{
    assert(NiIsKindOf(NiTriShape, pkObject));
    NiTriShape* pkTriShape = (NiTriShape*) pkObject;
    NiTangentSpaceExtraData* pkExtraData = 
        NiTangentSpaceExtraData::Create(pkTriShape);
    assert(pkExtraData);
    return pkExtraData;
}
//---------------------------------------------------------------------------

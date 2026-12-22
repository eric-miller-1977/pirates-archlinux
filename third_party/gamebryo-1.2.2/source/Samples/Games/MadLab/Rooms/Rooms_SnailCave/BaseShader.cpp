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
#include "BaseShader.h"

#include <NiD3DRendererHeaders.h>

#include <NiD3DPixelShader.h>
#include <NiD3DVertexShader.h>
#include <NiD3DShaderDeclaration.h>

char* BaseShader::ms_pcShaderPath = NULL;

NiImplementRTTI(BaseShader,NiD3DShader);

//---------------------------------------------------------------------------
BaseShader::BaseShader(NiD3DRenderer* pkRenderer, 
    NiD3DShaderDeclaration* pkShaderDecl) :
    m_uiClassID(0)
{
    m_spShaderDecl = pkShaderDecl;

    //  Disable W Buffering!
    if (m_pkRenderStateGroup == NULL)
    {
        m_pkRenderStateGroup = 
            NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    }
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, TRUE, true);
}
//---------------------------------------------------------------------------
BaseShader::~BaseShader()
{
    OutputDebugString("BaseShader::~BaseShader\n");
}
//---------------------------------------------------------------------------
bool BaseShader::Initialize(NiD3DRenderer* pkRenderer)
{
    if (!NiD3DShader::Initialize(pkRenderer))
        return false;

    if (!Recreate(pkRenderer))
        return false;

    //  Create the textures...
    CreateTextures();

    //  Create the local stages and passes we will use...
    CreateStagesAndPasses();

    return true;
}
//---------------------------------------------------------------------------
bool BaseShader::CreateStagesAndPasses()
{
    return PresetStages();
}
//---------------------------------------------------------------------------
bool BaseShader::PresetStages()
{
    return true;
}
//---------------------------------------------------------------------------
bool BaseShader::CreateShaders(NiD3DRenderer* pkRenderer)
{
    return true;
}
//---------------------------------------------------------------------------
bool BaseShader::CreateTextures()
{
    return true;
}
//---------------------------------------------------------------------------
void BaseShader::SetDefaultShaderPath(const char* pcPath)
{
    delete [] ms_pcShaderPath;
    if (pcPath && strlen(pcPath))
    {
        ms_pcShaderPath = new char[strlen(pcPath)+1];
        strcpy(ms_pcShaderPath, pcPath);
    }
    else
    {
        ms_pcShaderPath = 0;
    }
}
//---------------------------------------------------------------------------
char* BaseShader::GetDefaultShaderPath()
{
    return ms_pcShaderPath;
}
//---------------------------------------------------------------------------
void BaseShader::GeneratePath(char* pcBuffer, const char* pcTarget)
{
    sprintf(pcBuffer, "%s%s", GetDefaultShaderPath(), pcTarget);
}
//---------------------------------------------------------------------------
bool BaseShader::Recreate(NiD3DRenderer* pkRenderer)
{
    // Create vertex shader
    if (!CreateShaders(pkRenderer))
    {
        assert(0);
        return false;
    }
    return true;
}
//---------------------------------------------------------------------------
unsigned int BaseShader::GetClassID()
{
    return m_uiClassID;
}
//---------------------------------------------------------------------------
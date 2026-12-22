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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiD3DShaderConstantManager.h"
#include "NiD3DRendererHeaders.h"

//---------------------------------------------------------------------------
NiD3DShaderConstantManager::NiD3DShaderConstantManager(
    NiD3DRenderer* pkD3DRenderer) :
    m_pkD3DRenderer(pkD3DRenderer),
    m_pfFloatVSConstantData(NULL),
    m_pfSavedFloatVSConstantData(NULL),
    m_pfFloatPSConstantData(NULL),
    m_pfSavedFloatPSConstantData(NULL),
    m_uiFirstDirtyFloatVSReg(0),
    m_uiFirstCleanFloatVSReg(0),
    m_uiFirstDirtyFloatPSReg(0),
    m_uiFirstCleanFloatPSReg(0),
    m_uiNumFloatVSConstants(0),
    m_uiNumFloatPSConstants(0),
    m_piIntVSConstantData(NULL),
    m_piSavedIntVSConstantData(NULL),
    m_piIntPSConstantData(NULL),
    m_piSavedIntPSConstantData(NULL),
    m_uiFirstDirtyIntVSReg(0),
    m_uiFirstCleanIntVSReg(0),
    m_uiFirstDirtyIntPSReg(0),
    m_uiFirstCleanIntPSReg(0),
    m_uiNumIntVSConstants(0),
    m_uiNumIntPSConstants(0),
    m_pbBoolVSConstantData(NULL),
    m_pbSavedBoolVSConstantData(NULL),
    m_pbBoolPSConstantData(NULL),
    m_pbSavedBoolPSConstantData(NULL),
    m_uiFirstDirtyBoolVSReg(0),
    m_uiFirstCleanBoolVSReg(0),
    m_uiFirstDirtyBoolPSReg(0),
    m_uiFirstCleanBoolPSReg(0),
    m_uiNumBoolVSConstants(0),
    m_uiNumBoolPSConstants(0)
{
    if (m_pkD3DRenderer)
        m_pkD3DDevice = pkD3DRenderer->GetD3DDevice();
    if (m_pkD3DDevice)
        D3D_POINTER_REFERENCE(m_pkD3DDevice);
}
//---------------------------------------------------------------------------
NiD3DShaderConstantManager::~NiD3DShaderConstantManager()
{
    delete[] m_pfFloatVSConstantData;
    delete[] m_pfSavedFloatVSConstantData;
    delete[] m_pfFloatPSConstantData;
    delete[] m_pfSavedFloatPSConstantData;
    delete[] m_piIntVSConstantData;
    delete[] m_piSavedIntVSConstantData;
    delete[] m_piIntPSConstantData;
    delete[] m_piSavedIntPSConstantData;
    delete[] m_pbBoolVSConstantData;
    delete[] m_pbSavedBoolVSConstantData;
    delete[] m_pbBoolPSConstantData;
    delete[] m_pbSavedBoolPSConstantData;

    if (m_pkD3DDevice)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice);
        m_pkD3DDevice = NULL;
    }
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::SetVertexShaderConstantB(
    unsigned int uiStartRegister, const BOOL* pbConstantData, 
    unsigned int uiBoolCount, bool bSave)
{
    if ((uiStartRegister + uiBoolCount) > m_uiNumBoolVSConstants)
        return false;

    unsigned int uiDataSize = uiBoolCount * sizeof(*pbConstantData);

    if (bSave)
    {
        memcpy(m_pbSavedBoolVSConstantData + uiStartRegister, 
            m_pbBoolVSConstantData + uiStartRegister, uiDataSize);
    }

    memcpy(m_pbBoolVSConstantData + uiStartRegister, 
        pbConstantData, uiDataSize);

    if (m_uiFirstDirtyBoolVSReg > uiStartRegister)
        m_uiFirstDirtyBoolVSReg = uiStartRegister;
    if (m_uiFirstCleanBoolVSReg < uiStartRegister + uiBoolCount)
        m_uiFirstCleanBoolVSReg = uiStartRegister + uiBoolCount;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::GetVertexShaderConstantB(
    unsigned int uiStartRegister, BOOL* pbConstantData, 
    unsigned int uiBoolCount)
{
    if ((uiStartRegister + uiBoolCount) > m_uiNumBoolVSConstants)
        return false;

    memcpy(pbConstantData, m_pbBoolVSConstantData + uiStartRegister, 
        uiBoolCount * sizeof(*pbConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::RestoreVertexShaderConstantB(
    unsigned int uiStartRegister, unsigned int uiBoolCount)
{
    if ((uiStartRegister + uiBoolCount) > m_uiNumBoolVSConstants)
        return false;

    memcpy(m_pbBoolVSConstantData + uiStartRegister, 
        m_pbSavedBoolVSConstantData + uiStartRegister, 
        uiBoolCount * sizeof(*m_pbBoolVSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::SetVertexShaderConstantF(
    unsigned int uiStartRegister, const float* pfConstantData, 
    unsigned int uiFloat4Count, bool bSave)
{
    if ((uiStartRegister + uiFloat4Count) > m_uiNumFloatVSConstants)
        return false;

    unsigned int uiBase = uiStartRegister * 4;
    unsigned int uiDataSize = uiFloat4Count * 4 * sizeof(*pfConstantData);

    if (bSave)
    {
        memcpy(m_pfSavedFloatVSConstantData + uiBase, 
            m_pfFloatVSConstantData + uiBase, uiDataSize);
    }

    memcpy(m_pfFloatVSConstantData + uiBase, pfConstantData, uiDataSize);

    if (m_uiFirstDirtyFloatVSReg > uiStartRegister)
        m_uiFirstDirtyFloatVSReg = uiStartRegister;
    if (m_uiFirstCleanFloatVSReg < uiStartRegister + uiFloat4Count)
        m_uiFirstCleanFloatVSReg = uiStartRegister + uiFloat4Count;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::GetVertexShaderConstantF(
    unsigned int uiStartRegister, float* pfConstantData, 
    unsigned int uiFloat4Count)
{
    if ((uiStartRegister + uiFloat4Count) > m_uiNumFloatVSConstants)
        return false;

    memcpy(pfConstantData, m_pfFloatVSConstantData + uiStartRegister * 4,
        uiFloat4Count * 4 * sizeof(*m_pfFloatVSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::RestoreVertexShaderConstantF(
    unsigned int uiStartRegister, unsigned int uiFloat4Count)
{
    if ((uiStartRegister + uiFloat4Count) > m_uiNumFloatVSConstants)
        return false;

    memcpy(m_pfFloatVSConstantData + uiStartRegister * 4,
        m_pfSavedFloatVSConstantData + uiStartRegister * 4,
        uiFloat4Count * 4 * sizeof(*m_pfFloatVSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::SetVertexShaderConstantI(
    unsigned int uiStartRegister, const int* piConstantData, 
    unsigned int uiInt4Count, bool bSave)
{
    if ((uiStartRegister + uiInt4Count) > m_uiNumIntVSConstants)
        return false;

    unsigned int uiBase = uiStartRegister * 4;
    unsigned int uiDataSize = uiInt4Count * 4 * sizeof(*piConstantData);

    if (bSave)
    {
        memcpy(m_piSavedIntVSConstantData + uiBase, 
            m_piIntVSConstantData + uiBase, uiDataSize);
    }

    memcpy(m_piIntVSConstantData + uiBase, piConstantData, uiDataSize);

    if (m_uiFirstDirtyIntVSReg > uiStartRegister)
        m_uiFirstDirtyIntVSReg = uiStartRegister;
    if (m_uiFirstCleanIntVSReg < uiStartRegister + uiInt4Count)
        m_uiFirstCleanIntVSReg = uiStartRegister + uiInt4Count;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::GetVertexShaderConstantI(
    unsigned int uiStartRegister, int* piConstantData, 
    unsigned int uiInt4Count)
{
    if ((uiStartRegister + uiInt4Count) > m_uiNumIntVSConstants)
        return false;

    memcpy(piConstantData, m_piIntVSConstantData + uiStartRegister * 4,
        uiInt4Count * 4 * sizeof(*m_piIntVSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::RestoreVertexShaderConstantI(
    unsigned int uiStartRegister, unsigned int uiInt4Count)
{
    if ((uiStartRegister + uiInt4Count) > m_uiNumIntVSConstants)
        return false;

    memcpy(m_piIntVSConstantData + uiStartRegister * 4,
        m_piSavedIntVSConstantData + uiStartRegister * 4,
        uiInt4Count * 4 * sizeof(*m_piIntVSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::SetPixelShaderConstantB(
    unsigned int uiStartRegister, const BOOL* pbConstantData, 
    unsigned int uiBoolCount, bool bSave)
{
    if ((uiStartRegister + uiBoolCount) > m_uiNumBoolPSConstants)
        return false;

    unsigned int uiDataSize = uiBoolCount * sizeof(*pbConstantData);

    if (bSave)
    {
        memcpy(m_pbSavedBoolPSConstantData + uiStartRegister, 
            m_pbBoolPSConstantData + uiStartRegister, uiDataSize);
    }

    memcpy(m_pbBoolPSConstantData + uiStartRegister, 
        pbConstantData, uiDataSize);

    if (m_uiFirstDirtyBoolPSReg > uiStartRegister)
        m_uiFirstDirtyBoolPSReg = uiStartRegister;
    if (m_uiFirstCleanBoolPSReg < uiStartRegister + uiBoolCount)
        m_uiFirstCleanBoolPSReg = uiStartRegister + uiBoolCount;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::GetPixelShaderConstantB(
    unsigned int uiStartRegister, BOOL* pbConstantData, 
    unsigned int uiBoolCount)
{
    if ((uiStartRegister + uiBoolCount) > m_uiNumBoolPSConstants)
        return false;

    memcpy(pbConstantData, m_pbBoolPSConstantData + uiStartRegister, 
        uiBoolCount * sizeof(*pbConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::RestorePixelShaderConstantB(
    unsigned int uiStartRegister, unsigned int uiBoolCount)
{
    if ((uiStartRegister + uiBoolCount) > m_uiNumBoolPSConstants)
        return false;

    memcpy(m_pbBoolPSConstantData + uiStartRegister, 
        m_pbSavedBoolPSConstantData + uiStartRegister, 
        uiBoolCount * sizeof(*m_pbBoolPSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::SetPixelShaderConstantF(
    unsigned int uiStartRegister, const float* pfConstantData, 
    unsigned int uiFloat4Count, bool bSave)
{
    if ((uiStartRegister + uiFloat4Count) > m_uiNumFloatPSConstants)
        return false;

    unsigned int uiBase = uiStartRegister * 4;
    unsigned int uiDataSize = uiFloat4Count * 4 * sizeof(*pfConstantData);

    if (bSave)
    {
        memcpy(m_pfSavedFloatPSConstantData + uiBase, 
            m_pfFloatPSConstantData + uiBase, uiDataSize);
    }

    memcpy(m_pfFloatPSConstantData + uiBase, pfConstantData, uiDataSize);

    if (m_uiFirstDirtyFloatPSReg > uiStartRegister)
        m_uiFirstDirtyFloatPSReg = uiStartRegister;
    if (m_uiFirstCleanFloatPSReg < uiStartRegister + uiFloat4Count)
        m_uiFirstCleanFloatPSReg = uiStartRegister + uiFloat4Count;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::GetPixelShaderConstantF(
    unsigned int uiStartRegister, float* pfConstantData, 
    unsigned int uiFloat4Count)
{
    if ((uiStartRegister + uiFloat4Count) > m_uiNumFloatPSConstants)
        return false;

    memcpy(pfConstantData, m_pfFloatPSConstantData + uiStartRegister * 4,
        uiFloat4Count * 4 * sizeof(*m_pfFloatPSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::RestorePixelShaderConstantF(
    unsigned int uiStartRegister, unsigned int uiFloat4Count)
{
    if ((uiStartRegister + uiFloat4Count) > m_uiNumFloatPSConstants)
        return false;

    memcpy(m_pfFloatPSConstantData + uiStartRegister * 4,
        m_pfSavedFloatPSConstantData + uiStartRegister * 4,
        uiFloat4Count * 4 * sizeof(*m_pfFloatPSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::SetPixelShaderConstantI(
    unsigned int uiStartRegister, const int* piConstantData, 
    unsigned int uiInt4Count, bool bSave)
{
    if ((uiStartRegister + uiInt4Count) > m_uiNumIntPSConstants)
        return false;

    unsigned int uiBase = uiStartRegister * 4;
    unsigned int uiDataSize = uiInt4Count * 4 * sizeof(*piConstantData);

    if (bSave)
    {
        memcpy(m_piSavedIntPSConstantData + uiBase, 
            m_piIntPSConstantData + uiBase, uiDataSize);
    }

    memcpy(m_piIntPSConstantData + uiBase, piConstantData, uiDataSize);

    if (m_uiFirstDirtyIntPSReg > uiStartRegister)
        m_uiFirstDirtyIntPSReg = uiStartRegister;
    if (m_uiFirstCleanIntPSReg < uiStartRegister + uiInt4Count)
        m_uiFirstCleanIntPSReg = uiStartRegister + uiInt4Count;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::GetPixelShaderConstantI(
    unsigned int uiStartRegister, int* piConstantData, 
    unsigned int uiInt4Count)
{
    if ((uiStartRegister + uiInt4Count) > m_uiNumIntPSConstants)
        return false;

    memcpy(piConstantData, m_piIntPSConstantData + uiStartRegister * 4,
        uiInt4Count * 4 * sizeof(*m_piIntPSConstantData));

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderConstantManager::RestorePixelShaderConstantI(
    unsigned int uiStartRegister, unsigned int uiInt4Count)
{
    if ((uiStartRegister + uiInt4Count) > m_uiNumIntPSConstants)
        return false;

    memcpy(m_piIntPSConstantData + uiStartRegister * 4,
        m_piSavedIntPSConstantData + uiStartRegister * 4,
        uiInt4Count * 4 * sizeof(*m_piIntPSConstantData));

    return true;
}
//---------------------------------------------------------------------------

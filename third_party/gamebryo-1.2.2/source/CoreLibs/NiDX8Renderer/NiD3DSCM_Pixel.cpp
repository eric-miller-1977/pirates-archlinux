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

#include "NiD3DSCM_Pixel.h"
#include "NiD3DRendererHeaders.h"
#include "NiD3DShaderFactory.h"
#include <NiFloatExtraData.h>
#include <NiMaterialProperty.h>

//---------------------------------------------------------------------------
NiD3DShaderConstantMap::PredefinedMapping 
    NiD3DSCM_Pixel::ms_akPredefinedMappings[] = 
{
    PredefinedMapping(SCMP_DEF_INVALID, "Invalid"),
    PredefinedMapping(SCMP_DEF_CONSTS_TAYLOR_SIN, "TaylorSin"),
    PredefinedMapping(SCMP_DEF_CONSTS_TAYLOR_COS, "TaylorCos"),
    PredefinedMapping(SCMP_DEF_CONSTS_TIME, "time"),
    PredefinedMapping(SCMP_DEF_CONSTS_SINTIME, "sin_time"),
    PredefinedMapping(SCMP_DEF_CONSTS_COSTIME, "cos_time"),
    PredefinedMapping(SCMP_DEF_CONSTS_TANTIME, "tan_time"),
    PredefinedMapping(SCMP_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME, 
        "time_sin_cos_tan"),
    PredefinedMapping(SCMP_DEF_MATERIAL_DIFFUSE, "MaterialDiffuse"),
    PredefinedMapping(SCMP_DEF_MATERIAL_DIFFUSE, "Diffuse"),
    PredefinedMapping(SCMP_DEF_MATERIAL_AMBIENT, "MaterialAmbient"),
    PredefinedMapping(SCMP_DEF_MATERIAL_AMBIENT, "Ambient"),
    PredefinedMapping(SCMP_DEF_MATERIAL_SPECULAR, "MaterialSpecular"),
    PredefinedMapping(SCMP_DEF_MATERIAL_SPECULAR, "Specular"),
    PredefinedMapping(SCMP_DEF_MATERIAL_EMISSIVE, "MaterialEmissive"),
    PredefinedMapping(SCMP_DEF_MATERIAL_EMISSIVE, "Emissive"),
    PredefinedMapping(SCMP_DEF_MATERIAL_POWER, "MaterialPower"),
    PredefinedMapping(SCMP_DEF_MATERIAL_POWER, "SpecularPower")
};

unsigned int NiD3DSCM_Pixel::ms_uiNumMappings = 
    sizeof(ms_akPredefinedMappings)/sizeof(*ms_akPredefinedMappings); 

//---------------------------------------------------------------------------
NiD3DSCM_Pixel::NiD3DSCM_Pixel(NiD3DRenderer* pkRenderer) :
    NiD3DShaderConstantMap(pkRenderer)
{
}
//---------------------------------------------------------------------------
NiD3DSCM_Pixel::~NiD3DSCM_Pixel()
{
}
//---------------------------------------------------------------------------
bool NiD3DSCM_Pixel::ParseKeyName(const char* pszOrigName, 
    char* pszTrueName, unsigned int uiMaxLen, unsigned int& uiRegisterCount)
{
    if (uiMaxLen + 1 < _MAX_PATH)
        return false;

    char szFullKey[_MAX_PATH];
    strcpy(szFullKey, pszOrigName);
    strcpy(pszTrueName, pszOrigName);

    char* pszKey = strchr(szFullKey, '_');
    if (pszKey)
    {
        // Continue only if the key is of the form "XXXX_#"
        // This allows the existing defines that contain '_' to be used
        if (!isdigit(pszKey[1]) || pszKey[2] != '\0')
            return true;

        pszKey = strtok(szFullKey, "_");

        char* pszToken = strtok(NULL, "_");
        if (pszToken)
        {
            assert (isdigit(pszToken[0]));

            uiRegisterCount = atoi(pszToken);
            // Reset the key - removing the entry count
            assert((strlen(pszKey) + 1) < uiMaxLen);
            strcpy(pszTrueName, pszKey);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DSCM_Pixel::LookUpPredefinedMapping(const char* pszMapping,
    unsigned int& uiMappingID, unsigned int& uiNumRegisters)
{
    char szTrueName[_MAX_PATH];

    if (!ParseKeyName(pszMapping, szTrueName, _MAX_PATH, uiNumRegisters))
        return false;

    PredefinedMapping* pkMapping;
    for (unsigned int ui = 0; ui < ms_uiNumMappings; ui++)
    {
        pkMapping = &ms_akPredefinedMappings[ui];

        if (stricmp(szTrueName, pkMapping->m_pszMappingName) == 0)
        {
            uiMappingID = pkMapping->m_uiMappingID;
            return true;
        }
    }
    return false;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType 
    NiD3DSCM_Pixel::LookUpPredefinedMappingType(unsigned int uiMappingID, 
    unsigned int uiNumRegisters)
{
    switch (uiMappingID)
    {
    case SCMP_DEF_MATERIAL_DIFFUSE:
    case SCMP_DEF_MATERIAL_AMBIENT:
    case SCMP_DEF_MATERIAL_SPECULAR:
    case SCMP_DEF_MATERIAL_EMISSIVE:
    case SCMP_DEF_MATERIAL_POWER:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    case SCMP_DEF_CONSTS_TAYLOR_SIN:
    case SCMP_DEF_CONSTS_TAYLOR_COS:
    case SCMP_DEF_CONSTS_TIME:           // RenderMonkey
    case SCMP_DEF_CONSTS_SINTIME:
    case SCMP_DEF_CONSTS_COSTIME:
    case SCMP_DEF_CONSTS_TANTIME:
    case SCMP_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
unsigned int NiD3DSCM_Pixel::LookUpPredefinedMapping(const char* pszMapping)
{
    PredefinedMapping* pkMapping;
    for (unsigned int ui = 0; ui < ms_uiNumMappings; ui++)
    {
        pkMapping = &ms_akPredefinedMappings[ui];

        if (stricmp(pszMapping, pkMapping->m_pszMappingName) == 0)
            return pkMapping->m_uiMappingID;
    }
    return 0;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType 
    NiD3DSCM_Pixel::LookUpPredefinedMappingType(const char* pszMapping)
{
    unsigned int uiMappingID;
    unsigned int uiNumRegisters;
    if (LookUpPredefinedMapping(pszMapping, uiMappingID, uiNumRegisters) &&
        uiMappingID != 0)
    {
        return LookUpPredefinedMappingType(uiMappingID, uiNumRegisters);
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::SetupPredefinedEntry(
    NiD3DShaderConstantMapEntry* pkEntry)
{
    // Look up the key.
    bool bFound = false;
    PredefinedMapping* pkMapping = 0;

    unsigned int uiMappingID = LookUpPredefinedMapping(pkEntry->GetKey());
    if (uiMappingID != 0)
    {
        // FOUND IT!
        pkEntry->SetInternal(uiMappingID);
        bFound = true;

        // Set the attribute type
        NiShaderAttributeDesc::AttributeType eAttribType = 
            LookUpPredefinedMappingType(uiMappingID, 0);
        unsigned int uiFlags = pkEntry->GetFlags();
        uiFlags &= ~NiD3DShaderConstantMapEntry::GetAttributeMask();
        uiFlags |= NiD3DShaderConstantMapEntry::GetAttributeFlags(eAttribType);
        pkEntry->SetFlags(uiFlags);

        switch (uiMappingID)
        {
            // Constants
            // We will just set these.
        case SCMP_DEF_CONSTS_TAYLOR_SIN:
            pkEntry->SetData(sizeof(D3DVECTOR4), sizeof(D3DVECTOR4), 
                (void*)&ms_vTaylorSin, false);
            break;
        case SCMP_DEF_CONSTS_TAYLOR_COS:
            pkEntry->SetData(sizeof(D3DVECTOR4), sizeof(D3DVECTOR4), 
                (void*)&ms_vTaylorCos, false);
            break;
        }
    }

    if (!bFound)
        return NID3DERR_INVALIDMAPPING;

    return NISHADERERR_OK;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::SetDefinedConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
    assert(pkEntry);
    assert(pkEntry->IsDefined());

    NiD3DError eResult = NISHADERERR_OK;
    unsigned int uiInternal = pkEntry->GetInternal();
    switch (uiInternal)
    {
        // Constants
    case SCMP_DEF_CONSTS_TAYLOR_SIN:
    case SCMP_DEF_CONSTS_TAYLOR_COS:
        // Just set the data
        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry))
            eResult = NID3DERR_SETCONSTANTFAILED;
        break;
    case SCMP_DEF_CONSTS_TIME:
    case SCMP_DEF_CONSTS_SINTIME:
    case SCMP_DEF_CONSTS_COSTIME:
    case SCMP_DEF_CONSTS_TANTIME:
    case SCMP_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        {
            // Grab the attribue from the geometry and set it
            NiFloatExtraData* pkFloatED = 
                (NiFloatExtraData*)pkGeometry->GetExtraData(
                    NiD3DShaderConstantMap::ms_pcTimeExtraDataName);
            if (!pkFloatED)
            {
                // Flag this error
                return NID3DERR_ENTRYNOTFOUND;
            }

            float fTime = pkFloatED->GetValue();
            float afData[4];

            switch (uiInternal)
            {
            case SCMP_DEF_CONSTS_TIME:
                {
                    afData[0] = fTime;
                    afData[1] = fTime;
                    afData[2] = fTime;
                    afData[3] = fTime;
                }
                break;
            case SCMP_DEF_CONSTS_SINTIME:
                {
                    float fSin = sinf(fTime);
                    afData[0] = fSin;
                    afData[1] = fSin;
                    afData[2] = fSin;
                    afData[3] = fSin;
                }
                break;
            case SCMP_DEF_CONSTS_COSTIME:
                {
                    float fCos = cosf(fTime);
                    afData[0] = fCos;
                    afData[1] = fCos;
                    afData[2] = fCos;
                    afData[3] = fCos;
                }
                break;
            case SCMP_DEF_CONSTS_TANTIME:
                {
                    float fTan = tanf(fTime);
                    afData[0] = fTan;
                    afData[1] = fTan;
                    afData[2] = fTan;
                    afData[3] = fTan;
                }
                break;
            case SCMP_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
                {
                    afData[0] = fTime;
                    afData[1] = sinf(fTime);
                    afData[2] = cosf(fTime);
                    afData[3] = tanf(fTime);
                }
                break;
            default:
                assert(!"Time set --> Invalid case!");
                eResult = NID3DERR_ENTRYNOTFOUND;
            }

            if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, afData))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMP_DEF_MATERIAL_DIFFUSE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetDiffuseColor().r;
                kColor.y = pkMaterial->GetDiffuseColor().g;
                kColor.z = pkMaterial->GetDiffuseColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, &kColor))
                    eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_AMBIENT:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetAmbientColor().r;
                kColor.y = pkMaterial->GetAmbientColor().g;
                kColor.z = pkMaterial->GetAmbientColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, &kColor))
                    eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_SPECULAR:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetSpecularColor().r;
                kColor.y = pkMaterial->GetSpecularColor().g;
                kColor.z = pkMaterial->GetSpecularColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, &kColor))
                    eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_EMISSIVE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetEmittance().r;
                kColor.y = pkMaterial->GetEmittance().g;
                kColor.z = pkMaterial->GetEmittance().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, &kColor))
                    eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_POWER:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetShineness();
                kColor.y = pkMaterial->GetShineness();
                kColor.z = pkMaterial->GetShineness();
                kColor.w = pkMaterial->GetShineness();

                if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, &kColor))
                    eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }

    return eResult;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::SetConstantConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    unsigned int uiPass)
{
    // Just set the data
    const void* pvData = MapConstantValue(pkEntry);
    if (!pvData)
        return NISHADERERR_UNKNOWN;

    if (pkShaderProgram->SetPixelShaderConstant(pkEntry, pvData))
        return NISHADERERR_OK;
    else
        return NID3DERR_SETCONSTANTFAILED;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::SetAttributeConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass,
    bool bGlobal, NiExtraData* pkExtraData)
{
    if (pkGeometry == NULL)
        return NISHADERERR_UNKNOWN;

    // Grab the attribute from the geometry and set it
    const void* pvValue = NULL;

    NiExtraData* pkExtra = 0;
    
    // Attempt to get the extra data for this attribute from the cache
    // rather than using strcmp.
    if (pkExtraData)
    {
        NiSCMExtraData* pkShaderData = 
            (NiSCMExtraData*)pkExtraData;
        pkExtra = pkShaderData->GetNextEntry(pkEntry->GetShaderRegister(),
            uiPass, NiSCMExtraData::PIXEL, bGlobal);
    }
    
    if (!pkExtra)
        pkExtra = pkGeometry->GetExtraData(pkEntry->GetKey());

    if (pkExtra == NULL)
    {
        // Attribute not found - use default value
        pvValue = MapConstantValue(pkEntry);
        if (pvValue == NULL)
            return NID3DERR_ENTRYNOTFOUND;
    }
    else
    {
        pvValue = MapAttributeValue(pkEntry, pkExtra);
        if (!pvValue)
            return NID3DERR_INVALIDMAPPING;
    }
    assert (pvValue);

    if (pkEntry->IsMatrix4())
    {
        // We can 'cheat' here, since we know that it will fill all 4
        // components of the constant register!
        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, pvValue, 4))
            return NID3DERR_SETCONSTANTFAILED;

    }
    else if ((pkEntry->IsPoint3()) || 
        (pkEntry->IsPoint4()) || 
        (pkEntry->IsPoint2()) || 
        (pkEntry->IsFloat()) || 
        (pkEntry->IsColor()) ||
        (pkEntry->IsUnsignedInt()) ||
        (pkEntry->IsBool()))
    {
        // Bools and ints have already been mapped to floats, if necessary
        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, pvValue))
            return NID3DERR_SETCONSTANTFAILED;
    }
    else if (pkEntry->IsMatrix3())
    {
        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, pvValue, 3))
            return NID3DERR_SETCONSTANTFAILED;
    }
    else if (pkEntry->IsTexture())
    {
        // Textures are hooked up when setting the sampler states
    }

    return NISHADERERR_OK;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::SetGlobalConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    unsigned int uiPass)
{
    NiD3DError eResult = NISHADERERR_OK;
    if (pkEntry->IsBool())
    {
#if defined(_DX9)
        // The data is only a single bool...
        ms_bMappingValue = *((bool*)pkEntry->GetDataSource());
        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            &ms_bMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#else //#if defined(_DX9)
        ms_vMappingValue[0] = 
            (*((const bool*)pkEntry->GetDataSource()) ? 1.0f : 0.0f);
        ms_vMappingValue[1] = ms_vMappingValue[0];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[0];

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#endif //#if defined(_DX9)
    }
    else if (pkEntry->IsUnsignedInt())
    {
#if defined(_DX9)
        ms_aiMappingValue[0] = *((const int*)pkEntry->GetDataSource());
        ms_aiMappingValue[1] = ms_aiMappingValue[0];
        ms_aiMappingValue[2] = ms_aiMappingValue[0];
        ms_aiMappingValue[3] = ms_aiMappingValue[0];

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_aiMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#else //#if defined(_DX9)
        ms_vMappingValue[0] = 
            (float)(*((const int*)pkEntry->GetDataSource()));
        ms_vMappingValue[1] = ms_vMappingValue[0];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[0];

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#endif //#if defined(_DX9)
    }
    else if (pkEntry->IsFloat())
    {
        // Data is only a single float
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = ms_vMappingValue[0];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[0];

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsPoint2())
    {
        // Data is only 2 floats
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = pfData[1];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[1];

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsPoint3())
    {
        // Data is only 3 floats
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = pfData[1];
        ms_vMappingValue[2] = pfData[2];
        ms_vMappingValue[3] = 1.0f;

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsPoint4() || pkEntry->IsColor())
    {
        // Data is 4 floats
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = pfData[1];
        ms_vMappingValue[2] = pfData[2];
        ms_vMappingValue[3] = pfData[3];

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsMatrix3())
    {
        // Data is a 3x3 matrix
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_mMappingValue._11 = pfData[0];
        ms_mMappingValue._12 = pfData[1];
        ms_mMappingValue._13 = pfData[2];
        ms_mMappingValue._14 = 0.0f;
        ms_mMappingValue._21 = pfData[3];
        ms_mMappingValue._22 = pfData[4];
        ms_mMappingValue._23 = pfData[5];
        ms_mMappingValue._24 = 0.0f;
        ms_mMappingValue._31 = pfData[6];
        ms_mMappingValue._32 = pfData[7];
        ms_mMappingValue._33 = pfData[8];
        ms_mMappingValue._34 = 0.0f;

        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            ms_mMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsMatrix4())
    {
        // Data is a 4x4 matrix
        if (!pkShaderProgram->SetPixelShaderConstant(pkEntry, 
            pkEntry->GetDataSource()))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }

    return eResult;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::SetOperatorConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiPropertyState* pkState, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
    unsigned int uiExtra = pkEntry->GetExtra();

    unsigned int uiEntry1 = 
        uiExtra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY1_MASK;
    unsigned int uiEntry2 = 
        (uiExtra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_MASK) >> 
        NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_SHIFT;
    unsigned int uiOperator = 
        uiExtra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_MASK;
    bool bTranspose = (uiExtra & 
        NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_TRANSPOSE) ? 
        true : false;
    bool bInverse = (uiExtra & 
        NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_INVERSE) ? 
        true : false;

    // Grab the two entries
    NiD3DShaderConstantMapEntry* pkEntry1 = GetEntryAtIndex(uiEntry1);
    NiD3DShaderConstantMapEntry* pkEntry2 = GetEntryAtIndex(uiEntry2);

    if (!pkEntry1 || !pkEntry2)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid entries in OperatorConstant\n");
        return NISHADERERR_UNKNOWN;
    }

    // Determine the results data type and set it in the flags
    unsigned int uiCheckType1;
    unsigned int uiCheckType2;
    NiShaderAttributeDesc::AttributeType eType1 = 
        pkEntry1->GetAttributeType();
    NiShaderAttributeDesc::AttributeType eType2 = 
        pkEntry2->GetAttributeType();

    // Setup entry 1s value
    if (pkEntry1->IsDefined())
    {
        eType1 = LookUpPredefinedMappingType(pkEntry1->GetKey());
        uiCheckType1 = SetupDefinedConstantValue(0, pkEntry1, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound);
    }
    else
    if (pkEntry1->IsGlobal())
    {
        uiCheckType1 = SetupConstantConstantValue(0, pkEntry1, uiPass);
    }
    else
    if (pkEntry1->IsAttribute())
    {
        uiCheckType1 = SetupAttributeConstantValue(0, pkEntry1, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound, uiPass);
    }
    else
    if (pkEntry1->IsConstant())
    {
        uiCheckType1 = SetupAttributeConstantValue(0, pkEntry1, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound, uiPass);
    }

    // Setup entry 2s value
    if (pkEntry2->IsDefined())
    {
        eType2 = LookUpPredefinedMappingType(pkEntry2->GetKey());
        uiCheckType2 = SetupDefinedConstantValue(1, pkEntry2, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound);
    }
    else
    if (pkEntry2->IsAttribute())
    {
        uiCheckType2 = SetupAttributeConstantValue(1, pkEntry2, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound, uiPass);
    }
    else
    if (pkEntry2->IsGlobal())
    {
        uiCheckType2 = SetupGlobalConstantValue(1, pkEntry2, uiPass);
    }
    else
    if (pkEntry2->IsConstant())
    {
        uiCheckType2 = SetupConstantConstantValue(1, pkEntry2, uiPass);
    }

    if ((eType1 == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED) ||
        (eType2 == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid operands in OperatorConstant\n");
        return NISHADERERR_UNKNOWN;
    }

    // Perform the operation
    switch (uiOperator)
    {
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY:
        return PerformOperatorMultiply(pkShaderProgram, pkEntry, eType1, 
            eType2, bInverse, bTranspose);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_DIVIDE:
        return PerformOperatorDivide(pkShaderProgram, pkEntry, eType1, 
            eType2, bInverse, bTranspose);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_ADD:
        return PerformOperatorAdd(pkShaderProgram, pkEntry, eType1, eType2, 
            bInverse, bTranspose);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_SUBTRACT:
        return PerformOperatorSubtract(pkShaderProgram, pkEntry, eType1, 
            eType2, bInverse, bTranspose);
    default:
        return NISHADERERR_UNKNOWN;
    }

    return NISHADERERR_OK;
}
//---------------------------------------------------------------------------
unsigned int NiD3DSCM_Pixel::SetupDefinedConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiPropertyState* pkState, const NiTransform& kWorld, 
    const NiBound& kWorldBound)
{
    unsigned int uiInternal = pkEntry->GetInternal();
    switch (uiInternal)
    {
        // Materials
    case SCMP_DEF_MATERIAL_DIFFUSE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = 
                    pkMaterial->GetDiffuseColor().r;
                ms_kD3DVector4[uiOperatorNum].y = 
                    pkMaterial->GetDiffuseColor().g;
                ms_kD3DVector4[uiOperatorNum].z = 
                    pkMaterial->GetDiffuseColor().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_AMBIENT:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = 
                    pkMaterial->GetAmbientColor().r;
                ms_kD3DVector4[uiOperatorNum].y = 
                    pkMaterial->GetAmbientColor().g;
                ms_kD3DVector4[uiOperatorNum].z = 
                    pkMaterial->GetAmbientColor().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_SPECULAR:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = 
                    pkMaterial->GetSpecularColor().r;
                ms_kD3DVector4[uiOperatorNum].y = 
                    pkMaterial->GetSpecularColor().g;
                ms_kD3DVector4[uiOperatorNum].z = 
                    pkMaterial->GetSpecularColor().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_EMISSIVE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = pkMaterial->GetEmittance().r;
                ms_kD3DVector4[uiOperatorNum].y = pkMaterial->GetEmittance().g;
                ms_kD3DVector4[uiOperatorNum].z = pkMaterial->GetEmittance().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMP_DEF_MATERIAL_POWER:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = pkMaterial->GetShineness();
                ms_kD3DVector4[uiOperatorNum].y = pkMaterial->GetShineness();
                ms_kD3DVector4[uiOperatorNum].z = pkMaterial->GetShineness();
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetShineness();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
        // Constants
    case SCMP_DEF_CONSTS_TAYLOR_SIN:
    case SCMP_DEF_CONSTS_TAYLOR_COS:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Time
    case SCMP_DEF_CONSTS_TIME:
    case SCMP_DEF_CONSTS_SINTIME:
    case SCMP_DEF_CONSTS_COSTIME:
    case SCMP_DEF_CONSTS_TANTIME:
    case SCMP_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        {
            // Grab the attribue from the geometry and set it
            NiFloatExtraData* pkFloatED = 
                (NiFloatExtraData*)pkGeometry->GetExtraData(
                    NiD3DShaderConstantMap::ms_pcTimeExtraDataName);
            if (!pkFloatED)
            {
                // Flag this error
                return NID3DERR_ENTRYNOTFOUND;
            }

            float fTime = pkFloatED->GetValue();

            switch (uiInternal)
            {
            case SCMP_DEF_CONSTS_TIME:
                {
                    ms_kD3DVector4[uiOperatorNum].x = fTime;
                    ms_kD3DVector4[uiOperatorNum].y = fTime;
                    ms_kD3DVector4[uiOperatorNum].z = fTime;
                    ms_kD3DVector4[uiOperatorNum].w = fTime;
                }
                break;
            case SCMP_DEF_CONSTS_SINTIME:
                {
                    float fSin = sinf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fSin;
                    ms_kD3DVector4[uiOperatorNum].y = fSin;
                    ms_kD3DVector4[uiOperatorNum].z = fSin;
                    ms_kD3DVector4[uiOperatorNum].w = fSin;
                }
                break;
            case SCMP_DEF_CONSTS_COSTIME:
                {
                    float fCos = cosf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fCos;
                    ms_kD3DVector4[uiOperatorNum].y = fCos;
                    ms_kD3DVector4[uiOperatorNum].z = fCos;
                    ms_kD3DVector4[uiOperatorNum].w = fCos;
                }
                break;
            case SCMP_DEF_CONSTS_TANTIME:
                {
                    float fTan = tanf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fTan;
                    ms_kD3DVector4[uiOperatorNum].y = fTan;
                    ms_kD3DVector4[uiOperatorNum].z = fTan;
                    ms_kD3DVector4[uiOperatorNum].w = fTan;
                }
                break;
            case SCMP_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
                {
                    ms_kD3DVector4[uiOperatorNum].x = fTime;
                    ms_kD3DVector4[uiOperatorNum].y = sinf(fTime);
                    ms_kD3DVector4[uiOperatorNum].z = cosf(fTime);
                    ms_kD3DVector4[uiOperatorNum].w = tanf(fTime);
                }
                break;
            default:
                assert(!"Time set --> Invalid case!");
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
        }
        break;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
unsigned int NiD3DSCM_Pixel::SetupConstantConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    unsigned int uiPass)
{
    float* pfData = (float*)pkEntry->GetDataSource();
    if (pkEntry->IsUnsignedInt())
    {
        ms_kD3DVector4[uiOperatorNum].x = *pfData;
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
    }
    else
    if (pkEntry->IsFloat())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
    }
    else
    if (pkEntry->IsPoint2())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    }
    else
    if (pkEntry->IsPoint3())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        ms_kD3DVector4[uiOperatorNum].z = pfData[2];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    }
    else
    if (pkEntry->IsPoint4())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        ms_kD3DVector4[uiOperatorNum].z = pfData[2];
        ms_kD3DVector4[uiOperatorNum].w = pfData[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    }
    else
    if (pkEntry->IsMatrix3())
    {
        ms_kD3DMat[uiOperatorNum]._11 = pfData[0];
        ms_kD3DMat[uiOperatorNum]._12 = pfData[1];
        ms_kD3DMat[uiOperatorNum]._13 = pfData[2];
        ms_kD3DMat[uiOperatorNum]._14 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._21 = pfData[3];
        ms_kD3DMat[uiOperatorNum]._22 = pfData[4];
        ms_kD3DMat[uiOperatorNum]._23 = pfData[5];
        ms_kD3DMat[uiOperatorNum]._24 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._31 = pfData[6];
        ms_kD3DMat[uiOperatorNum]._32 = pfData[7];
        ms_kD3DMat[uiOperatorNum]._33 = pfData[8];
        ms_kD3DMat[uiOperatorNum]._34 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._41 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._42 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._43 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._44 = 1.0f;
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    }
    else
    if (pkEntry->IsMatrix4())
    {
        ms_kD3DMat[uiOperatorNum]._11 = pfData[ 0];
        ms_kD3DMat[uiOperatorNum]._12 = pfData[ 1];
        ms_kD3DMat[uiOperatorNum]._13 = pfData[ 2];
        ms_kD3DMat[uiOperatorNum]._14 = pfData[ 3];
        ms_kD3DMat[uiOperatorNum]._21 = pfData[ 4];
        ms_kD3DMat[uiOperatorNum]._22 = pfData[ 5];
        ms_kD3DMat[uiOperatorNum]._23 = pfData[ 6];
        ms_kD3DMat[uiOperatorNum]._24 = pfData[ 7];
        ms_kD3DMat[uiOperatorNum]._31 = pfData[ 8];
        ms_kD3DMat[uiOperatorNum]._32 = pfData[ 9];
        ms_kD3DMat[uiOperatorNum]._33 = pfData[10];
        ms_kD3DMat[uiOperatorNum]._34 = pfData[11];
        ms_kD3DMat[uiOperatorNum]._41 = pfData[12];
        ms_kD3DMat[uiOperatorNum]._42 = pfData[13];
        ms_kD3DMat[uiOperatorNum]._43 = pfData[14];
        ms_kD3DMat[uiOperatorNum]._44 = pfData[15];
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    }
    else
    if (pkEntry->IsColor())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        ms_kD3DVector4[uiOperatorNum].z = pfData[2];
        ms_kD3DVector4[uiOperatorNum].w = pfData[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
unsigned int NiD3DSCM_Pixel::SetupAttributeConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiPropertyState* pkState, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
    if (pkGeometry == NULL)
        return NISHADERERR_UNKNOWN;

    // Grab the attribue from the geometry and set it
    NiExtraData* pkExtra = 
        pkGeometry->GetExtraData(pkEntry->GetKey());
    if (!pkExtra)
        return NID3DERR_ENTRYNOTFOUND;

    unsigned int uiStartReg = pkEntry->GetShaderRegister();
    const void* pvData = MapAttributeValue(pkEntry, pkExtra);

    if (pkEntry->IsUnsignedInt())
    {
        ms_kD3DVector4[uiOperatorNum].x = (float)*((unsigned int*)pvData);
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
    }
    else
    if (pkEntry->IsFloat())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
    }
    else
    if (pkEntry->IsPoint2())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    }
    else
    if (pkEntry->IsPoint3())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        ms_kD3DVector4[uiOperatorNum].z = ((float*)pvData)[2];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    }
    else
    if (pkEntry->IsPoint4())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        ms_kD3DVector4[uiOperatorNum].z = ((float*)pvData)[2];
        ms_kD3DVector4[uiOperatorNum].w = ((float*)pvData)[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    }
    else
    if (pkEntry->IsMatrix3())
    {
        ms_kD3DMat[uiOperatorNum]._11 = ((float*)pvData)[0];
        ms_kD3DMat[uiOperatorNum]._12 = ((float*)pvData)[1];
        ms_kD3DMat[uiOperatorNum]._13 = ((float*)pvData)[2];
        ms_kD3DMat[uiOperatorNum]._14 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._21 = ((float*)pvData)[3];
        ms_kD3DMat[uiOperatorNum]._22 = ((float*)pvData)[4];
        ms_kD3DMat[uiOperatorNum]._23 = ((float*)pvData)[5];
        ms_kD3DMat[uiOperatorNum]._24 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._31 = ((float*)pvData)[6];
        ms_kD3DMat[uiOperatorNum]._32 = ((float*)pvData)[7];
        ms_kD3DMat[uiOperatorNum]._33 = ((float*)pvData)[8];
        ms_kD3DMat[uiOperatorNum]._34 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._41 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._42 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._43 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._44 = 1.0f;
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    }
    else
    if (pkEntry->IsMatrix4())
    {
        ms_kD3DMat[uiOperatorNum]._11 = ((float*)pvData)[ 0];
        ms_kD3DMat[uiOperatorNum]._12 = ((float*)pvData)[ 1];
        ms_kD3DMat[uiOperatorNum]._13 = ((float*)pvData)[ 2];
        ms_kD3DMat[uiOperatorNum]._14 = ((float*)pvData)[ 3];
        ms_kD3DMat[uiOperatorNum]._21 = ((float*)pvData)[ 4];
        ms_kD3DMat[uiOperatorNum]._22 = ((float*)pvData)[ 5];
        ms_kD3DMat[uiOperatorNum]._23 = ((float*)pvData)[ 6];
        ms_kD3DMat[uiOperatorNum]._24 = ((float*)pvData)[ 7];
        ms_kD3DMat[uiOperatorNum]._31 = ((float*)pvData)[ 8];
        ms_kD3DMat[uiOperatorNum]._32 = ((float*)pvData)[ 9];
        ms_kD3DMat[uiOperatorNum]._33 = ((float*)pvData)[10];
        ms_kD3DMat[uiOperatorNum]._34 = ((float*)pvData)[11];
        ms_kD3DMat[uiOperatorNum]._41 = ((float*)pvData)[12];
        ms_kD3DMat[uiOperatorNum]._42 = ((float*)pvData)[13];
        ms_kD3DMat[uiOperatorNum]._43 = ((float*)pvData)[14];
        ms_kD3DMat[uiOperatorNum]._44 = ((float*)pvData)[15];
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    }
    else
    if (pkEntry->IsColor())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        ms_kD3DVector4[uiOperatorNum].z = ((float*)pvData)[2];
        ms_kD3DVector4[uiOperatorNum].w = ((float*)pvData)[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
unsigned int NiD3DSCM_Pixel::SetupGlobalConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    unsigned int uiPass)
{
    return SetupConstantConstantValue(uiOperatorNum, pkEntry, uiPass);
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::PerformOperatorMultiply(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            D3DXMatrixMultiply(&ms_kD3DMatResult, &ms_kD3DMat[0], 
                &ms_kD3DMat[1]);
            if (bInverse)
            {
                D3DXMatrixInverse(&ms_kD3DMatResult, 0, 
                    &ms_kD3DMatResult);
            }
            if (bTranspose)
            {
                D3DXMatrixTranspose(&ms_kD3DMatResult,
                    &ms_kD3DMatResult);
            }
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry, 
                &ms_kD3DMatResult))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DMatResult = ms_kD3DMat[0] * 
                ms_kD3DVector4[1].x;
            if (bInverse)
            {
                D3DXMatrixInverse(&ms_kD3DMatResult, 0, 
                    &ms_kD3DMatResult);
            }
            if (bTranspose)
            {
                D3DXMatrixTranspose(&ms_kD3DMatResult,
                    &ms_kD3DMatResult);
            }
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DMatResult))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            D3DXVec4Transform(&ms_kD3DVector4Result,
                &ms_kD3DVector4[1], &ms_kD3DMat[0]);
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            D3DXVec4Transform(&ms_kD3DVector4Result,
                &ms_kD3DVector4[0], &ms_kD3DMat[1]);
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            D3DXVec4Scale(&ms_kD3DVector4Result, 
                &ms_kD3DVector4[0], ms_kD3DVector4[1].x);
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x * ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y * ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z * ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w * ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::PerformOperatorDivide(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DMatResult = ms_kD3DMat[0] / ms_kD3DVector4[1].x;
            if (bInverse)
            {
                D3DXMatrixInverse(&ms_kD3DMatResult, 0, 
                    &ms_kD3DMatResult);
            }
            if (bTranspose)
            {
                D3DXMatrixTranspose(&ms_kD3DMatResult,
                    &ms_kD3DMatResult);
            }
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DMatResult))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            D3DXVec4Scale(&ms_kD3DVector4Result, 
                &ms_kD3DVector4[0], 1.0f / ms_kD3DVector4[1].x);
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x / ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y / ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z / ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w / ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::PerformOperatorAdd(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result = ms_kD3DVector4[0] + 
                ms_kD3DVector4[1];
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[1].x + ms_kD3DVector4[0].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[1].y + ms_kD3DVector4[0].x;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[1].z + ms_kD3DVector4[0].x;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[1].w + ms_kD3DVector4[0].x;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result.x =  
                ms_kD3DVector4[0].x + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y =  
                ms_kD3DVector4[0].y + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.z =  
                ms_kD3DVector4[0].z + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.w =  
                ms_kD3DVector4[0].w + ms_kD3DVector4[1].x;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y + ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z + ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w + ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Pixel::PerformOperatorSubtract(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result = ms_kD3DVector4[0] - 
                ms_kD3DVector4[1];
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result.x =  
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y =  
                ms_kD3DVector4[0].y - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.z =  
                ms_kD3DVector4[0].z - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.w =  
                ms_kD3DVector4[0].w - ms_kD3DVector4[1].x;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y - ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z - ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w - ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetPixelShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}
//---------------------------------------------------------------------------

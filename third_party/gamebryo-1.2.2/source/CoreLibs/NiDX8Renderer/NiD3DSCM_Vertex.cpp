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

#include "NiD3DSCM_Vertex.h"
#include "NiD3DRendererHeaders.h"
#include "NiD3DShaderFactory.h"
#include <NiMaterialProperty.h>
#include <NiFloatExtraData.h>

//---------------------------------------------------------------------------
NiD3DShaderConstantMap::PredefinedMapping 
    NiD3DSCM_Vertex::ms_akPredefinedMappings[] = 
{
    PredefinedMapping(SCMV_DEF_INVALID, "Invalid"),
    PredefinedMapping(SCMV_DEF_PROJ, "Proj"),
    PredefinedMapping(SCMV_DEF_PROJ, "Projection"),
    PredefinedMapping(SCMV_DEF_INVPROJ, "InvProj"),
    PredefinedMapping(SCMV_DEF_INVPROJ, "InvProjection"),
    PredefinedMapping(SCMV_DEF_VIEW, "View"),
    PredefinedMapping(SCMV_DEF_INVVIEW, "InvView"),
    PredefinedMapping(SCMV_DEF_WORLD, "World"),
    PredefinedMapping(SCMV_DEF_INVWORLD, "InvWorld"),
    PredefinedMapping(SCMV_DEF_WORLDVIEW, "WorldView"),
    PredefinedMapping(SCMV_DEF_INVWORLDVIEW, "InvWorldView"),
    PredefinedMapping(SCMV_DEF_VIEWPROJ, "ViewProj"),
    PredefinedMapping(SCMV_DEF_VIEWPROJ, "ViewProjection"),
    PredefinedMapping(SCMV_DEF_INVVIEWPROJ, "InvViewProj"),
    PredefinedMapping(SCMV_DEF_INVVIEWPROJ, "InvViewProjection"),
    PredefinedMapping(SCMV_DEF_WORLDVIEWPROJ, "WorldViewProj"),
    PredefinedMapping(SCMV_DEF_WORLDVIEWPROJ, "WorldViewProjection"),
    PredefinedMapping(SCMV_DEF_INVWORLDVIEWPROJ, "InvWorldViewProj"),
    PredefinedMapping(SCMV_DEF_INVWORLDVIEWPROJ, "InvWorldViewProjection"),
    PredefinedMapping(SCMV_DEF_PROJ_T, "ProjTranspose"),
    PredefinedMapping(SCMV_DEF_PROJ_T, "ProjectionTranspose"),
    PredefinedMapping(SCMV_DEF_INVPROJ_T, "InvProjTranspose"),
    PredefinedMapping(SCMV_DEF_INVPROJ_T, "InvProjectionTranspose"),
    PredefinedMapping(SCMV_DEF_VIEW_T, "ViewTranspose"),
    PredefinedMapping(SCMV_DEF_INVVIEW_T, "InvViewTranspose"),
    PredefinedMapping(SCMV_DEF_WORLD_T, "WorldTranspose"),
    PredefinedMapping(SCMV_DEF_INVWORLD_T, "InvWorldTranspose"),
    PredefinedMapping(SCMV_DEF_WORLDVIEW_T, "WorldViewTranspose"),
    PredefinedMapping(SCMV_DEF_INVWORLDVIEW_T, "InvWorldViewTranspose"),
    PredefinedMapping(SCMV_DEF_VIEWPROJ_T, "ViewProjTranspose"),
    PredefinedMapping(SCMV_DEF_VIEWPROJ_T, "ViewProjectionTranspose"),
    PredefinedMapping(SCMV_DEF_INVVIEWPROJ_T, "InvViewProjTranspose"),
    PredefinedMapping(SCMV_DEF_INVVIEWPROJ_T, "InvViewProjectionTranspose"),
    PredefinedMapping(SCMV_DEF_WORLDVIEWPROJ_T, "WorldViewProjTranspose"),
    PredefinedMapping(SCMV_DEF_WORLDVIEWPROJ_T, 
        "WorldViewProjectionTranspose"),
    PredefinedMapping(SCMV_DEF_INVWORLDVIEWPROJ_T, 
        "InvWorldViewProjTranspose"),
    PredefinedMapping(SCMV_DEF_INVWORLDVIEWPROJ_T, 
        "InvWorldViewProjectionTranspose"),
    // Matrix palette skinning values
    PredefinedMapping(SCMV_DEF_SKINWORLDVIEW, "SkinWorldView"), 
    PredefinedMapping(SCMV_DEF_INVSKINWORLDVIEW, "InvSkinWorldView"), 
    PredefinedMapping(SCMV_DEF_SKINWORLDVIEW_T, "SkinWorldViewTranspose"), 
    PredefinedMapping(SCMV_DEF_INVSKINWORLDVIEW_T, 
        "InvSkinWorldViewTranspose"), 
    PredefinedMapping(SCMV_DEF_SKINWORLDVIEWPROJ, "SkinWorldViewProj"), 
    PredefinedMapping(SCMV_DEF_SKINWORLDVIEWPROJ, "SkinWorldViewProjection"), 
    PredefinedMapping(SCMV_DEF_INVSKINWORLDVIEWPROJ, "InvSkinWorldViewProj"), 
    PredefinedMapping(SCMV_DEF_INVSKINWORLDVIEWPROJ, 
        "InvSkinWorldViewProjection"), 
    PredefinedMapping(SCMV_DEF_SKINWORLDVIEWPROJ_T, 
        "SkinWorldViewProjTranspose"), 
    PredefinedMapping(SCMV_DEF_SKINWORLDVIEWPROJ_T, 
        "SkinWorldViewProjectionTranspose"), 
    PredefinedMapping(SCMV_DEF_INVSKINWORLDVIEWPROJ_T, 
        "InvSkinWorldViewProjTranspose"), 
    PredefinedMapping(SCMV_DEF_INVSKINWORLDVIEWPROJ_T, 
        "InvSkinWorldViewProjectionTranspose"), 
    // Bone matrices
    PredefinedMapping(SCMV_DEF_BONE_MATRIX_3, "BoneMatrix3"),
    PredefinedMapping(SCMV_DEF_BONE_MATRIX_4, "BoneMatrix4"),
    PredefinedMapping(SCMV_DEF_SKINBONE_MATRIX_3, "SkinBoneMatrix3"),
    PredefinedMapping(SCMV_DEF_SKINBONE_MATRIX_4, "SkinBoneMatrix4"),
    // Texture transform matrices
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMBASE, "TexTransformBase"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMBASE, "InvTexTransformBase"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMBASE_T, 
        "TexTransformBaseTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMBASE_T, 
        "InvTexTransformBaseTranspose"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMDARK, "TexTransformDark"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMDARK, "InvTexTransformDark"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMDARK_T, 
        "TexTransformDarkTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMDARK_T, 
        "InvTexTransformDarkTranspose"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMDETAIL, "TexTransformDetail"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMDETAIL, 
        "InvTexTransformDetail"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMDETAIL_T, 
        "TexTransformDetailTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMDETAIL_T, 
        "InvTexTransformDetailTranspose"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMGLOSS, "TexTransformGloss"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMGLOSS, "InvTexTransformGloss"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMGLOSS_T, 
        "TexTransformGlossTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMGLOSS_T, 
        "InvTexTransformGlossTranspose"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMGLOW, "TexTransformGlow"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMGLOW, "InvTexTransformGlow"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMGLOW_T, 
        "TexTransformGlowTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMGLOW_T, 
        "InvTexTransformGlowTranspose"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMBUMP, "TexTransformBump"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMBUMP, "InvTexTransformBump"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMBUMP_T, 
        "TexTransformBumpTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMBUMP_T, 
        "InvTexTransformBumpTranspose"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMDECAL, "TexTransformDecal"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMDECAL, "InvTexTransformDecal"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMDECAL_T, 
        "TexTransformDecalTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMDECAL_T, 
        "InvTexTransformDecalTranspose"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMSHADER, "TexTransformShader"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMSHADER, 
        "InvTexTransformShader"),
    PredefinedMapping(SCMV_DEF_TEXTRANSFORMSHADER_T, 
        "TexTransformShaderTranspose"),
    PredefinedMapping(SCMV_DEF_INVTEXTRANSFORMSHADER_T, 
        "InvTexTransformShaderTranspose"),
    // Lights
    PredefinedMapping(SCMV_DEF_LIGHT_POS_WS, "LightPosWS"),
    PredefinedMapping(SCMV_DEF_LIGHT_DIR_WS, "LightDirWS"),
    PredefinedMapping(SCMV_DEF_LIGHT_POS_OS, "LightPosOS"),
    PredefinedMapping(SCMV_DEF_LIGHT_DIR_OS, "LightDirOS"),
    PredefinedMapping(SCMV_DEF_MATERIAL_DIFFUSE, "MaterialDiffuse"),
    PredefinedMapping(SCMV_DEF_MATERIAL_DIFFUSE, "Diffuse"),
    PredefinedMapping(SCMV_DEF_MATERIAL_AMBIENT, "MaterialAmbient"),
    PredefinedMapping(SCMV_DEF_MATERIAL_AMBIENT, "Ambient"),
    PredefinedMapping(SCMV_DEF_MATERIAL_SPECULAR, "MaterialSpecular"),
    PredefinedMapping(SCMV_DEF_MATERIAL_SPECULAR, "Specular"),
    PredefinedMapping(SCMV_DEF_MATERIAL_EMISSIVE, "MaterialEmissive"),
    PredefinedMapping(SCMV_DEF_MATERIAL_POWER, "MaterialPower"),
    PredefinedMapping(SCMV_DEF_MATERIAL_POWER, "SpecularPower"),
    PredefinedMapping(SCMV_DEF_EYE_POS, "EyePos"),
    PredefinedMapping(SCMV_DEF_EYE_DIR, "EyeDir"),
    PredefinedMapping(SCMV_DEF_CONSTS_TAYLOR_SIN, "TaylorSin"),
    PredefinedMapping(SCMV_DEF_CONSTS_TAYLOR_COS, "TaylorCos"),
    PredefinedMapping(SCMV_DEF_CONSTS_TIME, "time"),
    PredefinedMapping(SCMV_DEF_CONSTS_SINTIME, "sin_time"),
    PredefinedMapping(SCMV_DEF_CONSTS_COSTIME, "cos_time"),
    PredefinedMapping(SCMV_DEF_CONSTS_TANTIME, "tan_time"),
    PredefinedMapping(SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME, 
        "time_sin_cos_tan")
};

unsigned int NiD3DSCM_Vertex::ms_uiNumMappings = 
    sizeof(ms_akPredefinedMappings)/sizeof(*ms_akPredefinedMappings); 

//---------------------------------------------------------------------------
NiD3DSCM_Vertex::NiD3DSCM_Vertex(NiD3DRenderer* pkRenderer) :
    NiD3DShaderConstantMap(pkRenderer)
{
}
//---------------------------------------------------------------------------
NiD3DSCM_Vertex::~NiD3DSCM_Vertex()
{
}
//---------------------------------------------------------------------------
bool NiD3DSCM_Vertex::ParseKeyName(const char* pszOrigName, 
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
bool NiD3DSCM_Vertex::LookUpPredefinedMapping(const char* pszMapping,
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
    NiD3DSCM_Vertex::LookUpPredefinedMappingType(unsigned int uiMappingID, 
    unsigned int uiNumRegisters)
{
    switch (uiMappingID)
    {
    case SCMV_DEF_PROJ:
    case SCMV_DEF_INVPROJ:
    case SCMV_DEF_VIEW:
    case SCMV_DEF_INVVIEW:
    case SCMV_DEF_WORLD:
    case SCMV_DEF_INVWORLD:
    case SCMV_DEF_WORLDVIEW:
    case SCMV_DEF_INVWORLDVIEW:
    case SCMV_DEF_VIEWPROJ:
    case SCMV_DEF_INVVIEWPROJ:
    case SCMV_DEF_WORLDVIEWPROJ:
    case SCMV_DEF_INVWORLDVIEWPROJ:
    case SCMV_DEF_PROJ_T:
    case SCMV_DEF_INVPROJ_T:
    case SCMV_DEF_VIEW_T:
    case SCMV_DEF_INVVIEW_T:
    case SCMV_DEF_WORLD_T:
    case SCMV_DEF_INVWORLD_T:
    case SCMV_DEF_WORLDVIEW_T:
    case SCMV_DEF_INVWORLDVIEW_T:
    case SCMV_DEF_VIEWPROJ_T:
    case SCMV_DEF_INVVIEWPROJ_T:
    case SCMV_DEF_WORLDVIEWPROJ_T:
    case SCMV_DEF_INVWORLDVIEWPROJ_T:
        if (uiNumRegisters == 3)
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
        else
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_SKINWORLDVIEW:
    case SCMV_DEF_INVSKINWORLDVIEW:
    case SCMV_DEF_SKINWORLDVIEW_T:
    case SCMV_DEF_INVSKINWORLDVIEW_T:
    case SCMV_DEF_SKINWORLDVIEWPROJ:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ:
    case SCMV_DEF_SKINWORLDVIEWPROJ_T:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ_T:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_BONE_MATRIX_3:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;

    case SCMV_DEF_BONE_MATRIX_4:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_SKINBONE_MATRIX_3:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;

    case SCMV_DEF_SKINBONE_MATRIX_4:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_TEXTRANSFORMBASE:
    case SCMV_DEF_INVTEXTRANSFORMBASE:
    case SCMV_DEF_TEXTRANSFORMBASE_T:
    case SCMV_DEF_INVTEXTRANSFORMBASE_T:
    case SCMV_DEF_TEXTRANSFORMDARK:
    case SCMV_DEF_INVTEXTRANSFORMDARK:
    case SCMV_DEF_TEXTRANSFORMDARK_T:
    case SCMV_DEF_INVTEXTRANSFORMDARK_T:
    case SCMV_DEF_TEXTRANSFORMDETAIL:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL:
    case SCMV_DEF_TEXTRANSFORMDETAIL_T:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL_T:
    case SCMV_DEF_TEXTRANSFORMGLOSS:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS:
    case SCMV_DEF_TEXTRANSFORMGLOSS_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS_T:
    case SCMV_DEF_TEXTRANSFORMGLOW:
    case SCMV_DEF_INVTEXTRANSFORMGLOW:
    case SCMV_DEF_TEXTRANSFORMGLOW_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOW_T:
    case SCMV_DEF_TEXTRANSFORMBUMP:
    case SCMV_DEF_INVTEXTRANSFORMBUMP:
    case SCMV_DEF_TEXTRANSFORMBUMP_T:
    case SCMV_DEF_INVTEXTRANSFORMBUMP_T:
    case SCMV_DEF_TEXTRANSFORMDECAL:
    case SCMV_DEF_INVTEXTRANSFORMDECAL:
    case SCMV_DEF_TEXTRANSFORMDECAL_T:
    case SCMV_DEF_INVTEXTRANSFORMDECAL_T:
    case SCMV_DEF_TEXTRANSFORMSHADER:
    case SCMV_DEF_INVTEXTRANSFORMSHADER:
    case SCMV_DEF_TEXTRANSFORMSHADER_T:
    case SCMV_DEF_INVTEXTRANSFORMSHADER_T:
        if (uiNumRegisters == 3)
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
        else
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_LIGHT_POS_WS:
    case SCMV_DEF_LIGHT_DIR_WS:
    case SCMV_DEF_LIGHT_POS_OS:
    case SCMV_DEF_LIGHT_DIR_OS:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;

    case SCMV_DEF_MATERIAL_DIFFUSE:
    case SCMV_DEF_MATERIAL_AMBIENT:
    case SCMV_DEF_MATERIAL_SPECULAR:
    case SCMV_DEF_MATERIAL_EMISSIVE:
    case SCMV_DEF_MATERIAL_POWER:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;

    case SCMV_DEF_EYE_POS:
    case SCMV_DEF_EYE_DIR:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;

    case SCMV_DEF_CONSTS_TAYLOR_SIN:
    case SCMV_DEF_CONSTS_TAYLOR_COS:
    case SCMV_DEF_CONSTS_TIME:           // RenderMonkey
    case SCMV_DEF_CONSTS_SINTIME:
    case SCMV_DEF_CONSTS_COSTIME:
    case SCMV_DEF_CONSTS_TANTIME:
    case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType 
    NiD3DSCM_Vertex::LookUpPredefinedMappingType(const char* pszMapping)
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
NiD3DError NiD3DSCM_Vertex::SetupPredefinedEntry(
    NiD3DShaderConstantMapEntry* pkEntry)
{
    // Look up the key.
    bool bFound = false;
    PredefinedMapping* pkMapping = 0;

    unsigned int uiRegCount = 4;
    unsigned int uiMappingID;

    if (!LookUpPredefinedMapping(pkEntry->GetKey(), uiMappingID, uiRegCount))
        return NID3DERR_INVALIDMAPPING;
    
    NiShaderAttributeDesc::AttributeType eAttribType = 
        LookUpPredefinedMappingType(uiMappingID, uiRegCount);
    unsigned int uiFlags = pkEntry->GetFlags();
    uiFlags &= ~NiD3DShaderConstantMapEntry::GetAttributeMask();
    uiFlags |= NiD3DShaderConstantMapEntry::GetAttributeFlags(eAttribType);
    pkEntry->SetFlags(uiFlags);

    if (uiMappingID != 0)
    {
        if (uiMappingID < SCMV_DEF_MATRIXTYPE_COUNT)
        {
            if ((uiMappingID == SCMV_DEF_BONE_MATRIX_3) ||
                (uiMappingID == SCMV_DEF_SKINBONE_MATRIX_3))
            {
                // Determine the register count from the bone count
                unsigned int uiBoneCount = (pkEntry->GetExtra() &
                    0xffff0000) >> 16;
                pkEntry->SetRegisterCount(uiBoneCount * 3);
            }
            else
            if ((uiMappingID == SCMV_DEF_BONE_MATRIX_4) ||
                (uiMappingID == SCMV_DEF_SKINBONE_MATRIX_4))
            {
                // Determine the register count from the bone count
                unsigned int uiBoneCount = (pkEntry->GetExtra() &
                    0xffff0000) >> 16;
                pkEntry->SetRegisterCount(uiBoneCount * 4);
            }
            else
            if ((uiMappingID == SCMV_DEF_SKINWORLDVIEW) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEW) ||
                (uiMappingID == SCMV_DEF_SKINWORLDVIEW_T) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEW_T) ||
                (uiMappingID == SCMV_DEF_SKINWORLDVIEWPROJ) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEWPROJ) ||
                (uiMappingID == SCMV_DEF_SKINWORLDVIEWPROJ_T) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                // We are NOT allowing the reg count to be selected on 
                // these!
                pkEntry->SetRegisterCount(4);
            }
            else
            {
                pkEntry->SetRegisterCount(uiRegCount);
            }
        }

        // FOUND IT!
        pkEntry->SetInternal(uiMappingID);

        switch (uiMappingID)
        {
            // Constants
            // We will just set these.
        case SCMV_DEF_CONSTS_TAYLOR_SIN:
            pkEntry->SetData(sizeof(D3DVECTOR4), sizeof(D3DVECTOR4), 
                (void*)&ms_vTaylorSin, false);
            break;
        case SCMV_DEF_CONSTS_TAYLOR_COS:
            pkEntry->SetData(sizeof(D3DVECTOR4), sizeof(D3DVECTOR4), 
                (void*)&ms_vTaylorCos, false);
            break;
        }
        bFound = true;
    }

    if (!bFound)
        return NID3DERR_INVALIDMAPPING;

    return NISHADERERR_OK;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Vertex::SetDefinedConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
    NiD3DError eResult = NISHADERERR_OK;
    unsigned int uiInternal = pkEntry->GetInternal();
    switch (uiInternal)
    {
        // Transformations
    case SCMV_DEF_PROJ:
    case SCMV_DEF_INVPROJ:
    case SCMV_DEF_PROJ_T:
    case SCMV_DEF_INVPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVPROJ) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_PROJ_T) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = m_pkD3DRenderer->GetD3DProj();

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_VIEW:
    case SCMV_DEF_INVVIEW:
    case SCMV_DEF_VIEW_T:
    case SCMV_DEF_INVVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEW) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEW_T) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = m_pkD3DRenderer->GetD3DView();

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_WORLD:
    case SCMV_DEF_INVWORLD:
    case SCMV_DEF_WORLD_T:
    case SCMV_DEF_INVWORLD_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLD) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLD_T) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = *(m_pkD3DRenderer->GetD3DWorld());
            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_WORLDVIEW:
    case SCMV_DEF_INVWORLDVIEW:
    case SCMV_DEF_WORLDVIEW_T:
    case SCMV_DEF_INVWORLDVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEW) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEW_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(m_pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DMat = kD3DWorld * kD3DView;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_VIEWPROJ:
    case SCMV_DEF_INVVIEWPROJ:
    case SCMV_DEF_VIEWPROJ_T:
    case SCMV_DEF_INVVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();
            D3DXALIGNEDMATRIX kD3DMat = kD3DView * kD3DProj;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_WORLDVIEWPROJ:
    case SCMV_DEF_INVWORLDVIEWPROJ:
    case SCMV_DEF_WORLDVIEWPROJ_T:
    case SCMV_DEF_INVWORLDVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(m_pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();
            D3DXALIGNEDMATRIX kD3DWorldView = kD3DWorld * kD3DView;
            D3DXALIGNEDMATRIX kD3DMat = kD3DWorldView * kD3DProj;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
        // Bone matrices
    case SCMV_DEF_SKINWORLDVIEW:
    case SCMV_DEF_INVSKINWORLDVIEW:
    case SCMV_DEF_SKINWORLDVIEW_T:
    case SCMV_DEF_INVSKINWORLDVIEW_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            D3DXALIGNEDMATRIX kD3DMat = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEW) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_SKINWORLDVIEW_T) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the View part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();

            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DView);

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_SKINWORLDVIEWPROJ:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ:
    case SCMV_DEF_SKINWORLDVIEWPROJ_T:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            D3DXALIGNEDMATRIX kD3DMat = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_SKINWORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the ViewProjection part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();

            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DView);
            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DProj);

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_BONE_MATRIX_3:
    case SCMV_DEF_SKINBONE_MATRIX_3:
        {
            // Set the bone matrices - we are assuming they were already
            // updated in the PreProcessPipeline or UpdatePipeline call.
            if (!pkSkin)
                break;

            assert(pkPartition);

            float* pfBoneMatrices = (float*)(pkSkin->GetBoneMatrices());
            assert(pfBoneMatrices);

            // We need to re-map the bone matrices here.
            unsigned int uiBMRegs = pkSkin->GetBoneMatrixRegisters();
            assert(uiBMRegs == 3);

            if (!pkShaderProgram->SetVertexShaderConstantArray(pkEntry,
                pfBoneMatrices, pkPartition->m_usBones, uiBMRegs,
                pkPartition->m_pusBones))
            {
                eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case SCMV_DEF_BONE_MATRIX_4:
    case SCMV_DEF_SKINBONE_MATRIX_4:
        {
            // Set the bone matrices - we are assuming they were already
            // updated in the PreProcessPipeline or UpdatePipeline call.
            // We are going to set them in one fell swoop
            if (!pkSkin)
                break;

            assert(pkPartition);

            float* pfBoneMatrices = (float*)(pkSkin->GetBoneMatrices());
            assert(pfBoneMatrices);

            // We need to re-map the bone matrices here.
            // This will be more costly than the 1 partition case!
            unsigned int uiRegister = pkEntry->GetShaderRegister();
            unsigned int uiBMRegs = pkSkin->GetBoneMatrixRegisters();
            assert(uiBMRegs == 4);

            if (!pkShaderProgram->SetVertexShaderConstantArray(pkEntry, 
                pfBoneMatrices, pkPartition->m_usBones, uiBMRegs,
                pkPartition->m_pusBones))
            {
                eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
        // Texture transforms
    case SCMV_DEF_TEXTRANSFORMBASE:
    case SCMV_DEF_INVTEXTRANSFORMBASE:
    case SCMV_DEF_TEXTRANSFORMBASE_T:
    case SCMV_DEF_INVTEXTRANSFORMBASE_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBaseMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBASE_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDARK:
    case SCMV_DEF_INVTEXTRANSFORMDARK:
    case SCMV_DEF_TEXTRANSFORMDARK_T:
    case SCMV_DEF_INVTEXTRANSFORMDARK_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDARK_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDETAIL:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL:
    case SCMV_DEF_TEXTRANSFORMDETAIL_T:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDetailMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDETAIL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOSS:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS:
    case SCMV_DEF_TEXTRANSFORMGLOSS_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlossMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOSS_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOW:
    case SCMV_DEF_INVTEXTRANSFORMGLOW:
    case SCMV_DEF_TEXTRANSFORMGLOW_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOW_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlowMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOW_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMBUMP:
    case SCMV_DEF_INVTEXTRANSFORMBUMP:
    case SCMV_DEF_TEXTRANSFORMBUMP_T:
    case SCMV_DEF_INVTEXTRANSFORMBUMP_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBUMP_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDECAL:
    case SCMV_DEF_INVTEXTRANSFORMDECAL:
    case SCMV_DEF_TEXTRANSFORMDECAL_T:
    case SCMV_DEF_INVTEXTRANSFORMDECAL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDecalMap(pkEntry->GetExtra());
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDECAL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMSHADER:
    case SCMV_DEF_INVTEXTRANSFORMSHADER:
    case SCMV_DEF_TEXTRANSFORMSHADER_T:
    case SCMV_DEF_INVTEXTRANSFORMSHADER_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                NiTexturingProperty::Map* pkShaderMap = 
                    pkTexProp->GetShaderMap(pkEntry->GetExtra());
                if (pkShaderMap)
                {
                    NiTextureTransform* pkTextureTransform = 
                        pkShaderMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMSHADER_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
        // Lighting
    case SCMV_DEF_LIGHT_POS_WS:
    case SCMV_DEF_LIGHT_DIR_WS:
    case SCMV_DEF_LIGHT_POS_OS:
    case SCMV_DEF_LIGHT_DIR_OS:
        break;
        // Materials
    case SCMV_DEF_MATERIAL_DIFFUSE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetDiffuseColor().r;
                kColor.y = pkMaterial->GetDiffuseColor().g;
                kColor.z = pkMaterial->GetDiffuseColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
                    &kColor))
                {
                   eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_AMBIENT:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetAmbientColor().r;
                kColor.y = pkMaterial->GetAmbientColor().g;
                kColor.z = pkMaterial->GetAmbientColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_SPECULAR:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetSpecularColor().r;
                kColor.y = pkMaterial->GetSpecularColor().g;
                kColor.z = pkMaterial->GetSpecularColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_EMISSIVE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetEmittance().r;
                kColor.y = pkMaterial->GetEmittance().g;
                kColor.z = pkMaterial->GetEmittance().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_POWER:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetShineness();
                kColor.y = pkMaterial->GetShineness();
                kColor.z = pkMaterial->GetShineness();
                kColor.w = pkMaterial->GetShineness();

                if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
        // Eye
    case SCMV_DEF_EYE_POS:
    case SCMV_DEF_EYE_DIR:
        break;
        // Constants
    case SCMV_DEF_CONSTS_TAYLOR_SIN:
    case SCMV_DEF_CONSTS_TAYLOR_COS:
        // Just set the data
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry))
            eResult = NID3DERR_SETCONSTANTFAILED;
        break;
        // Time
    case SCMV_DEF_CONSTS_TIME:
    case SCMV_DEF_CONSTS_SINTIME:
    case SCMV_DEF_CONSTS_COSTIME:
    case SCMV_DEF_CONSTS_TANTIME:
    case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        {
            // Grab the attribue from the geometry and set it
            NiFloatExtraData* pkFloatED = 
                (NiFloatExtraData*)pkGeometry->GetExtraData(
                    NiD3DShaderConstantMap::ms_pcTimeExtraDataName);
            if (!pkFloatED)
            {
                // Flag this error
                eResult = NID3DERR_ENTRYNOTFOUND;
            }

            float fTime = pkFloatED->GetValue();
            float afData[4];

            switch (uiInternal)
            {
            case SCMV_DEF_CONSTS_TIME:
                {
                    afData[0] = fTime;
                    afData[1] = fTime;
                    afData[2] = fTime;
                    afData[3] = fTime;
                }
                break;
            case SCMV_DEF_CONSTS_SINTIME:
                {
                    float fSin = sinf(fTime);
                    afData[0] = fSin;
                    afData[1] = fSin;
                    afData[2] = fSin;
                    afData[3] = fSin;
                }
                break;
            case SCMV_DEF_CONSTS_COSTIME:
                {
                    float fCos = cosf(fTime);
                    afData[0] = fCos;
                    afData[1] = fCos;
                    afData[2] = fCos;
                    afData[3] = fCos;
                }
                break;
            case SCMV_DEF_CONSTS_TANTIME:
                {
                    float fTan = tanf(fTime);
                    afData[0] = fTan;
                    afData[1] = fTan;
                    afData[2] = fTan;
                    afData[3] = fTan;
                }
                break;
            case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
                {
                    afData[0] = fTime;
                    afData[1] = sinf(fTime);
                    afData[2] = cosf(fTime);
                    afData[3] = tanf(fTime);
                }
                break;
            default:
                assert(!"Time set --> Invalid case!");
                return NID3DERR_ENTRYNOTFOUND;
            }

            if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, afData))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    }

    return eResult;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Vertex::SetConstantConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    unsigned int uiPass)
{
    // Just set the data
    const void* pvData = MapConstantValue(pkEntry);
    if (!pvData)
        return NISHADERERR_UNKNOWN;

    if (pkShaderProgram->SetVertexShaderConstant(pkEntry, pvData))
        return NISHADERERR_OK;
    else
        return NID3DERR_SETCONSTANTFAILED;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Vertex::SetAttributeConstant(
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

    // Attempt to get the extra data for this attribute from the cache
    // rather than using strcmp.
    NiExtraData* pkExtra = 0;
    if (pkExtraData)
    {
        NiSCMExtraData* pkShaderData = 
            (NiSCMExtraData*)pkExtraData;
        pkExtra = pkShaderData->GetNextEntry(pkEntry->GetShaderRegister(),
            uiPass, NiSCMExtraData::VERTEX, bGlobal);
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
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, pvValue, 4))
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
        // Bools and ints have already been mapped to floats if necessary
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, pvValue))
            return NID3DERR_SETCONSTANTFAILED;
    }
    else if (pkEntry->IsMatrix3())
    {
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, pvValue, 3))
            return NID3DERR_SETCONSTANTFAILED;
    }
    else if (pkEntry->IsTexture())
    {
        // Textures are hooked up when setting the sampler states
    }

    return NISHADERERR_OK;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Vertex::SetGlobalConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    unsigned int uiPass)
{
    NiD3DError eResult = NISHADERERR_OK;
    if (pkEntry->IsBool())
    {
#if defined(_DX9)
        // The data is only a single bool...
        ms_bMappingValue = *((bool*)pkEntry->GetDataSource());
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#endif //#if defined(_DX9)
    }
    else if (pkEntry->IsUnsignedInt())
    {
        // The data is only a single unsigned int...
#if defined(_DX9)
        ms_aiMappingValue[0] = *((const int*)pkEntry->GetDataSource());
        ms_aiMappingValue[1] = ms_aiMappingValue[0];
        ms_aiMappingValue[2] = ms_aiMappingValue[0];
        ms_aiMappingValue[3] = ms_aiMappingValue[0];

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_mMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsMatrix4())
    {
        // Data is a 4x4 matrix
        
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            pkEntry->GetDataSource()))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }

    return eResult;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Vertex::SetOperatorConstant(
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

    if ((eType1 == 
        NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED) ||
        (eType2 == 
        NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED))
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
unsigned int NiD3DSCM_Vertex::SetupDefinedConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiPropertyState* pkState, const NiTransform& kWorld, 
    const NiBound& kWorldBound)
{
    unsigned int uiInternal = pkEntry->GetInternal();
    switch (uiInternal)
    {
        // Transformations
    case SCMV_DEF_PROJ:
    case SCMV_DEF_INVPROJ:
    case SCMV_DEF_PROJ_T:
    case SCMV_DEF_INVPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVPROJ) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_PROJ_T) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bTrans = true;
            }
            
            ms_kD3DMat[uiOperatorNum] = m_pkD3DRenderer->GetD3DProj();

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_VIEW:
    case SCMV_DEF_INVVIEW:
    case SCMV_DEF_VIEW_T:
    case SCMV_DEF_INVVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEW) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEW_T) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bTrans = true;
            }
            
            ms_kD3DMat[uiOperatorNum] = m_pkD3DRenderer->GetD3DView();

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_WORLD:
    case SCMV_DEF_INVWORLD:
    case SCMV_DEF_WORLD_T:
    case SCMV_DEF_INVWORLD_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLD) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLD_T) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bTrans = true;
            }
            
            ms_kD3DMat[uiOperatorNum] = *(m_pkD3DRenderer->GetD3DWorld());
            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_WORLDVIEW:
    case SCMV_DEF_INVWORLDVIEW:
    case SCMV_DEF_WORLDVIEW_T:
    case SCMV_DEF_INVWORLDVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEW) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEW_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(m_pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            ms_kD3DMat[uiOperatorNum] = kD3DWorld * kD3DView;

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_VIEWPROJ:
    case SCMV_DEF_INVVIEWPROJ:
    case SCMV_DEF_VIEWPROJ_T:
    case SCMV_DEF_INVVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();
            ms_kD3DMat[uiOperatorNum] = kD3DView * kD3DProj;

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_WORLDVIEWPROJ:
    case SCMV_DEF_INVWORLDVIEWPROJ:
    case SCMV_DEF_WORLDVIEWPROJ_T:
    case SCMV_DEF_INVWORLDVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(m_pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();
            D3DXALIGNEDMATRIX kD3DWorldView = kD3DWorld * kD3DView;
            ms_kD3DMat[uiOperatorNum] = kD3DWorldView * kD3DProj;

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
        // Bone matrices
    case SCMV_DEF_SKINWORLDVIEW:
    case SCMV_DEF_INVSKINWORLDVIEW:
    case SCMV_DEF_SKINWORLDVIEW_T:
    case SCMV_DEF_INVSKINWORLDVIEW_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            ms_kD3DMat[uiOperatorNum] = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEW) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_SKINWORLDVIEW_T) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the View part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();

            D3DXMatrixMultiply(&ms_kD3DMat[uiOperatorNum], 
                &ms_kD3DMat[uiOperatorNum], &kD3DView);

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_SKINWORLDVIEWPROJ:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ:
    case SCMV_DEF_SKINWORLDVIEWPROJ_T:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            ms_kD3DMat[uiOperatorNum] = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_SKINWORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the ViewProjection part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();

            D3DXMatrixMultiply(&ms_kD3DMat[uiOperatorNum], 
                &ms_kD3DMat[uiOperatorNum], &kD3DView);
            D3DXMatrixMultiply(&ms_kD3DMat[uiOperatorNum], 
                &ms_kD3DMat[uiOperatorNum], &kD3DProj);

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_BONE_MATRIX_3:
    case SCMV_DEF_SKINBONE_MATRIX_3:
    case SCMV_DEF_BONE_MATRIX_4:
    case SCMV_DEF_SKINBONE_MATRIX_4:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Texture transforms
    case SCMV_DEF_TEXTRANSFORMBASE:
    case SCMV_DEF_INVTEXTRANSFORMBASE:
    case SCMV_DEF_TEXTRANSFORMBASE_T:
    case SCMV_DEF_INVTEXTRANSFORMBASE_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBaseMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBASE_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDARK:
    case SCMV_DEF_INVTEXTRANSFORMDARK:
    case SCMV_DEF_TEXTRANSFORMDARK_T:
    case SCMV_DEF_INVTEXTRANSFORMDARK_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDARK_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDETAIL:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL:
    case SCMV_DEF_TEXTRANSFORMDETAIL_T:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDetailMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDETAIL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOSS:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS:
    case SCMV_DEF_TEXTRANSFORMGLOSS_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlossMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOSS_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOW:
    case SCMV_DEF_INVTEXTRANSFORMGLOW:
    case SCMV_DEF_TEXTRANSFORMGLOW_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOW_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlowMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOW_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMBUMP:
    case SCMV_DEF_INVTEXTRANSFORMBUMP:
    case SCMV_DEF_TEXTRANSFORMBUMP_T:
    case SCMV_DEF_INVTEXTRANSFORMBUMP_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBUMP_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDECAL:
    case SCMV_DEF_INVTEXTRANSFORMDECAL:
    case SCMV_DEF_TEXTRANSFORMDECAL_T:
    case SCMV_DEF_INVTEXTRANSFORMDECAL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDecalMap(pkEntry->GetExtra());
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDECAL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMSHADER:
    case SCMV_DEF_INVTEXTRANSFORMSHADER:
    case SCMV_DEF_TEXTRANSFORMSHADER_T:
    case SCMV_DEF_INVTEXTRANSFORMSHADER_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                NiTexturingProperty::Map* pkShaderMap = 
                    pkTexProp->GetShaderMap(pkEntry->GetExtra());
                if (pkShaderMap)
                {
                    NiTextureTransform* pkTextureTransform = 
                        pkShaderMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMSHADER_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }

        // Lighting
    case SCMV_DEF_LIGHT_POS_WS:
    case SCMV_DEF_LIGHT_DIR_WS:
    case SCMV_DEF_LIGHT_POS_OS:
    case SCMV_DEF_LIGHT_DIR_OS:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Materials
    case SCMV_DEF_MATERIAL_DIFFUSE:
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
    case SCMV_DEF_MATERIAL_AMBIENT:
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
    case SCMV_DEF_MATERIAL_SPECULAR:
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
    case SCMV_DEF_MATERIAL_EMISSIVE:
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
    case SCMV_DEF_MATERIAL_POWER:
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
        // Eye
    case SCMV_DEF_EYE_POS:
    case SCMV_DEF_EYE_DIR:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Constants
    case SCMV_DEF_CONSTS_TAYLOR_SIN:
    case SCMV_DEF_CONSTS_TAYLOR_COS:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Time
    case SCMV_DEF_CONSTS_TIME:
    case SCMV_DEF_CONSTS_SINTIME:
    case SCMV_DEF_CONSTS_COSTIME:
    case SCMV_DEF_CONSTS_TANTIME:
    case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        {
            // Grab the attribute from the geometry and set it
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
            case SCMV_DEF_CONSTS_TIME:
                {
                    ms_kD3DVector4[uiOperatorNum].x = fTime;
                    ms_kD3DVector4[uiOperatorNum].y = fTime;
                    ms_kD3DVector4[uiOperatorNum].z = fTime;
                    ms_kD3DVector4[uiOperatorNum].w = fTime;
                }
                break;
            case SCMV_DEF_CONSTS_SINTIME:
                {
                    float fSin = sinf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fSin;
                    ms_kD3DVector4[uiOperatorNum].y = fSin;
                    ms_kD3DVector4[uiOperatorNum].z = fSin;
                    ms_kD3DVector4[uiOperatorNum].w = fSin;
                }
                break;
            case SCMV_DEF_CONSTS_COSTIME:
                {
                    float fCos = cosf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fCos;
                    ms_kD3DVector4[uiOperatorNum].y = fCos;
                    ms_kD3DVector4[uiOperatorNum].z = fCos;
                    ms_kD3DVector4[uiOperatorNum].w = fCos;
                }
                break;
            case SCMV_DEF_CONSTS_TANTIME:
                {
                    float fTan = tanf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fTan;
                    ms_kD3DVector4[uiOperatorNum].y = fTan;
                    ms_kD3DVector4[uiOperatorNum].z = fTan;
                    ms_kD3DVector4[uiOperatorNum].w = fTan;
                }
                break;
            case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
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

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;;
}
//---------------------------------------------------------------------------
unsigned int NiD3DSCM_Vertex::SetupConstantConstantValue(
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
unsigned int NiD3DSCM_Vertex::SetupAttributeConstantValue(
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
unsigned int NiD3DSCM_Vertex::SetupGlobalConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    unsigned int uiPass)
{
    return SetupConstantConstantValue(uiOperatorNum, pkEntry, uiPass);
}
//---------------------------------------------------------------------------
NiD3DError NiD3DSCM_Vertex::PerformOperatorMultiply(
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry, 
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
                ms_kD3DVector4[0].x * ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y * ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z * ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w * ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
NiD3DError NiD3DSCM_Vertex::PerformOperatorDivide(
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
NiD3DError NiD3DSCM_Vertex::PerformOperatorAdd(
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
NiD3DError NiD3DSCM_Vertex::PerformOperatorSubtract(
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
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
void NiD3DSCM_Vertex::SetupTextureTransformMatrix(D3DXMATRIX& kResult, 
    const NiMatrix3* pkTexMatrix, bool bInv, bool bTrans)
{
    if (pkTexMatrix)
    {
        kResult._11 = pkTexMatrix->GetEntry( 0,0 ); 
        kResult._21 = pkTexMatrix->GetEntry( 0,1 ); 
        kResult._31 = 0.0f; 
        kResult._41 = pkTexMatrix->GetEntry( 0,2 ); 
        kResult._12 = pkTexMatrix->GetEntry( 1,0 ); 
        kResult._22 = pkTexMatrix->GetEntry( 1,1 ); 
        kResult._32 = 0.0f; 
        kResult._42 = pkTexMatrix->GetEntry( 1,2 ); 
        kResult._13 = kResult._23 = 
            kResult._33 = kResult._43 = 0.0f; 
        kResult._14 = kResult._24 = 
            kResult._34 = kResult._44 = 0.0f;

        if (bInv)
            D3DXMatrixInverse(&kResult, 0, &kResult);
        if (bTrans)
            D3DXMatrixTranspose(&kResult, &kResult);
    }
    else
    {
        D3DXMatrixIdentity(&kResult);
    }
}
//---------------------------------------------------------------------------

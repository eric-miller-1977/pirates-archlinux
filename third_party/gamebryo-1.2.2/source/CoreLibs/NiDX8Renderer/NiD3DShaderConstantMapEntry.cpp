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

#include "NiD3DShaderConstantMapEntry.h"

NiShaderAttributeDesc::AttributeType 
    NiD3DShaderConstantMapEntry::ms_aeAttribType[
    NiShaderAttributeDesc::ATTRIB_TYPE_COUNT];

unsigned char NiD3DShaderConstantMapEntry::ms_aucAttribFlags[
    NiShaderAttributeDesc::ATTRIB_TYPE_COUNT];

bool NiD3DShaderConstantMapEntry::ms_bTableInitialized = false;

//---------------------------------------------------------------------------
void NiD3DShaderConstantMapEntry::InitializeTable()
{
    // Keep this updated as new attribute types are added!
    ms_aeAttribType[0x00] = NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    ms_aeAttribType[0x01] = NiShaderAttributeDesc::ATTRIB_TYPE_BOOL;
    ms_aeAttribType[0x02] = NiShaderAttributeDesc::ATTRIB_TYPE_STRING;
    ms_aeAttribType[0x03] = NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
    ms_aeAttribType[0x04] = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
    ms_aeAttribType[0x05] = NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    ms_aeAttribType[0x06] = NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    ms_aeAttribType[0x07] = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    ms_aeAttribType[0x08] = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    ms_aeAttribType[0x09] = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    ms_aeAttribType[0x0A] = NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
    ms_aeAttribType[0x0B] = NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE;
    ms_aeAttribType[0x0C] = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT8;
    ms_aeAttribType[0x0D] = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT12;

    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED]   = 0x00;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_BOOL]        = 0x01;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_STRING]      = 0x02;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT] = 0x03;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT]       = 0x04;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_POINT2]      = 0x05;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_POINT3]      = 0x06;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_POINT4]      = 0x07;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3]     = 0x08;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4]     = 0x09;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_COLOR]       = 0x0A;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE]     = 0x0B;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT8]      = 0x0C;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT12]     = 0x0D;

    ms_bTableInitialized = true; 
}
//---------------------------------------------------------------------------


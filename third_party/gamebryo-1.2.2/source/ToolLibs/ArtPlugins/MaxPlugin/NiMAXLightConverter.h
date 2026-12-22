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

#ifndef NIMAXLIGHTCONVERTER_H
#define NIMAXLIGHTCONVERTER_H

#include "NiMAX.h"
#include "NiTHash.h"
#include "NiMAXConverter.h"

//---------------------------------------------------------------------------
class NiMAXLightConverter
{
public:
    NiMAXLightConverter(TimeValue kAnimStart, TimeValue kAnimEnd);
    ~NiMAXLightConverter() {};

    int Convert(Object* pkObj, 
                NiNode* pkCurNode, 
                INode* pkMaxNode,
                ScaleInfo* pkParentScale);
    int ConvertAmbientLight(Interface* pkIntf, NiNode* pkRoot);

    static void SetConvertLights(bool bConvertLights)
                    { ms_bConvertLights = bConvertLights; }
    static bool GetConvertLights() { return ms_bConvertLights; }

    int Finish(Interface *pIntf, NiNode *pRoot);

    static void Init();
    static void Shutdown();

private:
    static int ConvertDefaultLights(NiNode* pkRoot);
    NiTextureEffect* CreateNiTextureEffect(
               TimeValue kAnimStart,
               TimeValue kAnimEnd,
               GenLight* pkGL,
               LightState& kLState,
               Texmap* pkTexMap,
               NiTextureEffect::TextureType eType);

    int ReallyConvert(Object* pkObj, 
                      NiNode* pkCurNode, 
                      INode* pkMaxNode,
                      Interface* pkIntf,
                      TimeValue kAnimStart,
                      TimeValue kAnimEnd,
                      NiNode* pkRoot,
                      ScaleInfo* pkParentScale);

    class LightInfo 
    {
    public:
        Object* pkObj;
        NiNode* pkCurNode;
        INode* pkMaxNode;
        ScaleInfo kScale;
    };

    TimeValue m_kAnimStart, m_kAnimEnd;

    enum         { NUM_DEF_LIGHTS = 2 };

    static const NiPoint3 ms_akDefaultLightDirs[NUM_DEF_LIGHTS];
    static bool ms_bConvertLights;
    static NiTPointerList<LightInfo *> ms_kLightList;

    static void *ms_pvUserData;
};
//---------------------------------------------------------------------------

#endif

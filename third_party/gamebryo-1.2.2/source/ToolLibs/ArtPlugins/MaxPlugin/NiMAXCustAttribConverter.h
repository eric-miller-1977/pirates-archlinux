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

#ifndef NIMAXCUSTATTRIBCONVERTER_H
#define NIMAXCUSTATTRIBCONVERTER_H

#include "NiMAX.h"
#include "NiMAXConverter.h"
#include "NiMAXUV.h"
class CustAttrib;

//---------------------------------------------------------------------------
class NiMAXCustAttribConverter
{
public:
    NiMAXCustAttribConverter(TimeValue animStart, TimeValue animEnd);
    ~NiMAXCustAttribConverter();

    static void Init();
    static void Shutdown();
    
    void Convert(Animatable *obj, NiObjectNET* pkNiObj, bool bIgnoreStandardCAs, 
        NiTexturingProperty* pkTexProp = NULL, NiMAXUV* pkNiMAXUV =NULL);

    bool ConvertParamBlock(IParamBlock2* pkParamBlock, NiObjectNET* pkNiObj, 
        NiTexturingProperty* pkTexProp = NULL, NiMAXUV* pkNiMAXUV =NULL);

    static void GetUVInfo(Mtl* pkMaterial, TimeValue kAnimStart,
        NiMAXUV*& pkNiMAXUV, int iAttrId, bool bFirstMulti = true);

    bool ConvertTexmap(Texmap* pkTm, NiTexture::FormatPrefs& kPrefs, 
        unsigned int& uiSizeDivideBy, NiTArray<NiString>*& pkFilenames, 
        bool& bExternalImages, bool& bOrignalImages, bool& bOrignalImagesVRAM, 
        NiTexturingProperty::FilterMode& eFilterMode, 
        NiPixelFormat& ePixelFormat, bool bImageHasAlpha);

protected:
#if MAX_RELEASE >= 4000
    NiExtraData* ConvertFloatAttrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertNodeAttrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertStringAttrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertColorAttrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertPoint3Attrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
#if MAX_RELEASE >= 6000
    NiExtraData* ConvertPoint4Attrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertFRGBAAttrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
#endif
    NiExtraData* ConvertMatrix3Attrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertIntAttrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertBoolAttrib(IParamBlock2* pkParamBlock, int iIndex, 
        NiObjectNET* pkObj, int& iIncrement); 
    NiExtraData* ConvertFloatTabAttrib(IParamBlock2* pkParamBlock, int iIndex,
        NiObjectNET* pkObj, int& iIncrement);
	NiExtraData* ConvertIntTabAttrib(IParamBlock2* pkParamBlock, int iIndex,
		NiObjectNET* pkObj, int& iIncrement);
	NiExtraData* ConvertStringTabAttrib(IParamBlock2* pkParamBlock, int iIndex,
		NiObjectNET* pkObj, int& iIncrement);
    NiExtraData* ConvertTexMapAttrib(IParamBlock2* pkParamBlock, int iIndex,
        NiObjectNET* pkObj, NiTexturingProperty*& pkTexProp, NiMAXUV* pkNiMAXUV, 
        int& iIncrement);


    bool ConvertTextureExportCA(CustAttrib * pkAttribute, NiTexture::FormatPrefs& kPrefs, 
        unsigned int& uiSizeDivideBy, bool& bExternalImages, 
        bool& bOrignalImages, bool& bOrignalImagesVRAM, NiTexturingProperty::FilterMode& eFilterMode, 
        NiPixelFormat& ePixelFormat, bool bImageHasAlpha);
    bool ConvertMipMapPyramidCA(CustAttrib * pkAttribute,  NiTexture::FormatPrefs& kPrefs, 
        NiTArray<NiString>*& pkFilenames);
#endif

    TimeValue m_kAnimStart;
    TimeValue m_kAnimEnd;

protected:
    void CreateColorCustAttribAnimator(Control *pColorCont, Control *pAlphaCont, 
        NiObjectNET* pkObj, NiColorExtraData* pkColorED);

    static bool IsStandardCA(const char* pcString);
};

//---------------------------------------------------------------------------

#endif

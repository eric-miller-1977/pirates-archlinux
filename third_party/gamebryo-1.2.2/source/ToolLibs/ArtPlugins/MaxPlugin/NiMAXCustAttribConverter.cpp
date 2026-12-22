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

#include "MaxImmerse.h"
#include "NiMAXCustAttribConverter.h"
#include "NiMAXAnimationConverter.h"
#include "NiMAXTextureConverter.h"

#if MAX_RELEASE >= 4000
#include <custattrib.h>
#include <icustattribcontainer.h>
#endif

#define NUM_STANDARD_CAS 9
const char * gs_acStdCANames[NUM_STANDARD_CAS] =
{
    "PrecacheGeometrySettings",
    "PrecacheGeometryCA",
    "ParticleSystemCA",
    "ParticleSystemSettings",
    "Viewport Manager",
    "DirectX Manager",
    "mental ray: material custom attribute",
    "mental ray: Indirect Illumination custom attribute",
    "mental ray: light shader custom attribute"
};

#define NI_NEAREST 0
#define NI_LINEAR 1
#define NI_OFF 2
//---------------------------------------------------------------------------
bool IsValidName(TCHAR* pcStr)
{
    int iLen = strlen(pcStr);
    if ( iLen == 0) 
        return false;

    for (int ui = 0; ui < iLen; ui++)
    {
        if (pcStr[ui] >= 'a' && pcStr[ui] <= 'z')
            continue;
        else if (pcStr[ui] >= 'A' && pcStr[ui] <= 'Z')
            continue;
        else if (pcStr[ui] >= '1' && pcStr[ui] <= '9')
            continue;
        else if (pcStr[ui] == '0')
            continue;
        else if (pcStr[ui] == ' ')
            continue;
        else if (pcStr[ui] == '\t')
            continue;
        else if (pcStr[ui] == '_')
            continue;
        else if (pcStr[ui] == '-')
            continue;
        else
            return false;
    }
    return true;
}
//---------------------------------------------------------------------------
void NiMAXCustAttribConverter::GetUVInfo(Mtl* pkMaterial, TimeValue kAnimStart,
    NiMAXUV*& pkNiMAXUV, int iAttrId, bool bFirstMulti)
{
    if (!pkNiMAXUV)
        pkNiMAXUV = new NiMAXUV(kAnimStart);
    
    if (pkMaterial == NULL)
        return;

    pkNiMAXUV->SetAttrId(iAttrId);

    ICustAttribContainer* cc = pkMaterial->GetCustAttribContainer();
    if ( cc ) 
    {
        int num_attribs = cc->GetNumCustAttribs();
        CustAttrib * pkAttribute = NULL;
        IParamBlock2* pkParamBlock = NULL;

        bool bIgnoreStandardCAs = true;
        for (int attrib = 0; attrib < num_attribs; attrib ++ )
        {
            pkAttribute = (CustAttrib *) cc->GetCustAttrib( attrib );
            if (pkAttribute)
            {
                CHECK_MEMORY();
                if (bIgnoreStandardCAs && IsStandardCA(pkAttribute->GetName()))
                    continue;
                NiOutputDebugString("GetUVInfo Cust Attrib:");
                NiOutputDebugString(pkAttribute->GetName());
                NiOutputDebugString("\n");
                Class_ID cId = pkAttribute->ClassID();
                pkParamBlock = pkAttribute->GetParamBlock(0);

                ParamBlockDesc2 *pd = pkParamBlock->GetDesc();
                int num_params = pkParamBlock->NumParams();

                int param_type;
                NiExtraDataPtr spExtraData = NULL;

                for ( int i = 0 ; i < num_params; i++ )
                {
                    param_type = 
                        pkParamBlock->GetParameterType( i );

                    if (TYPE_TEXMAP == param_type)
                    {
                        ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();

                        if (!pkParamDesc)
                            return;

                        ParamDef& kTexmapParamDef = 
                            pkParamDesc->GetParamDef(pkParamDesc->IndextoID(i));
                        
                        Texmap* Texmap_value;
                        Interval valid_interval;
                        BOOL retrievedTexmap = false;
                        TCHAR* value_name = NULL;   
                        retrievedTexmap = pkParamBlock->GetValue ( i, 
                            0 , Texmap_value, valid_interval );
                        if (retrievedTexmap)
                            pkNiMAXUV->Convert(Texmap_value);
                    }
                }
                CHECK_MEMORY();

            }
        }
    }

}

//---------------------------------------------------------------------------
void AssignFlipController(NiFlipController* pkFlipper, 
    NiTexturingProperty* pkTex, NiTexturingProperty::ShaderMap* pkMap)
{
    if (pkFlipper)
    {
        pkFlipper->SetTarget(pkTex);
        pkFlipper->SetAffectedMap(pkMap);
    }
}
//---------------------------------------------------------------------------
NiMAXCustAttribConverter::NiMAXCustAttribConverter(TimeValue animStart, 
    TimeValue animEnd)
{
    m_kAnimStart = animStart;
    m_kAnimEnd = animEnd;
}

//---------------------------------------------------------------------------
NiMAXCustAttribConverter::~NiMAXCustAttribConverter()
{
}
//---------------------------------------------------------------------------
void NiMAXCustAttribConverter::Init()
{
}

//---------------------------------------------------------------------------
void NiMAXCustAttribConverter::Shutdown()
{
}

//---------------------------------------------------------------------------
#if MAX_RELEASE < 4000

void NiMAXCustAttribConverter::Convert(Animatable *obj, NiObjectNET* pkNiObj)
{
    return;
}

#else


//---------------------------------------------------------------------------
void NiMAXCustAttribConverter::Convert(Animatable *obj, NiObjectNET* pkNiObj,
    bool bIgnoreStandardCAs, NiTexturingProperty* pkTexProp, NiMAXUV* pkNiMAXUV)
{

    if (obj && obj->SuperClassID() == GEN_DERIVOB_CLASS_ID)
    {
        IDerivedObject* pkDerived = (IDerivedObject*) obj;
        for (int i = 0; i < pkDerived->NumModifiers(); i++)
        {
            Modifier* pkMod = pkDerived->GetModifier(i);
            if (pkMod)
            {            
                Convert(pkMod, pkNiObj, bIgnoreStandardCAs, pkTexProp, pkNiMAXUV);
            }
        }

        Object* pkObjRef = pkDerived->GetObjRef();
        if (pkObjRef != obj)
        {            
            Convert(pkObjRef, pkNiObj, bIgnoreStandardCAs, pkTexProp, pkNiMAXUV);
        }

        BaseObject* pkBaseObj = pkDerived->FindBaseObject();
        if (pkBaseObj != obj && pkBaseObj != pkObjRef)
        {            
            Convert(pkBaseObj, pkNiObj, bIgnoreStandardCAs, pkTexProp, pkNiMAXUV);
        }
    }

    /*BaseObject* pkBaseObj = GetObjectInterface(obj);
    if (pkBaseObj)
    {
        pkBaseObj = pkBaseObj->FindBaseObject();
        if (pkBaseObj != obj)
        {            
            Convert(pkBaseObj, pkNiObj, bIgnoreStandardCAs, pkTexProp, pkNiMAXUV);
        }
    }*/

    if (!obj || !pkNiObj)
        return;

    ICustAttribContainer* cc = obj->GetCustAttribContainer();
    if ( cc ) 
    {
        int num_attribs = cc->GetNumCustAttribs();
        CustAttrib * pkAttribute = NULL;

        for (int attrib = 0; attrib < num_attribs; attrib ++ )
        {
            pkAttribute = (CustAttrib *) cc->GetCustAttrib( attrib );
            if (pkAttribute)
            {

                CHECK_MEMORY();
                if (bIgnoreStandardCAs && IsStandardCA(pkAttribute->GetName()))
                    continue;
                Class_ID cId = pkAttribute->ClassID();
                NiOutputDebugString("Converting Cust Attrib:");
                NiOutputDebugString(pkAttribute->GetName());
                NiOutputDebugString("\n");
                        
                for (int iWhichPB = 0; iWhichPB < 
                     pkAttribute->NumParamBlocks(); iWhichPB++)
                {
                    IParamBlock2* pkParamBlock = pkAttribute->GetParamBlock(iWhichPB);
                    if (pkParamBlock != NULL)
                    {
                        if (!ConvertParamBlock(pkParamBlock, pkNiObj, pkTexProp, 
                            pkNiMAXUV))
                        {
                        }
                    }
                }
            }
        }
    }
}

//---------------------------------------------------------------------------
bool NiMAXCustAttribConverter::ConvertParamBlock(IParamBlock2* pkParamBlock, 
    NiObjectNET* pkNiObj, NiTexturingProperty* pkTexProp , 
    NiMAXUV* pkNiMAXUV )
{
    ParamBlockDesc2 *pd = pkParamBlock->GetDesc();
    int num_params = pkParamBlock->NumParams();

    int param_type;
    NiExtraDataPtr spExtraData = NULL;

    for ( int i = 0 ; i < num_params; i++ )
    {
        param_type = 
            pkParamBlock->GetParameterType( i );
        
        switch ( param_type ) 
        {
            case TYPE_INODE:
            {
                spExtraData = ConvertNodeAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
            case TYPE_STRING:
            {
                
                spExtraData = ConvertStringAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
            case TYPE_FLOAT:
            {
                spExtraData = ConvertFloatAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
            case TYPE_INT:
            {
                spExtraData = ConvertIntAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
            case TYPE_RGBA:
            {
                spExtraData = ConvertColorAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
            case TYPE_POINT3:
            {
                spExtraData = ConvertPoint3Attrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
#if MAX_RELEASE >= 6000
            case TYPE_POINT4:
            {
                spExtraData = ConvertPoint4Attrib(pkParamBlock, i, 
                        pkNiObj, i);
                break;
            }
            case TYPE_FRGBA:
            {
                spExtraData = ConvertFRGBAAttrib(pkParamBlock, i, 
                        pkNiObj, i);
                break;
            }
#endif
            case TYPE_BOOL:
            {
                spExtraData = ConvertBoolAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
            case TYPE_FLOAT_TAB:
            {
                spExtraData = ConvertFloatTabAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
            case TYPE_INT_TAB:
            {
                spExtraData = ConvertIntTabAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
            }
			case TYPE_STRING_TAB:
			{
                spExtraData = ConvertStringTabAttrib(pkParamBlock, i, 
                    pkNiObj, i);
                break;
			}
            case TYPE_TEXMAP:
            {
                spExtraData = ConvertTexMapAttrib(pkParamBlock, i, 
                    pkNiObj, pkTexProp, pkNiMAXUV, i);
                break;
            }
            default:
            {
                ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
                TCHAR* pcAttribName = NULL;
                if (pkParamDesc)
                {
                    ParamDef& kParamDef = 
                        pkParamDesc->GetParamDef(pkParamDesc->IndextoID(i));
                    pcAttribName = kParamDef.int_name;
                }

                char acString[1024];
                sprintf(acString, "Unknown Custom Attribute: "
                    "Attribute \"%s\"is of an unknown custom "
                    "attribute type %d.\n", pcAttribName, param_type);
                NILOGWARNING(acString);
                break;
            }
        }
    }
    CHECK_MEMORY();

    return true;
}

//---------------------------------------------------------------------------
bool NiMAXCustAttribConverter::ConvertTexmap(Texmap* pkTm, 
    NiTexture::FormatPrefs& kPrefs, unsigned int& uiSizeDivideBy,
    NiTArray<NiString>*& pkFilenames, bool& bExternalImages, 
    bool& bOriginalImages, bool& bOriginalImagesVRAM,
    NiTexturingProperty::FilterMode& eFilterMode, 
    NiPixelFormat& ePixelFormat, bool bImageHasAlpha)
{
    if (!pkTm)
        return false;

    ICustAttribContainer* cc = pkTm->GetCustAttribContainer();
    if ( cc ) 
    {
        int num_attribs = cc->GetNumCustAttribs();
        CustAttrib * pkAttribute = NULL;

        for (int attrib = 0; attrib < num_attribs; attrib ++ )
        {
            pkAttribute = (CustAttrib *) cc->GetCustAttrib( attrib );
            if (pkAttribute)
            {
                CHECK_MEMORY();
                Class_ID cId = pkAttribute->ClassID();

                if (stricmp(pkAttribute->GetName(), "TextureExport") == 0 || 
                    stricmp(pkAttribute->GetName(), "TextureExportSettings") == 0)
                {
                    if (!ConvertTextureExportCA(pkAttribute, kPrefs, uiSizeDivideBy,
                        bExternalImages, bOriginalImages, bOriginalImagesVRAM, eFilterMode, ePixelFormat,
                        bImageHasAlpha))
                        return false;
                }
                else if (stricmp(pkAttribute->GetName(), "MipMapPyramid") == 0 ||
                    stricmp(pkAttribute->GetName(), "MipMapPyramidSettings") == 0)
                {
                    if (!ConvertMipMapPyramidCA(pkAttribute, kPrefs, pkFilenames))
                        return false;
                }
                else 
                {
                    return false;
                }
            }
        }
    }
    else
    {
        return false;
    }

    return true;
}

//---------------------------------------------------------------------------
bool NiMAXCustAttribConverter::ConvertTextureExportCA(CustAttrib * pkAttribute, 
    NiTexture::FormatPrefs& kPrefs, unsigned int& uiSizeDivideBy, 
    bool& bExternalImages, bool& bOriginalImages, bool& bOriginalImagesVRAM,
    NiTexturingProperty::FilterMode& eFilterMode, 
    NiPixelFormat& ePixelFormat, bool bImageHasAlpha)
{
    /*
    -- from TextureExportCustAttribs.ms
    parameters main rollout:BitmapUI
    ( 
        UseMasterIndexForAll    type:#boolean   animatable:false    default:false
        MasterIndex     type:#integer   animatable:false    default:1       ui:ddlCurrentPlatform
        FinalImageSize  type:#intTab    animatable:false    default:1       tabSizeVariable:false  tabSize:4
        FinalImageQuality type:#intTab  animatable:false    default:2       tabSizeVariable:false  tabSize:4
        FilterMode      type:#intTab    animatable:false    default:1       tabSizeVariable:false  tabSize:4
        MipMapMode      type:#intTab    animatable:false    default:1       tabSizeVariable:false  tabSize:4    
        FileSettings    type:#intTab    animatable:false    default:1       tabSizeVariable:false  tabSize:4
    ) 

    -- Ordering in the tab: 
    --      1) "PC"
    --      2) "Xbox"
    --      3) "Gamecube"
    --      4) "PS2"

    -- Image Quality Options in the Tab:
    --      1)"Image Default"
    --      2)"Use Global Settings"
    --      3)"32 bit (All)"
    --      4)"16 bit (All)"
    --      5)"8 bit Palettized (All)"
    --      6)"4 bit Palettized (PS2)"
    --      7)"DXT1 (PC/Xbox/GC)"
    --      8)"DXT3 (PC/Xbox)"
    --      9)"DXT5 (PC/Xbox)"
    
        "Filter Mode:"          labels:#("Nearest", "Linear") 
        "Mip-Mapping Mode:"     labels:#("Nearest", "Linear", "Off") 

        "Final Pixel Quality:"  labels:#("Image Default", 
                                        "Use Global Settings", 
                                        "32 bit (All)", "16 bit (All)", 
                                        "8 bit Palettized (All)", 
                                        "4 bit Palettized (PS2)", 
                                        "DXT1 (PC/Xbox/GC)", 
                                        "DXT3 (PC/Xbox)", 
                                        "DXT5 (PC/Xbox)")
        "Final Texture Size"    labels:#("Full Size", "Half Size", "Quarter Size") 
        "Texture Export Settings:" labels:#("Use Global Settings", 
                                            "Internal To NIF", 
                                            "External NIF texture", 
                                            "Use Original Images")  
        
    */

    NiDevImageConverter::Platform ePlatform = NiMAXTextureConverter::GetPlatform();
    IParamBlock2* pkParamBlock = pkAttribute->GetParamBlock(0);
    ParamBlockDesc2 *pd = pkParamBlock->GetDesc();
    int num_params = pkParamBlock->NumParams();

    int param_type;
    int iFilterMode;
    int iMipMapMode;
    int iGlobalMasterIndex = 0;

    const int iPC = 0;
    const int iXbox = 1;
    const int iGamecube = 2;
    const int iPS2 = 3;

    bool bUseMasterIndexForAll = false;

    switch(ePlatform)
    {
        case NiDevImageConverter::ANY:    
            iGlobalMasterIndex = iPC;
            break;
        case NiDevImageConverter::PLAYSTATION2:    
            iGlobalMasterIndex = iPS2;
            break;
        case NiDevImageConverter::XBOX:    
            iGlobalMasterIndex = iXbox;
            break;
        case NiDevImageConverter::GAMECUBE:    
            iGlobalMasterIndex = iGamecube;
            break;
    }
    
    for ( int iIndex = 0 ; iIndex < num_params; iIndex++ )
    {
        int iMasterIndex = iGlobalMasterIndex;
        param_type = 
            pkParamBlock->GetParameterType( iIndex );
        
        switch ( param_type ) 
        {
            case TYPE_INT:
            case TYPE_BOOL:
                iMasterIndex = 0;
            case TYPE_INT_TAB:
            {
                ParamBlockDesc2 *pkParamDesc = 
                    pkParamBlock->GetDesc();
                
                if (!pkParamDesc)
                    return NULL;

                ParamDef& kParamDef = 
                    pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

                int int_value;
                Interval valid_interval;
                BOOL retrieved = false;
                retrieved = pkParamBlock->GetValue ( iIndex, 
                    0,  int_value, valid_interval, iMasterIndex);
                if (retrieved)
                {
                    TCHAR* value_name = kParamDef.int_name;
                    if (!IsValidName(value_name))
                        value_name = pkParamBlock->GetLocalName( iIndex );
                    assert(IsValidName(value_name));

                    if (stricmp("UseMasterIndexForAll", value_name) == 0)
                    {
                        bUseMasterIndexForAll = int_value != 0; // true or false
                    }
                    else if (stricmp("MasterIndex", value_name) == 0 && bUseMasterIndexForAll)
                    {
                        iGlobalMasterIndex = int_value;
                    }
                    else if (stricmp("FinalImageSize", value_name) == 0)
                    {
                        if (int_value == 1)
                            uiSizeDivideBy = 1;
                        else if (int_value == 2) // Half size
                            uiSizeDivideBy = 2;
                        else if (int_value == 3) // Quarter size
                            uiSizeDivideBy = 4;
                        else
                            uiSizeDivideBy = 1;
                        
                    }
                    else if (stricmp("FinalImageQuality", value_name) == 0 &&
                        kPrefs.m_ePixelLayout != NiTexture::FormatPrefs::BUMPMAP)
                    {
                        /*
                        const static NiPixelFormat PAL4;
                        const static NiPixelFormat PALA4;
                        const static NiPixelFormat PAL8;
                        const static NiPixelFormat PALA8;
                        const static NiPixelFormat RGB24;
                        const static NiPixelFormat RGBA32;
                        const static NiPixelFormat BUMP16;
                        const static NiPixelFormat BUMPLUMA32;
                        const static NiPixelFormat RGBA16;
                        const static NiPixelFormat BGRA16;
                        */
                        if (int_value == 1) // "Image Default"
                        {                            
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PIX_DEFAULT;
                        }
                        else if (int_value == 3) //"16 bit (All)",
                        {
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
                            if (bImageHasAlpha)
                                ePixelFormat = NiPixelFormat::RGBA32;
                            else
                                ePixelFormat = NiPixelFormat::RGB24;
                        }
                        else if (int_value == 4) //"16 bit (All)",
                        {
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::HIGH_COLOR_16;
                            ePixelFormat = NiPixelFormat::RGBA16;
                        }
                        else if (int_value == 5 && 
                            NiMAXTextureConverter::GetDevImageQuantizerFound()) //"8 bit Palettized (All)",
                        {
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PALETTIZED_8;
                            if (bImageHasAlpha)
                                ePixelFormat = NiPixelFormat::PALA8;
                            else
                                ePixelFormat = NiPixelFormat::PAL8;
                        }
                        else if (int_value == 6 && 
                                ePlatform == NiDevImageConverter::PLAYSTATION2 && 
                                NiMAXTextureConverter::GetDevImageQuantizerFound())  //"4 bit Palettized (PS2)",
                        {
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PALETTIZED_4;
                            if (bImageHasAlpha)
                                ePixelFormat = NiPixelFormat::PAL4;
                            else
                                ePixelFormat = NiPixelFormat::PALA4;

                        }
                        else if (int_value == 7 && 
                                ePlatform != NiDevImageConverter::PLAYSTATION2 && 
                                NiMAXTextureConverter::GetDevImageQuantizerFound()) // "DXT1 (PC/Xbox/GC)", 
                        {
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::COMPRESSED;
                            ePixelFormat = NiPixelFormat(NiPixelFormat::COMPRESS1);
                        }
                        else if (int_value == 8 && 
                                ((ePlatform == NiDevImageConverter::ANY) || 
                                (ePlatform == NiDevImageConverter::XBOX)) && 
                                NiMAXTextureConverter::GetDevImageQuantizerFound()) //"DXT3 (PC/Xbox)"
                        {
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::COMPRESSED;
                            ePixelFormat = NiPixelFormat(NiPixelFormat::COMPRESS3);
                        }
                        else if (int_value == 9 && 
                                ((ePlatform == NiDevImageConverter::ANY) || 
                                (ePlatform == NiDevImageConverter::XBOX)) && 
                                NiMAXTextureConverter::GetDevImageQuantizerFound()) //"DXT5 (PC/Xbox)"
                        {
                            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::COMPRESSED;
                            ePixelFormat = NiPixelFormat(NiPixelFormat::COMPRESS5);
                        }
                        else //"Use Global Settings"
                        {
                            kPrefs.m_ePixelLayout = NiMAXTextureConverter::GetPixelLayout();
                        }
                    }
                    else if (stricmp("FilterMode", value_name) == 0)
                    {
                        iFilterMode = int_value - 1;
                    }
                    else if (stricmp("MipMapMode", value_name) == 0)
                    {
                        iMipMapMode = int_value - 1;
                    }
                    else if (stricmp("FileSettings", value_name) == 0)
                    {
                        if (int_value == 1) // "Use Global Settings"
                        {
                            bExternalImages = NiMAXTextureConverter::GetSaveTexturesSeparately();
                            bOriginalImages = NiMAXTextureConverter::GetUseOrigExt();
                            bOriginalImagesVRAM = NiMAXTextureConverter::GetUseOrigExtVRAM();
                        }
                        else if (int_value == 2) // "Internal To NIF"
                        {
                            bExternalImages = false;
                            bOriginalImages = false;
                            bOriginalImagesVRAM = false;
                        }
                        else if (int_value == 3) // "External NIF texture"
                        {
                            bExternalImages = true;
                            bOriginalImages = false;
                            bOriginalImagesVRAM = false;
                        }
                        else if (int_value == 4) // "Original Images"
                        {
                            bExternalImages = true;
                            bOriginalImages = true;
                            bOriginalImagesVRAM = false;
                        }
                        else if (int_value == 5) // "Original Images VRAM"
                        {
                            bExternalImages = true;
                            bOriginalImages = false;
                            bOriginalImagesVRAM = true;
                        }
                    }
                }
            }

        }
    }


    // If size is divided by one, we can only have internal textures or external nif textures.
    if (uiSizeDivideBy != 1)
    {
        if (bExternalImages == true && bOriginalImages == true)
        {
            // Use the global setting to determine what is best here
            if (NiMAXTextureConverter::GetSaveTexturesSeparately())
            {
                bExternalImages = true; 
                bOriginalImages = false;
            }
            else
            {
                bExternalImages = false;
                bOriginalImages = false;
            }
        }
    }

    // Now that we have the mipmap and the filtermode settings, we can create
    // the appropriate composited NiTexturingProperty::FilterMode
    if (iMipMapMode == NI_NEAREST && iFilterMode == NI_NEAREST)
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
        eFilterMode = NiTexturingProperty::FILTER_NEAREST_MIPNEAREST;
    }
    else if (iMipMapMode == NI_LINEAR && iFilterMode == NI_NEAREST)
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
        eFilterMode = NiTexturingProperty::FILTER_NEAREST_MIPLERP;
    }
    else if (iMipMapMode == NI_OFF && iFilterMode == NI_NEAREST)
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
        eFilterMode = NiTexturingProperty::FILTER_NEAREST;
    }
    else if (iMipMapMode == NI_NEAREST && iFilterMode == NI_LINEAR)
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
        eFilterMode = NiTexturingProperty::FILTER_BILERP_MIPNEAREST;
    }
    else if (iMipMapMode == NI_LINEAR && iFilterMode == NI_LINEAR)
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
        eFilterMode = NiTexturingProperty::FILTER_TRILERP;
    }
    else if (iMipMapMode == NI_OFF && iFilterMode == NI_LINEAR)
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
        eFilterMode = NiTexturingProperty::FILTER_BILERP;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiMAXCustAttribConverter::ConvertMipMapPyramidCA(CustAttrib * pkAttribute, 
    NiTexture::FormatPrefs& kPrefs, NiTArray<NiString>*& pkFilenames)
{
    /*
    -- from MipMapCustAttribs.ms
    parameters MipMapParams rollout:MipMapPyramidUI
    (
        AutoGenMipMaps  type:#boolean   animatable:false    default:true    ui:chkAutoGenMipMap 
        MipMaps         type:#bitmapTab tabSize:11          animatable:false    
    )
    */
    NiDevImageConverter::Platform ePlatform = NiMAXTextureConverter::GetPlatform();
    IParamBlock2* pkParamBlock = pkAttribute->GetParamBlock(0);
    ParamBlockDesc2 *pd = pkParamBlock->GetDesc();
    int num_params = pkParamBlock->NumParams();

    int param_type;
    bool bAutoGenMipMaps = true;

    for ( int iIndex = 0 ; iIndex < num_params; iIndex++ )
    {
        param_type = 
            pkParamBlock->GetParameterType( iIndex );
        
        switch ( param_type ) 
        {
            case TYPE_BOOL:
            {
                ParamBlockDesc2 *pkParamDesc = 
                    pkParamBlock->GetDesc();
                
                if (!pkParamDesc)
                    return NULL;

                ParamDef& kParamDef = 
                    pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));
                
                int int_value;
                Interval valid_interval;
                BOOL retrieved = false;
                retrieved = pkParamBlock->GetValue ( iIndex, 
                    0 , int_value, valid_interval );

                if (retrieved)
                {
                    TCHAR* value_name = kParamDef.int_name;
                    if (!IsValidName(value_name))
                        value_name = pkParamBlock->GetLocalName( iIndex );
                    assert(IsValidName(value_name));

                    bAutoGenMipMaps = int_value ? true : false;
                }
                break;
            }
            case TYPE_BITMAP_TAB:
            {
                ParamBlockDesc2 *pkParamDesc = 
                    pkParamBlock->GetDesc();
                
                if (!pkParamDesc)
                    return NULL;

                ParamDef& kParamDef = 
                    pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));
                
                int iCount = pkParamBlock->Count(pkParamDesc->IndextoID(iIndex));

                if (iCount == 0)
                    break;

                pkFilenames = new NiTArray<NiString>;
                pkFilenames->SetSize(iCount);
                
                IParamBlock2* pkParams = pkParamBlock;
                bool bCompleteChain = false;

                for (int i = 0; i < iCount; i++)
                {
                    PBBitmap* pkBitmap = pkParams->GetBitmap(pkParamDesc->IndextoID(iIndex), 0, i);
                    if (pkBitmap)
                    {
                        const TCHAR* pcFilename = pkBitmap->bi.Name();
                        if (pkBitmap->bi.Width() == 1 && pkBitmap->bi.Height() == 1)
                            bCompleteChain = true;
                        pkFilenames->Add(pcFilename);
                    }
                    else if (!bCompleteChain)
                    {
                        NiOutputDebugString("Incomplete mip-map pyramid found!\n");
                        bAutoGenMipMaps = true;
                        break;
                    }
                    else
                    {
                        break;
                    }
                }

                
                break;
            }
            default:
                return false;
        }
    }

    if (bAutoGenMipMaps && pkFilenames != NULL)
    {
        delete pkFilenames;
        pkFilenames = NULL;
    }

    return true;
}
//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertFloatAttrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    float float_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved = pkParamBlock->GetValue ( iIndex, 
        0 , float_value, valid_interval );

    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        NiFloatExtraDataPtr spFloatAttrib = new NiFloatExtraData(float_value);
        spFloatAttrib->SetName(value_name);
        pkObj->AddExtraData(spFloatAttrib);

        Control * pkControl = pkParamBlock->GetController(iIndex, 0);
        if (pkControl)
        {
            NiMAXAnimationConverter anim(m_kAnimStart, m_kAnimEnd);
                       
            // convert a float animation
            NiInterpolatorPtr spInterp = anim.ConvertFloatAnim(pkControl);

            if (!spInterp)
                return W3D_STAT_OK;
        
            NiKeyBasedInterpolator* pkKeyInterp = NiDynamicCast(NiKeyBasedInterpolator,
                spInterp);

            if (pkKeyInterp && pkKeyInterp->GetKeyCount(0) != 0)
            {
                // Set the ExtraDataName instead of trying to preserve the
                //    ExtraData pointer reference across multiple streams.
                NiFloatExtraDataController* pkController = 
                    new NiFloatExtraDataController(spFloatAttrib->GetName());

                pkKeyInterp->FillDerivedValues(0);
                pkController->SetInterpolator(spInterp);
                pkController->ResetTimeExtrema();
                pkController->SetTarget(pkObj);
    
                NiMAXAnimationConverter::SetORT(pkControl, pkController);
    
                if (NiMAXConverter::GetUseAppTime())
                    pkController->SetAnimType(NiTimeController::APP_TIME);
                else
                    pkController->SetAnimType(NiTimeController::APP_INIT);
   
            }
            

        }

        return spFloatAttrib;
    }
    else
        return NULL;
}

//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertStringAttrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    
    TCHAR* string_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved = pkParamBlock->GetValue ( iIndex, 
        0 , string_value, valid_interval );
    
    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        NiStringExtraDataPtr spStringAttrib = new NiStringExtraData(string_value);
        spStringAttrib->SetName(value_name);
        pkObj->AddExtraData(spStringAttrib);
        return spStringAttrib;
    }
    else
        return NULL;

}

//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertNodeAttrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    
    INode* node_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved = pkParamBlock->GetValue ( iIndex, 
        0 , node_value, valid_interval );
    
    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        unsigned long* pkPointer = new unsigned long[1];
        pkPointer[0] = (unsigned long) node_value;
        NiBinaryExtraDataPtr spBinaryAttrib = new NiBinaryExtraData(sizeof(unsigned long), (char*)(pkPointer));
        spBinaryAttrib->SetName(value_name);
        pkObj->AddExtraData(spBinaryAttrib);
        return spBinaryAttrib;
    }
    else
        return NULL;

}
//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertColorAttrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj,
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    int num_params = pkParamBlock->NumParams();

    if (!pkParamDesc)
        return NULL;

    ParamDef& kColorParamDef = 
        pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));
    ParamDef& kAlphaParamDef = 
        pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex+1));

    
    Color color_value;
    float alpha_value = 255.0f;
    Interval valid_interval;
    BOOL retrievedColor = false;
    BOOL retrievedAlpha = false;
    
    int iAlphaIndex = iIndex + 1;
    retrievedColor = pkParamBlock->GetValue ( iIndex, 
        0 , color_value, valid_interval );

    if (iAlphaIndex < num_params)
    {
        int param_type = pkParamBlock->GetParameterType(iAlphaIndex);
        if (param_type == TYPE_FLOAT)
        {
            retrievedAlpha = pkParamBlock->GetValue ( iAlphaIndex, 
                0 , alpha_value, valid_interval );
        }
    }

    if (retrievedColor)
    {
        TCHAR* value_name = kColorParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        Control * pkColorControl = pkParamBlock->GetController(iIndex, 0);
        

        bool bHasAlpha = false;
        Control * pkAlphaControl = NULL;
        if (retrievedAlpha)
        {
            TCHAR* value_alpha_name = kAlphaParamDef.int_name;
            if (!IsValidName(value_alpha_name))
                value_name = pkParamBlock->GetLocalName( iAlphaIndex );
            pkAlphaControl = pkParamBlock->GetController(iAlphaIndex,0);
            assert(IsValidName(value_alpha_name));

            NiString strColorName = value_name;
            strColorName+= "Alpha";
            if (strColorName == value_alpha_name)
            {
                bHasAlpha = true;
                iIncrement++;
            }
            else
            {
                pkAlphaControl = NULL;
            }
        }

        NiColorExtraDataPtr spColorAttrib;
        if (bHasAlpha)
        {
            NiColorA kColor(color_value.r, color_value.g, 
                color_value.b, alpha_value);
            spColorAttrib = new NiColorExtraData(kColor);
        }
        else
        {
            NiColor kColor(color_value.r, color_value.g, 
                color_value.b);
            spColorAttrib = new NiColorExtraData(kColor);
        }
        spColorAttrib->SetName(value_name);
        pkObj->AddExtraData(spColorAttrib);

        if (pkColorControl || pkAlphaControl)
        {
            CreateColorCustAttribAnimator(pkColorControl, pkAlphaControl, 
                pkObj, spColorAttrib);
        }

        return spColorAttrib;
    }
    else
        return NULL;
}

//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertPoint3Attrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    
    Point3 vector_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved =  pkParamBlock->GetValue ( iIndex, 
        0 , vector_value, valid_interval );

    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        NiPoint3 kVector(vector_value.x, vector_value.y, vector_value.z);
        NiVectorExtraDataPtr spVectorAttrib = new NiVectorExtraData(kVector);
        spVectorAttrib->SetName(value_name);
        pkObj->AddExtraData(spVectorAttrib);
        return spVectorAttrib;
    }
    else
        return NULL;
}
//---------------------------------------------------------------------------
#if MAX_RELEASE >= 6000
NiExtraData* NiMAXCustAttribConverter::ConvertPoint4Attrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));
    
    Point4 vector_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved =  pkParamBlock->GetValue ( iIndex, 
        0 , vector_value, valid_interval );

    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        float fArray[4];
        fArray[0] = vector_value.x;
        fArray[1] = vector_value.y;
        fArray[2] = vector_value.z;
        fArray[3] = vector_value.w;

        NiFloatsExtraDataPtr spFloatsAttrib = new NiFloatsExtraData(4, 
            (const float*) &fArray);
        spFloatsAttrib->SetName(value_name);
        pkObj->AddExtraData(spFloatsAttrib);
        return spFloatsAttrib;
    }
    else
        return NULL;
}

//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertFRGBAAttrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));
    
    Point4 vector_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved =  pkParamBlock->GetValue ( iIndex, 
        0 , vector_value, valid_interval );

    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        NiColorA kColor(vector_value.x, vector_value.y, 
                vector_value.z, vector_value.w);
        NiColorExtraDataPtr spColorAttrib = new NiColorExtraData(kColor);
        spColorAttrib->SetName(value_name);
        pkObj->AddExtraData(spColorAttrib);
        return spColorAttrib;
    }
    else
        return NULL;
}
#endif
//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertMatrix3Attrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    Matrix3 matrix_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved = pkParamBlock->GetValue ( iIndex, 
        0 , matrix_value, valid_interval );
    return NULL;
}

//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertIntAttrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    
    int int_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved = pkParamBlock->GetValue ( iIndex, 
        0 , int_value, valid_interval );
    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        int i = int_value;
        NiIntegerExtraDataPtr spIntAttrib = new NiIntegerExtraData(i);
        spIntAttrib->SetName(value_name);
        pkObj->AddExtraData(spIntAttrib);
        return spIntAttrib;
    }
    else
        return NULL;
}

//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertBoolAttrib(
    IParamBlock2* pkParamBlock, int iIndex, NiObjectNET* pkObj, 
    int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    int int_value;
    Interval valid_interval;
    BOOL retrieved = false;
    retrieved = pkParamBlock->GetValue ( iIndex, 
        0 , int_value, valid_interval );

    if (retrieved)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        bool b = int_value ? true : false;
        NiBooleanExtraDataPtr spIntAttrib = new NiBooleanExtraData(b);
        spIntAttrib->SetName(value_name);
        pkObj->AddExtraData(spIntAttrib);
        return spIntAttrib;
    }
    else
        return NULL;
}
//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertFloatTabAttrib(IParamBlock2* 
    pkParamBlock, int iIndex, NiObjectNET* pkObj, int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    Interval valid_interval;
    BOOL retrieved = true;
    
    int iCount = pkParamBlock->Count(pkParamDesc->IndextoID(iIndex));

    if (iCount == 0)
        return NULL;

    float* pkFloats = new float[iCount];
    IParamBlock2* pkParams = pkParamBlock;

    for (int i = 0; i < iCount; i++)
    {
        retrieved &= pkParams->GetValue ( iIndex, 
            0 , pkFloats[i], valid_interval, i );
    }

	NiFloatsExtraDataPtr spFloatsAttrib;
    if (retrieved && iCount > 0)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        spFloatsAttrib = new NiFloatsExtraData(iCount, 
            pkFloats);
        spFloatsAttrib->SetName(value_name);
        pkObj->AddExtraData(spFloatsAttrib);

        for (int i = 0; i < iCount; i++)
        {
            Control * pkControl = pkParamBlock->GetController(iIndex, i);
            if (pkControl)
            {
                NiMAXAnimationConverter anim(m_kAnimStart, m_kAnimEnd);
                
                // convert a float animation
                NiInterpolatorPtr spInterp = anim.ConvertFloatAnim(pkControl);

                if (!spInterp)
                    return W3D_STAT_OK;
            
                NiKeyBasedInterpolator* pkKeyInterp = NiDynamicCast(NiKeyBasedInterpolator,
                    spInterp);

                if (pkKeyInterp && pkKeyInterp->GetKeyCount(0) != 0)
                {
                    // Set the ExtraDataName instead of trying to preserve the
                    //    ExtraData pointer reference across multiple streams.
                    NiFloatsExtraDataController* pkController = 
                        new NiFloatsExtraDataController(
                        spFloatsAttrib->GetName());

                    pkKeyInterp->FillDerivedValues(0);
                    pkController->SetFloatsExtraDataIndex(i);
                    pkController->SetInterpolator(spInterp);
                    pkController->ResetTimeExtrema();
                    pkController->SetTarget(pkObj);
    
                    NiMAXAnimationConverter::SetORT(pkControl, pkController);
    
                    if (NiMAXConverter::GetUseAppTime())
                        pkController->SetAnimType(NiTimeController::APP_TIME);
                    else
                        pkController->SetAnimType(NiTimeController::APP_INIT);
   
                }
                

            }
        }
    }

    delete [] pkFloats;
    return spFloatsAttrib;
}
//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertIntTabAttrib(IParamBlock2* 
    pkParamBlock, int iIndex, NiObjectNET* pkObj, int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    Interval valid_interval;
    BOOL retrieved = true;
    
    int iCount = pkParamBlock->Count(pkParamDesc->IndextoID(iIndex));

    if (iCount == 0)
        return NULL;

    int* pkInts = new int[iCount];
    IParamBlock2* pkParams = pkParamBlock;

    for (int i = 0; i < iCount; i++)
    {
        retrieved &= pkParams->GetValue ( iIndex, 
            0 , pkInts[i], valid_interval, i );
    }

	NiIntegersExtraDataPtr spIntsAttrib;
    if (retrieved && iCount > 0)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        spIntsAttrib = new NiIntegersExtraData(iCount, 
            pkInts);
        spIntsAttrib->SetName(value_name);
        pkObj->AddExtraData(spIntsAttrib);

    }

    delete [] pkInts;
	return spIntsAttrib;
}
//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertStringTabAttrib(IParamBlock2* 
    pkParamBlock, int iIndex, NiObjectNET* pkObj, int& iIncrement)
{
    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    if (!pkParamDesc)
        return NULL;

    ParamDef& kParamDef = pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));

    Interval valid_interval;
    BOOL retrieved = true;
    
    int iCount = pkParamBlock->Count(pkParamDesc->IndextoID(iIndex));

    if (iCount == 0)
        return NULL;

    TCHAR** pkStrings = new TCHAR*[iCount];
    IParamBlock2* pkParams = pkParamBlock;

    for (int i = 0; i < iCount; i++)
    {
        retrieved &= pkParams->GetValue ( iIndex, 
            0 , pkStrings[i], valid_interval, i );
    }

	NiStringsExtraDataPtr spStringsAttrib;
    if (retrieved && iCount > 0)
    {
        TCHAR* value_name = kParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));

        spStringsAttrib = new NiStringsExtraData(iCount, 
            const_cast<const char**>(pkStrings));
        spStringsAttrib->SetName(value_name);
        pkObj->AddExtraData(spStringsAttrib);

    }

    delete [] pkStrings;
    return spStringsAttrib;
}
//---------------------------------------------------------------------------
NiExtraData* NiMAXCustAttribConverter::ConvertTexMapAttrib(IParamBlock2* 
    pkParamBlock, int iIndex, NiObjectNET* pkObj, NiTexturingProperty*& pkTexProp,
    NiMAXUV* pkNiMAXUV, int& iIncrement)
{

    ParamBlockDesc2 *pkParamDesc = pkParamBlock->GetDesc();
    int num_params = pkParamBlock->NumParams();

    if (!pkParamDesc)
        return NULL;

    ParamDef& kTexmapParamDef = 
        pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex));
    ParamDef& kTexSlotParamDef = 
        pkParamDesc->GetParamDef(pkParamDesc->IndextoID(iIndex+1));

    
    Texmap* Texmap_value;
    int index_value = 0;
    Interval valid_interval;
    BOOL retrievedTexmap = false;
    BOOL retrievedTexSlot = false;
    TCHAR* value_name = NULL;   
    int iIndexTexSlot = iIndex + 1;
    retrievedTexmap = pkParamBlock->GetValue ( iIndex, 
        0 , Texmap_value, valid_interval );

    if (retrievedTexmap)
    {
        value_name = kTexmapParamDef.int_name;
        if (!IsValidName(value_name))
            value_name = pkParamBlock->GetLocalName( iIndex );
        assert(IsValidName(value_name));
    }
    
    if (iIndexTexSlot < num_params)
    {
        int param_type = pkParamBlock->GetParameterType(iIndexTexSlot);
        if (param_type == TYPE_INT)
        {
            TCHAR* value_index_name = kTexSlotParamDef.int_name;
            if (!IsValidName(value_index_name))
                value_name = pkParamBlock->GetLocalName( iIndexTexSlot );
            assert(IsValidName(value_index_name));

            NiString strTexmapName = value_name;
            strTexmapName+= "Index";
            if (strTexmapName == value_index_name)
            {
                retrievedTexSlot = pkParamBlock->GetValue ( iIndexTexSlot, 
                    0 , index_value, valid_interval );
            }
        }
    }

    bool bAutoDelete = false;
    bool bAutoAttach = false;
    if (retrievedTexmap)
    {
        NiTexturingProperty::Map* pkMap = NULL;
        NiTexturingProperty::ShaderMap* pkShaderMap = NULL;
        NiFlipController* pkFlipper = NULL;
        NiTArray<NiTextureTransformControllerPtr> kUVControllers;
        NiTexture::FormatPrefs kPrefs;
        unsigned int uiFlags;
        unsigned int uiWidth;
        unsigned int uiHeight;

        NiMAXTextureConverter kTexConvert(m_kAnimStart, m_kAnimEnd);
        int iReturn = kTexConvert.Convert(Texmap_value, pkMap, pkFlipper,
            kPrefs, uiFlags, uiWidth, uiHeight);

        if (pkMap != NULL && Texmap_value != NULL && pkNiMAXUV != NULL)
            pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kUVControllers, false);
        
        if (pkMap && pkNiMAXUV) // may have been deleted by AssignMapChannel
        {
            if (!pkTexProp)
            {
                pkTexProp = new NiTexturingProperty;
                bAutoAttach = true;
            }

            NiTexture* pkTexture = pkMap->GetTexture();
            unsigned int uiIndex = pkMap->GetTextureIndex();
            NiTexturingProperty::ClampMode eClampMode = pkMap->GetClampMode(); 
            NiTexturingProperty::FilterMode eFilterMode = pkMap->GetFilterMode();
            unsigned int uiID = index_value;

            if (bAutoAttach && NiIsKindOf(NiAVObject, pkObj))
                ((NiAVObject*)pkObj)->AttachProperty(pkTexProp);

            pkShaderMap = new NiTexturingProperty::ShaderMap(pkTexture, 
                uiIndex, eClampMode, eFilterMode, uiID);
            //assert (index_value >= 0)
            if (index_value < 0)
                index_value = 10;

            pkTexProp->SetShaderMap(index_value, pkShaderMap);
            AssignFlipController(pkFlipper, pkTexProp, pkShaderMap);
            pkNiMAXUV->AssignTextureTransformControllers(kUVControllers, 
                pkTexProp, pkShaderMap);
            delete pkMap;
        }
    }
    return NULL;
}
//---------------------------------------------------------------------------
void NiMAXCustAttribConverter::CreateColorCustAttribAnimator(Control *pColorCont,
    Control *pAlphaCont, NiObjectNET* pkObj, NiColorExtraData* pkColorED)
{
    NiPosKey *pMaxPosKeys = NULL;
    unsigned int uiNumMaxPosKeys = 0;
    NiPosKey::KeyType eMaxPosType;
    unsigned char ucMaxPosSize;

    unsigned int uiNumAlphaKeys = 0;
    NiFloatKey *pAlphaKeys = NULL;
    NiAnimationKey::KeyType eAlphaType;
    unsigned char ucAlphaSize;

    NiColorA kDefaultColor = pkColorED->GetValue();
    bool bHasAlpha = pAlphaCont != NULL;

    NiMAXAnimationConverter anim(m_kAnimStart, m_kAnimEnd);
    
    if (pColorCont)
    {
        NiInterpolatorPtr spInterp = anim.ConvertPoint3Anim(pColorCont);
        
        NiPoint3Interpolator* pkKeyInterp = NiDynamicCast(NiPoint3Interpolator,
            spInterp);
        
        if (!pkKeyInterp)
            return;
        
        pMaxPosKeys = (NiPosKey*) pkKeyInterp->GetAnim(uiNumMaxPosKeys, eMaxPosType, 
            ucMaxPosSize);

        // transfer ownership of keys
        pkKeyInterp->SetKeys(NULL, 0, NiAnimationKey::NOINTERP);
    }

    if (pAlphaCont)
    {
        // convert a float animation
        NiInterpolatorPtr spInterp = anim.ConvertFloatAnim(pAlphaCont);
        
        NiFloatInterpolator* pkKeyInterp = NiDynamicCast(NiFloatInterpolator,
            spInterp);
        
        if (!pkKeyInterp)
            return;
        
        pAlphaKeys = (NiFloatKey*) pkKeyInterp->GetAnim(uiNumAlphaKeys, eAlphaType, 
            ucAlphaSize);

        // transfer ownership of keys
        pkKeyInterp->SetKeys(NULL, 0, NiAnimationKey::NOINTERP);
    }

    if (uiNumMaxPosKeys == 0 && uiNumAlphaKeys == 0)
        return;

    // Now we merge keys together
    unsigned int uiNumKeys = 0;
    unsigned int uiMaximumNumKeys = uiNumMaxPosKeys + uiNumAlphaKeys;
    float* pkPossibleKeyTimes = new float[uiMaximumNumKeys];
    memset(pkPossibleKeyTimes, 0, uiMaximumNumKeys*sizeof(float));
    unsigned int uiIdx = 0;
    unsigned int uiAlphaIdx = 0;  

    for (unsigned int ui = 0; ui < uiNumMaxPosKeys; ui++)
    {
        float fTime = pMaxPosKeys->GetKeyAt(ui, ucMaxPosSize)->GetTime();
        float fAlphaTime = 0.0;
        for (unsigned int uiAlpha = uiAlphaIdx; uiAlpha < uiNumAlphaKeys && 
            fAlphaTime < fTime; uiAlpha++)
        {
            fAlphaTime = pAlphaKeys->GetKeyAt(uiAlpha, ucAlphaSize)->GetTime();
            if (fAlphaTime < fTime )
            {
                bool bAdd = false;
                if (uiIdx != 0 && pkPossibleKeyTimes[uiIdx-1] < fAlphaTime)
                    bAdd = true;
                else if (uiIdx == 0)
                    bAdd = true;

                if (bAdd)
                {
                    pkPossibleKeyTimes[uiIdx] = fAlphaTime;
                    uiIdx++;
                }
                uiAlphaIdx++;
            }
            else if (fAlphaTime == fTime)
                uiAlphaIdx++;
        }
        pkPossibleKeyTimes[uiIdx] = fTime;
        uiIdx++;
    }

    for (unsigned int uiAlpha = uiAlphaIdx; uiAlpha < uiNumAlphaKeys; uiAlpha++)
    {
        bool bAdd = false;
        float fAlphaTime = pAlphaKeys->GetKeyAt(uiAlpha, ucAlphaSize)->GetTime();
        
        if (uiIdx != 0 && pkPossibleKeyTimes[uiIdx-1] < fAlphaTime)
            bAdd = true;
        else if (uiIdx == 0)
            bAdd = true;

        if (bAdd)
        {
            pkPossibleKeyTimes[uiIdx] = fAlphaTime;
            uiIdx++;
        }
        uiAlphaIdx++;
    }

    uiNumKeys = uiIdx;

    if (uiNumKeys != 0)
    {
        NiLinColorKey* pkColorKeys = new NiLinColorKey[uiNumKeys];
        NiColorExtraDataController *pNiColorController;

        // Set the ExtraDataName instead of trying to preserve the
        //    ExtraData pointer reference across multiple streams.
        pNiColorController = new NiColorExtraDataController(
                pkColorED->GetName());

        assert(pNiColorController);

        if (uiNumMaxPosKeys != 0)
        {
            NiPosKey::InsertFunction pInsert;
            pInsert = NiPosKey::GetInsertFunction(eMaxPosType);
            assert(pInsert);
            NiAnimationKey* pAnimKeys = pMaxPosKeys; 
            (*pInsert)(0.0, pAnimKeys, uiNumMaxPosKeys);
            (*pInsert)(pkPossibleKeyTimes[uiNumKeys-1], pAnimKeys, 
                uiNumMaxPosKeys);
            pMaxPosKeys = (NiPosKey*) pAnimKeys;
            if (uiNumMaxPosKeys > 1)
            {
                // precalulate values for the splines
                NiPosKey::FillDerivedValsFunction pDeriv;
    
                pDeriv = NiPosKey::GetFillDerivedFunction(eMaxPosType);
                assert(pDeriv);

                (*pDeriv)((NiAnimationKey*)pMaxPosKeys, uiNumMaxPosKeys,
                    ucMaxPosSize);
            }
            
        }

        if (uiNumAlphaKeys != 0)
        {
            NiFloatKey::InsertFunction pInsert;
            pInsert = NiFloatKey::GetInsertFunction(eAlphaType);
            assert(pInsert);
            NiAnimationKey* pAnimKeys = pAlphaKeys; 
            (*pInsert)(0.0, pAnimKeys, uiNumAlphaKeys);
            (*pInsert)(pkPossibleKeyTimes[uiNumKeys-1], pAnimKeys, 
                uiNumAlphaKeys);
            pAlphaKeys = (NiFloatKey*) pAnimKeys;
            if (uiNumAlphaKeys > 1)
            {
                NiFloatKey::FillDerivedValsFunction pDerived;
    
                pDerived = NiFloatKey::GetFillDerivedFunction(eAlphaType);
                assert(pDerived);

                (*pDerived)((NiAnimationKey*)pAlphaKeys, uiNumAlphaKeys,
                     ucAlphaSize);

            }
        }

        for (unsigned int uiTimeIdx = 0; uiTimeIdx < uiNumKeys; uiTimeIdx++)
        {
            float fTime = pkPossibleKeyTimes[uiTimeIdx];
            NiPoint3 kPt(kDefaultColor.r, kDefaultColor.g, kDefaultColor.b);
            float fAlpha = kDefaultColor.a;
            
            unsigned int uiLastAlpha = 0;
            unsigned int uiLastPos = 0;
            if (uiNumMaxPosKeys != 0)
            {
                kPt = NiPosKey::GenInterp(fTime, pMaxPosKeys, eMaxPosType, 
                    uiNumMaxPosKeys, uiLastPos, ucMaxPosSize);
            }

            if (uiNumAlphaKeys != 0)
            {
                fAlpha = NiFloatKey::GenInterp(fTime, pAlphaKeys, eAlphaType, 
                    uiNumAlphaKeys, uiLastAlpha, ucAlphaSize);
            }

            NiColorA kColor(kPt.x, kPt.y, kPt.z, fAlpha);
            pkColorKeys[uiTimeIdx].SetTime(fTime);
            pkColorKeys[uiTimeIdx].SetColor(kColor);
        }

        NiColorInterpolator* pkInterp = new NiColorInterpolator;
        pkInterp->SetKeys(pkColorKeys, uiNumKeys,  NiAnimationKey::LINKEY);
        pNiColorController->SetInterpolator(pkInterp);
        pNiColorController->ResetTimeExtrema();
        pNiColorController->SetTarget(pkObj);

        if (pColorCont)
            NiMAXAnimationConverter::SetORT(pColorCont, pNiColorController);
        else if (pAlphaCont)
            NiMAXAnimationConverter::SetORT(pAlphaCont, pNiColorController);
        
        if (NiMAXConverter::GetUseAppTime())
            pNiColorController->SetAnimType(NiTimeController::APP_TIME);
        else
            pNiColorController->SetAnimType(NiTimeController::APP_INIT);

        delete [] pMaxPosKeys;
        delete [] pAlphaKeys;
    }
}

//---------------------------------------------------------------------------
bool NiMAXCustAttribConverter::IsStandardCA(const char* pcString)
{
    for (unsigned int ui = 0; ui < NUM_STANDARD_CAS; ui++)
    {
        if (stricmp(pcString, gs_acStdCANames[ui]) == 0)
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------

#endif
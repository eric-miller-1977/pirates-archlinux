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

#ifndef DEBUG_H
#define DEBUG_H

#ifdef NI_USE_MEMORY_MANAGEMENT
#undef new
#endif

#ifdef _XBOX
#include <xgraphics.h>
#include <xtl.h>
#else
#include <d3d8.h>
#include <NiSystem.h>
#define OUTPUT_DEBUG_STRING(x) NiOutputDebugString(x)
#define D3DTSS_MAX 29
#define D3DRS_PS_MAX 0
#define D3DRS_MAX 173

#endif
#ifdef NI_USE_MEMORY_MANAGEMENT
#define new NINEW
#endif

static bool bTextureStageOutput = false;
static bool bRenderStateOutput = false;
//---------------------------------------------------------------------------
inline char* GetStageStateName(DWORD dwOp)
{
    switch(dwOp)
    {
        case D3DTSS_ADDRESSU:
            return "D3DTSS_ADDRESSU";
            break;
        case D3DTSS_ADDRESSV :
            return "D3DTSS_ADDRESSV ";
            break;
        case D3DTSS_ADDRESSW:
            return "D3DTSS_ADDRESSW";
            break;
        case D3DTSS_MAGFILTER:
            return "D3DTSS_MAGFILTER";
            break;
        case D3DTSS_MINFILTER:
            return "D3DTSS_MINFILTER";
            break;
        case D3DTSS_MIPFILTER :
            return "D3DTSS_MIPFILTER ";
            break;
        case D3DTSS_MIPMAPLODBIAS:
            return "D3DTSS_MIPMAPLODBIAS";
            break;
        case D3DTSS_MAXMIPLEVEL:
            return "D3DTSS_MAXMIPLEVEL";
            break;
        case D3DTSS_MAXANISOTROPY:
            return "D3DTSS_MAXANISOTROPY";
            break;
#ifdef _XBOX
        case D3DTSS_COLORKEYOP:
            return "D3DTSS_COLORKEYOP";
            break;
        case D3DTSS_COLORSIGN:
            return "D3DTSS_COLORSIGN";
            break;
        case D3DTSS_ALPHAKILL:
            return "D3DTSS_ALPHAKILL";
            break;
#endif
        case D3DTSS_COLOROP :
            return "D3DTSS_COLOROP ";
            break;
        case D3DTSS_COLORARG0:
            return "D3DTSS_COLORARG0";
            break;
        case D3DTSS_COLORARG1:
            return "D3DTSS_COLORARG1";
            break;
        case D3DTSS_COLORARG2:
            return "D3DTSS_COLORARG2";
            break;
        case D3DTSS_ALPHAOP:
            return "D3DTSS_ALPHAOP";
            break;
        case D3DTSS_ALPHAARG0:
            return "D3DTSS_ALPHAARG0";
            break;
        case D3DTSS_ALPHAARG1:
            return "D3DTSS_ALPHAARG1";
            break;
        case D3DTSS_ALPHAARG2:
            return "D3DTSS_ALPHAARG2";
            break;
        case D3DTSS_RESULTARG:
            return "D3DTSS_RESULTARG";
            break;
        case D3DTSS_TEXTURETRANSFORMFLAGS:
            return "D3DTSS_TEXTURETRANSFORMFLAGS";
            break;
        case D3DTSS_BUMPENVMAT00:
            return "D3DTSS_BUMPENVMAT00";
            break;
        case D3DTSS_BUMPENVMAT01:
            return "D3DTSS_BUMPENVMAT01";
            break;
        case D3DTSS_BUMPENVMAT11:
            return "D3DTSS_BUMPENVMAT11";
            break;
        case D3DTSS_BUMPENVMAT10 :
            return "D3DTSS_BUMPENVMAT10 ";
            break;
        case  D3DTSS_BUMPENVLSCALE:
            return "D3DTSS_BUMPENVLSCALE";
            break;
        case D3DTSS_BUMPENVLOFFSET:
            return "D3DTSS_BUMPENVLOFFSET";
            break;
        case D3DTSS_TEXCOORDINDEX:
            return "D3DTSS_TEXCOORDINDEX";
            break;
        case D3DTSS_BORDERCOLOR:
            return "";
            break;
#ifdef _XBOX
        case D3DTSS_COLORKEYCOLOR :
            return "D3DTSS_COLORKEYCOLOR";
            break;
#endif
        default:
            return "UNKNOWN";
    }
}
//---------------------------------------------------------------------------
inline char* GetStageStateValueD3DTEXTUREOP(DWORD dwValue)
{
    switch(dwValue)
    {
    case D3DTOP_DISABLE:
        return "D3DTOP_DISABLE";
        break;
    case D3DTOP_SELECTARG1:
        return "D3DTOP_SELECTARG1";
        break;
    case D3DTOP_SELECTARG2:
        return "D3DTOP_SELECTARG2";
        break;
    case D3DTOP_MODULATE :
        return "D3DTOP_MODULATE ";
        break;
    case D3DTOP_MODULATE2X:
        return "D3DTOP_MODULATE2X";
        break;
    case D3DTOP_MODULATE4X:
        return "D3DTOP_MODULATE4X";
        break;
    case D3DTOP_ADD:
        return "D3DTOP_ADD";
        break;
    case D3DTOP_ADDSIGNED :
        return "D3DTOP_ADDSIGNED";
        break;
    case D3DTOP_ADDSIGNED2X :
        return "D3DTOP_ADDSIGNED2X";
        break;
    case D3DTOP_SUBTRACT :
        return "D3DTOP_SUBTRACT";
        break;
    case D3DTOP_ADDSMOOTH:
        return "D3DTOP_ADDSMOOTH";
        break;
    case D3DTOP_BLENDDIFFUSEALPHA:
        return "D3DTOP_BLENDDIFFUSEALPHA";
        break;
    case D3DTOP_BLENDTEXTUREALPHA:
        return "D3DTOP_BLENDTEXTUREALPHA";
        break;
    case D3DTOP_BLENDFACTORALPHA:
        return "D3DTOP_BLENDFACTORALPHA";
        break;
    case D3DTOP_BLENDTEXTUREALPHAPM:
        return "D3DTOP_BLENDTEXTUREALPHAPM";
        break;
    case D3DTOP_BLENDCURRENTALPHA:
        return "D3DTOP_BLENDCURRENTALPHA";
        break;
    case D3DTOP_PREMODULATE :
        return "D3DTOP_PREMODULATE";
        break;
    case D3DTOP_MODULATEALPHA_ADDCOLOR:
        return "D3DTOP_MODULATEALPHA_ADDCOLOR";
        break;
    case D3DTOP_MODULATECOLOR_ADDALPHA:
        return "D3DTOP_MODULATECOLOR_ADDALPHA";
        break;
    case D3DTOP_MODULATEINVALPHA_ADDCOLOR:
        return "D3DTOP_MODULATEINVALPHA_ADDCOLOR";
        break;
    case D3DTOP_MODULATEINVCOLOR_ADDALPHA:
        return "D3DTOP_MODULATEINVCOLOR_ADDALPHA";
        break;
    case D3DTOP_DOTPRODUCT3:
        return "D3DTOP_DOTPRODUCT3";
        break;
    case D3DTOP_MULTIPLYADD:
        return "D3DTOP_MULTIPLYADD";
        break;
    case D3DTOP_LERP:
        return "D3DTOP_LERP";
        break;
    case D3DTOP_BUMPENVMAP:
        return "D3DTOP_BUMPENVMAP";
        break;
    case D3DTOP_BUMPENVMAPLUMINANCE:
        return "D3DTOP_BUMPENVMAPLUMINANCE";
        break;
    default:
        return "UNKNOWN";
    }
}
//---------------------------------------------------------------------------
inline char* GetStageStateValueD3DTEXTUREFILTERTYPE(DWORD dwValue)
{
    switch(dwValue)
    {
        case D3DTEXF_NONE:
            return "D3DTEXF_NONE";
            break;
        case D3DTEXF_POINT:
            return "D3DTEXF_POINT";
            break;
        case D3DTEXF_LINEAR:
            return "D3DTEXF_LINEAR";
            break;
        case D3DTEXF_ANISOTROPIC:
            return "D3DTEXF_ANISOTROPIC";
            break;
#ifdef _XBOX
        case D3DTEXF_QUINCUNX :
            return "D3DTEXF_QUINCUNX ";
            break;
#endif
        case D3DTEXF_GAUSSIANCUBIC:
            return "D3DTEXF_GAUSSIANCUBIC";
            break;
        default:
            return "UNKNOWN";
    }
}

//---------------------------------------------------------------------------
inline char* GetStageStateValueTextureArg(DWORD dwValue)
{ 
    switch(dwValue)
    {
        case D3DTA_CURRENT:
            return "D3DTA_CURRENT";
            break;
        case D3DTA_DIFFUSE:
            return "D3DTA_DIFFUSE";
            break;
        case D3DTA_SELECTMASK:
            return "D3DTA_SELECTMASK";
            break;
        case D3DTA_SPECULAR :
            return "D3DTA_SPECULAR";
            break;
        case D3DTA_TEMP:
            return "D3DTA_TEMP";
            break;
        case D3DTA_TEXTURE:
            return "D3DTA_TEXTURE";
            break;
        case D3DTA_TFACTOR:
            return "D3DTA_TFACTOR";
            break;
        /*
        case :
            return ""
            break;
        */
        default:
            return "UNKNOWN";
    }
}
//---------------------------------------------------------------------------
inline char* GetStageStateValueD3DTEXTUREADDRESS(DWORD dwValue)
{ 
    switch(dwValue)
    {
        case D3DTADDRESS_WRAP:
            return "D3DTADDRESS_WRAP";
            break;
        case D3DTADDRESS_MIRROR:
            return "D3DTADDRESS_MIRROR";
            break;
        case D3DTADDRESS_CLAMP:
            return "D3DTADDRESS_CLAMP";
            break;
        case D3DTADDRESS_BORDER:
            return "D3DTADDRESS_BORDER";
            break;

#ifdef _XBOX
        case D3DTADDRESS_CLAMPTOEDGE:
            return "D3DTADDRESS_CLAMPTOEDGE";
            break;
#endif
        default:
            return "UNKNOWN";
    }
}

//---------------------------------------------------------------------------
inline char* GetStageStateValue(DWORD dwType,DWORD dwValue)
{
    if(dwType == D3DTSS_ADDRESSU || dwType == D3DTSS_ADDRESSV || 
       dwType == D3DTSS_ADDRESSW)
        return GetStageStateValueD3DTEXTUREADDRESS(dwValue);  
    else if(dwType == D3DTSS_COLOROP || dwType == D3DTSS_ALPHAOP)
        return GetStageStateValueD3DTEXTUREOP(dwValue);
    else if(dwType == D3DTSS_COLORARG1 || dwType == D3DTSS_COLORARG2 || 
        dwType == D3DTSS_ALPHAARG0 || dwType == D3DTSS_ALPHAARG1 || 
        dwType == D3DTSS_ALPHAARG2 || dwType == D3DTSS_RESULTARG)
        return GetStageStateValueTextureArg(dwValue);
    else if(dwType == D3DTSS_MAGFILTER || dwType == D3DTSS_MINFILTER || 
       dwType == D3DTSS_MIPFILTER)
        return GetStageStateValueD3DTEXTUREFILTERTYPE(dwValue); 
    else
        return GetStageStateValueD3DTEXTUREOP(dwValue);
   
}


//---------------------------------------------------------------------------
inline void DebugTextureStateStage(unsigned int uiWhichStage, 
                            LPDIRECT3DDEVICE8 pd3dDevice)
{
    if(!bTextureStageOutput)
        return;

    DWORD value;
    char acString[1024];
        
    OUTPUT_DEBUG_STRING("----------------------------\n");
    sprintf(acString, "Output for Stage: %d\n", uiWhichStage);
    OUTPUT_DEBUG_STRING(acString);
    DWORD start = 0;
    DWORD end = D3DTSS_MAX;

    for(DWORD dw = start; dw < end; dw++)
    {
        pd3dDevice->GetTextureStageState(uiWhichStage, 
            (D3DTEXTURESTAGESTATETYPE)dw, &value);
        sprintf(acString, "%s: %s\n", GetStageStateName(dw), GetStageStateValue(dw, value));
        OUTPUT_DEBUG_STRING(acString);
    }
    OUTPUT_DEBUG_STRING("----------------------------\n");
}


//---------------------------------------------------------------------------
inline char* GetRenderStateValue(DWORD dwType, DWORD dwValue)
{
    char* pcString = new char[25];
    sprintf(pcString, "%d", dwValue);
    return pcString;
}

//---------------------------------------------------------------------------

inline char* GetRenderStateName(DWORD dwOp)
{
    switch(dwOp)
    {
        case D3DRS_ZFUNC:
            return "D3DRS_ZFUNC"; 
        case D3DRS_ALPHAFUNC:
            return "D3DRS_ALPHAFUNC"; 
        case D3DRS_ALPHABLENDENABLE:
            return "D3DRS_ALPHABLENDENABLE"; 
        case D3DRS_ALPHATESTENABLE:
            return "D3DRS_ALPHATESTENABLE"; 
        case D3DRS_ALPHAREF:
            return "D3DRS_ALPHAREF"; 
        case D3DRS_SRCBLEND:
            return "D3DRS_SRCBLEND"; 
        case D3DRS_DESTBLEND:
            return "D3DRS_DESTBLEND"; 
        case D3DRS_ZWRITEENABLE:
            return "D3DRS_ZWRITEENABLE"; 
        case D3DRS_DITHERENABLE:
            return "D3DRS_DITHERENABLE"; 
        case D3DRS_SHADEMODE:
            return "D3DRS_SHADEMODE"; 
        case D3DRS_COLORWRITEENABLE:
            return "D3DRS_COLORWRITEENABLE"; 
        case D3DRS_STENCILZFAIL:
            return "D3DRS_STENCILZFAIL"; 
        case D3DRS_STENCILPASS:
            return "D3DRS_STENCILPASS"; 
        case D3DRS_STENCILFUNC:
            return "D3DRS_STENCILFUNC"; 
        case D3DRS_STENCILREF:
            return "D3DRS_STENCILREF"; 
        case D3DRS_STENCILMASK:
            return "D3DRS_STENCILMASK"; 
        case D3DRS_STENCILWRITEMASK:
            return "D3DRS_STENCILWRITEMASK"; 
        case D3DRS_BLENDOP:
            return "D3DRS_BLENDOP"; 
#ifdef _XBOX
        case D3DRS_BLENDCOLOR:
            return "D3DRS_BLENDCOLOR"; 
        case D3DRS_SWATHWIDTH :
            return "D3DRS_SWATHWIDTH "; 
        case D3DRS_POLYGONOFFSETZSLOPESCALE:
            return "D3DRS_POLYGONOFFSETZSLOPESCALE"; 
        case D3DRS_POLYGONOFFSETZOFFSET:
            return "D3DRS_POLYGONOFFSETZOFFSET"; 
        case D3DRS_POINTOFFSETENABLE :
            return "D3DRS_POINTOFFSETENABLE "; 
        case D3DRS_WIREFRAMEOFFSETENABLE:
            return "D3DRS_WIREFRAMEOFFSETENABLE"; 
        case D3DRS_SOLIDOFFSETENABLE :
            return "D3DRS_SOLIDOFFSETENABLE "; 
        case D3DRS_DEPTHCLIPCONTROL:
            return "D3DRS_DEPTHCLIPCONTROL"; 
#endif
        case D3DRS_FOGENABLE:
            return " D3DRS_FOGENABLE"; 
        case D3DRS_FOGTABLEMODE:
            return "D3DRS_FOGTABLEMODE"; 
        case D3DRS_FOGSTART:
            return "D3DRS_FOGSTART"; 
        case D3DRS_FOGEND:
            return "D3DRS_FOGEND"; 
        case D3DRS_FOGDENSITY:
            return "D3DRS_FOGDENSITY";
        case D3DRS_RANGEFOGENABLE:
            return "D3DRS_RANGEFOGENABLE";
        case D3DRS_WRAP0:
            return "D3DRS_WRAP0";
        case D3DRS_WRAP1:
            return "D3DRS_WRAP1";
        case D3DRS_WRAP2:
            return "D3DRS_WRAP2";
        case D3DRS_WRAP3:
            return "D3DRS_WRAP3";
        case D3DRS_LIGHTING:
            return "D3DRS_LIGHTING";
        case  D3DRS_SPECULARENABLE :
            return " D3DRS_SPECULARENABLE ";
        case D3DRS_LOCALVIEWER:
            return "D3DRS_LOCALVIEWER";
        case  D3DRS_COLORVERTEX:
            return "D3DRS_COLORVERTEX";
#ifdef _XBOX
        case D3DRS_BACKSPECULARMATERIALSOURCE:
            return "D3DRS_BACKSPECULARMATERIALSOURCE";
        case D3DRS_BACKDIFFUSEMATERIALSOURCE:
            return "D3DRS_BACKDIFFUSEMATERIALSOURCE";
        case D3DRS_BACKAMBIENTMATERIALSOURCE:
            return "D3DRS_BACKAMBIENTMATERIALSOURCE";
        case D3DRS_BACKEMISSIVEMATERIALSOURCE:
            return "D3DRS_BACKEMISSIVEMATERIALSOURCE";
#endif
        case D3DRS_SPECULARMATERIALSOURCE:
            return "D3DRS_SPECULARMATERIALSOURCE";
        case D3DRS_DIFFUSEMATERIALSOURCE:
            return "D3DRS_DIFFUSEMATERIALSOURCE";
        case D3DRS_AMBIENTMATERIALSOURCE:
            return "D3DRS_AMBIENTMATERIALSOURCE";
        case D3DRS_EMISSIVEMATERIALSOURCE:
            return "D3DRS_EMISSIVEMATERIALSOURCE";
#ifdef _XBOX
        case D3DRS_BACKAMBIENT:
            return "D3DRS_BACKAMBIENT";
#endif
        case D3DRS_AMBIENT:
            return "D3DRS_AMBIENT";
        case D3DRS_POINTSIZE:
            return "D3DRS_POINTSIZE";
        case D3DRS_POINTSIZE_MIN:
            return "D3DRS_POINTSIZE_MIN";
        case D3DRS_POINTSPRITEENABLE:
            return "D3DRS_POINTSPRITEENABLE";
        case D3DRS_POINTSCALEENABLE:
            return "D3DRS_POINTSCALEENABLE";
        case D3DRS_POINTSCALE_A:
            return "D3DRS_POINTSCALE_A";
        case D3DRS_POINTSCALE_B:
            return "D3DRS_POINTSCALE_B";
        case D3DRS_POINTSCALE_C:
            return "D3DRS_POINTSCALE_C";
        case D3DRS_POINTSIZE_MAX:
            return "D3DRS_POINTSIZE_MAX";
        case D3DRS_PATCHEDGESTYLE:
            return "D3DRS_PATCHEDGESTYLE";
        case D3DRS_PATCHSEGMENTS:
            return "D3DRS_PATCHSEGMENTS";
#ifdef _XBOX
        case D3DRS_SWAPFILTER:
            return "D3DRS_SWAPFILTER";
        case D3DRS_PSTEXTUREMODES :
            return "D3DRS_PSTEXTUREMODES ";
#endif
        case D3DRS_VERTEXBLEND:
            return "D3DRS_VERTEXBLEND";
        case D3DRS_FOGCOLOR:
            return "D3DRS_FOGCOLOR";
        case D3DRS_FILLMODE:
            return "D3DRS_FILLMODE";
#ifdef _XBOX
        case D3DRS_BACKFILLMODE:
            return "D3DRS_BACKFILLMODE";
        case D3DRS_TWOSIDEDLIGHTING:
            return "D3DRS_TWOSIDEDLIGHTING";
#endif
        case D3DRS_NORMALIZENORMALS:
            return "D3DRS_NORMALIZENORMALS";
        case D3DRS_ZENABLE:
            return "D3DRS_ZENABLE";
        case D3DRS_STENCILENABLE:
            return "D3DRS_STENCILENABLE";
        case D3DRS_STENCILFAIL:
            return "D3DRS_STENCILFAIL";
#ifdef _XBOX
        case D3DRS_FRONTFACE:
            return "D3DRS_FRONTFACE";
#endif
        case D3DRS_CULLMODE:
            return "D3DRS_CULLMODE";
        case D3DRS_TEXTUREFACTOR:
            return "D3DRS_TEXTUREFACTOR";
        case D3DRS_ZBIAS :
            return "D3DRS_ZBIAS ";
#ifdef _XBOX
        case D3DRS_LOGICOP:
            return "D3DRS_LOGICOP";
#endif
        case D3DRS_EDGEANTIALIAS:
            return "D3DRS_EDGEANTIALIAS";
        case D3DRS_MULTISAMPLEANTIALIAS:
            return "D3DRS_MULTISAMPLEANTIALIAS";
        case D3DRS_MULTISAMPLEMASK:
            return "D3DRS_MULTISAMPLEMASK";
#ifdef _XBOX
        case D3DRS_MULTISAMPLEMODE:
            return "D3DRS_MULTISAMPLEMODE";
        case D3DRS_MULTISAMPLERENDERTARGETMODE:
            return "D3DRS_MULTISAMPLERENDERTARGETMODE";
        case D3DRS_SHADOWFUNC:
            return "D3DRS_SHADOWFUNC";
        case D3DRS_LINEWIDTH:
            return "D3DRS_LINEWIDTH";
        case D3DRS_DXT1NOISEENABLE :
            return "D3DRS_DXT1NOISEENABLE ";
        case D3DRS_YUVENABLE:
            return "D3DRS_YUVENABLE";
        case D3DRS_OCCLUSIONCULLENABLE:
            return "D3DRS_OCCLUSIONCULLENABLE";
        case D3DRS_STENCILCULLENABLE:
            return "D3DRS_STENCILCULLENABLE";
        case D3DRS_ROPZCMPALWAYSREAD:
            return "D3DRS_ROPZCMPALWAYSREAD";
        case D3DRS_ROPZREAD:
            return "D3DRS_ROPZREAD";
        case D3DRS_DONOTCULLUNCOMPRESSED :
            return "D3DRS_DONOTCULLUNCOMPRESSED";
#endif
        default:
            return "UNKNOWN";
    }
}

//---------------------------------------------------------------------------
inline bool IsValidState(DWORD dw)
{
    if (dw < 7)
        return false;
    if (dw >= 11 && dw <= 13)
        return false;
    if (dw >= 17 && dw <= 18)
        return false;
    if (dw == 21)
        return false;
    if (dw >= 31 && dw <= 33)
        return false;
    if (dw >= 39 && dw <= 47)
        return false;
    if (dw >= 49 && dw <= 52)
        return false;
    if (dw >= 64 && dw <= 95)
        return false;
    if (dw == 144)
        return false;
    
    return true;
}
//---------------------------------------------------------------------------
inline void DebugRenderState(LPDIRECT3DDEVICE8 pd3dDevice)
{
    if (!bRenderStateOutput)
        return;

    DWORD value;
    char acString[1024];
        
    OUTPUT_DEBUG_STRING("----------------------------\n");
    sprintf(acString, "Output for Current RenderState\n");
    OUTPUT_DEBUG_STRING(acString);
    
    DWORD start = D3DRS_PS_MAX;
    DWORD end = D3DRS_MAX;

    for(DWORD dw = start; dw < end; dw++)
    {
        if(!IsValidState(dw))
            continue;
        pd3dDevice->GetRenderState((D3DRENDERSTATETYPE)dw, &value);
        sprintf(acString, "%s: %s\n", GetRenderStateName(dw), 
            GetRenderStateValue(dw, value));

        if(strstr(acString, "UNKNOWN") == NULL)
            OUTPUT_DEBUG_STRING(acString);
    }
    OUTPUT_DEBUG_STRING("----------------------------\n");
}

//---------------------------------------------------------------------------
#endif

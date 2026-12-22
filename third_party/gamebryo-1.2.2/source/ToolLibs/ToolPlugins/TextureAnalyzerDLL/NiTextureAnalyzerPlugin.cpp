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

#include "stdafx.h"
#include "resource.h"
#include "NiTextureAnalyzerPlugin.h"

NiString NiTextureAnalyzerPlugin::ms_kMessage;

NiImplementRTTI(NiTextureAnalyzerPlugin, NiPlugin);

//---------------------------------------------------------------------------
NiTextureAnalyzerPlugin::NiTextureAnalyzerPlugin() :
    NiPlugin("Texture Analyzer", "1.0", "Displays Texture partitioning statistics",
    "Searches the scene graph for Texturened objects, printing Texture partition"
    " information.")
{
}
//---------------------------------------------------------------------------
bool NiTextureAnalyzerPlugin::CanExecute(NiPluginInfo* pkInfo)
{
    if (pkInfo->GetClassName() == "NiTextureAnalyzerPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}



//---------------------------------------------------------------------------
NiString GetPixelFormatString(NiPixelFormat kFormat)
{
    NiString strFormat;
    switch(kFormat.GetFormat())
    {
        case NiPixelFormat::RGB:
            strFormat += "RGB";
            break;
        case NiPixelFormat::RGBA:
            strFormat += "RGBA";
            break;
        case NiPixelFormat::PAL:
            strFormat += "PAL";
            break;
        case NiPixelFormat::PALALPHA:
            strFormat += "PALALPHA";
            break;
        case NiPixelFormat::COMPRESS1:
            strFormat += "DXT1";
            break;
        case NiPixelFormat::COMPRESS3:
            strFormat += "DXT3";
            break;
        case NiPixelFormat::COMPRESS5:
            strFormat += "DXT5";
            break;
        case NiPixelFormat::RGB24NONINTERLEAVED:
            strFormat += "RGB24NONINTERLEAVED";
            break;
        case NiPixelFormat::BUMP:
            strFormat += "BUMP";
            break;
        case NiPixelFormat::BUMPLUMA:
            strFormat += "BUMPLUMA";
            break;
        default:
            strFormat += "Unknown Format #" + 
                NiString::FromInt(kFormat.GetFormat());
            break;
    }

    strFormat += " (Bits Per Pixel: " + NiString::FromInt(kFormat.GetBitsPerPixel()) + ")";
    return strFormat;
}
//---------------------------------------------------------------------------
unsigned int CalcMaskSize(unsigned int uiMask)
{
    unsigned int uiTotal = 0;
    while (uiMask != 0)
    {
        uiTotal += (uiMask & 1);
        uiMask = uiMask >> 1;
    }
    return uiTotal;
    
}
//---------------------------------------------------------------------------
NiString GetPixelMaskString(NiPixelFormat kFormat)
{
    NiString kString;  
    NiPixelFormat::Component aeWhichOrder[4];
    memset(aeWhichOrder, 0, 4 * sizeof(NiPixelFormat::Component));

    unsigned int uiCount = 0;
    for (unsigned int ui = 0; ui < 4; ui++)
    {
        NiPixelFormat::Component eComp0 = (NiPixelFormat::Component) ui;
        unsigned int uiMask0 = kFormat.GetMask(eComp0);

        unsigned int uiIndex = uiCount;
        for (unsigned int uj = 0; uj < uiCount; uj++)
        {
            NiPixelFormat::Component eComp1 = aeWhichOrder[uj];
            unsigned int uiMask1 = kFormat.GetMask(eComp1);

            if (uiMask0 < uiMask1)
            {
                for (int ix = uiCount; ix > (int)uj; ix--)
                {
                    aeWhichOrder[ix] = aeWhichOrder[ix-1];
                }
                uiIndex = uj;
                break;
            }
        }

        aeWhichOrder[uiIndex] = eComp0;
        uiCount++;
    }
        
    for (int iIndex = 3; iIndex >= 0; iIndex--)
    {
        NiPixelFormat::Component eComp = aeWhichOrder[iIndex];
        unsigned int uiMask = kFormat.GetMask(eComp); 
        char cChannel = '\0';
        if (eComp == NiPixelFormat::RED)
            cChannel = 'R';
        else if (eComp == NiPixelFormat::GREEN)
            cChannel = 'G';
        else if (eComp == NiPixelFormat::BLUE)
            cChannel = 'B';
        else if (eComp == NiPixelFormat::ALPHA)
            cChannel = 'A';

        kString += cChannel + NiString::FromInt(CalcMaskSize(uiMask));
    }

    return kString;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiTextureAnalyzerPlugin::Execute(
    const NiPluginInfo* pkInfo)
{
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);

    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*)
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));

    if (!pkSGSharedData)
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    NiTexture* pkTexture = NiTexture::GetListHead();
    
    ms_kMessage.Empty();
    unsigned int uiTotalKnownMemSize = 0;

    while(pkTexture)
    {
        char acString[256];
        sprintf(acString, "<Ptr to %lX>", (unsigned long) pkTexture);
        const char* pcName = acString;
        const char* pcClassName = pkTexture->GetRTTI()->GetName();
        NiString strSubMsg;
        unsigned int uiWidth = pkTexture->GetWidth();
        unsigned int uiHeight = pkTexture->GetHeight();
        const NiTexture::FormatPrefs& kCreatePrefs = pkTexture->GetFormatPreferences();

        if (NiIsKindOf(NiSourceTexture, pkTexture))
        {
            NiSourceTexture* pkSrcTex = (NiSourceTexture*) pkTexture;
            NiPixelData* pkPixels = pkSrcTex->GetSourcePixelData();
            if (pkSrcTex->GetFilename())
                pcName = pkSrcTex->GetFilename();

            NiString strAncillaryText = "";
            if (pkPixels)
            {
                NiPixelFormat kFormat = pkPixels->GetPixelFormat();
                NiPalette* pkPalette = pkPixels->GetPalette();
                unsigned int uiTotalSizeInBytes = pkPixels->GetTotalSizeInBytes();
                unsigned int uiNumMipMapLevels = pkPixels->GetNumMipmapLevels();
                uiTotalKnownMemSize += uiTotalSizeInBytes;
                float fSizeInKB = ((float) uiTotalSizeInBytes) / 1024.0f;
                float fSizeInMB = fSizeInKB / 1024.0f;

                strAncillaryText += "     Pixel Format: " + GetPixelFormatString(kFormat) + "\r\r\n";
                strAncillaryText += "     Pixel Mask:   " + GetPixelMaskString(kFormat) + "\r\r\n";
                strAncillaryText += "     Palette Exists: " + NiString::FromBool(pkPalette != NULL) + "\r\r\n";
                strAncillaryText += "     Total Size: " + NiString::FromFloat(fSizeInKB) + " kb\r\r\n";
                strAncillaryText += "     MipMap Levels: " + NiString::FromInt(uiNumMipMapLevels) + "\r\r\n";
            }
            else
            {
                 strAncillaryText += "     External Texture";
            }
        
            strSubMsg.Format("%s Object: \"%s\" (%d x %d)\r\r\n%s", pcClassName, pcName, uiWidth, 
                uiHeight, (const char*) strAncillaryText);
        
        }
        else
        {
            strSubMsg.Format("%s Object: (%d x %d)\r\r\n", pcClassName, uiWidth, uiHeight);
        }

        strSubMsg += "\r\r\n";
        ms_kMessage += strSubMsg;
        
        pkTexture = pkTexture->GetListNext();
    }

    float fSizeInKB = ((float) uiTotalKnownMemSize) / 1024.0f;
    float fSizeInMB = fSizeInKB / 1024.0f;
    NiString strSubMsg;
    strSubMsg.Format("================================================================"
               "\r\r\nTotal Known Texture Size:                         %f"
               " MB\r\r\n", fSizeInMB);
    
    ms_kMessage += strSubMsg;

    NiInfoDialog kDlg("Texture Analysis Results:");
    kDlg.SetText(ms_kMessage);
    kDlg.DoModal();

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
NiPluginInfo* NiTextureAnalyzerPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiPluginInfo();
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NiTextureAnalyzerPlugin");
    pkPluginInfo->SetType("PROCESS");
    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NiTextureAnalyzerPlugin::HasManagementDialog()
{
    return false;
}
//---------------------------------------------------------------------------
bool NiTextureAnalyzerPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    return false;
}
//---------------------------------------------------------------------------

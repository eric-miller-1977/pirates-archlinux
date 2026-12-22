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

// MyiTexture.h

#ifndef MYITEXTURE_H
#define MYITEXTURE_H

#include <NiSmartPointer.h>
#include <NiPixelData.h>
#include <NiSourceTexture.h>
#include <NiTexture.h>

#include "MyiObject.h"


class MyiTexture : public MyiObject
{
public:
    MyiTexture(int iTextureID); //,const char *pDirectory = NULL, const char *pDrive = NULL);
    MyiTexture(char* szFileName); 
    MyiTexture(MObject kTexture); 
    
    ~MyiTexture();
    NiSourceTexturePtr GetTexture();
    
    inline bool GetHasAlpha();
    inline char* GetOriginalTextureFileName();
    inline MObject GetTextureNode();
    
    static  void ReplaceChar(char *szPath, char cFindChar, char cReplaceChar);
    static  void DuplicateChar(char *szPath, char cDupChar);
    static  void GetFileNameFromPath(char *szTextureFilePath, char *szTextureFileName, char* szOriginalTextureFileName, char cPathSeperator='\\');
    static  void GetDirectoryPathFromFilePath(char *szTextureFilePath, char *szDirectoryPath, char cPathSeperator='\\');
    static  void CreateSequentialTexturePath(char *szOriginalPath, char *szNewPath, int iSequenceNumber, char cPathSeperator='\\');
    
    static  NiPixelData* CreateTextureFromFile(char *szFileName, int &iWidth, int &iHeight, bool &bHasAlpha, 
        NiSourceTexturePtr &spTexture);
    
    static bool MyiTexture::CheckPowerOfTwoTexture( char* szTextureName, 
        int iWidth, int iHeight, int* pOptimalWidth=NULL, 
        int* pOptimalHeight=NULL );
    
protected:

    enum 
    {
        PLATFORM_FORMAT_PLATFORM_DEFAULT = 0,
            PLATFORM_FORMAT_TEXTURE_DEFAULT,
            PLATFORM_FORMAT_24_32,
            PLATFORM_FORMAT_16,
            PLATFORM_FORMAT_PALETTE_8,
            PLATFORM_FORMAT_PALETTE_4,
            PLATFORM_FORMAT_BUMP16,
            PLATFORM_FORMAT_BUMPLUMA32,
            PLATFORM_FORMAT_COMPRESS1,
            PLATFORM_FORMAT_COMPRESS3,
            PLATFORM_FORMAT_COMPRESS5
    };
    
    enum
    {
        PLATFORM_SIZE_REDUCTION_PLATFORM_DEFAULT = 0,
            PLATFORM_SIZE_REDUCTION_TEXTURE_DEFAULT,
            PLATFORM_SIZE_REDUCTION_1_2,
            PLATFORM_SIZE_REDUCTION_1_4,
            PLATFORM_SIZE_REDUCTION_1_8,
            PLATFORM_SIZE_REDUCTION_1_16,
            PLATFORM_SIZE_REDUCTION_1_32,
            PLATFORM_SIZE_REDUCTION_1_64
    };
    
    enum
    {
        PLATFORM_TEXTURE_LOCATION_DEFAULT = 0,
            PLATFORM_TEXTURE_LOCATION_INTERNAL,
            PLATFORM_TEXTURE_LOCATION_EXTERNAL_NIF,
            PLATFORM_TEXTURE_LOCATION_EXTERNAL_ORIGINAL
    };
    
    enum MayaSelfLoadingTextureFormat 
    {
        NOT_SELF_LOADING = 0, 
            TARGA, 
            BMP, 
            RGBA, 
            DDS
    };
    static  MyiTexture::MayaSelfLoadingTextureFormat IsSelfLoadTexture(char *szFileName);
    
    void Initialize();
    bool GetAttributes( int iTextureID );
    bool GetAttributes(MObject kTextureNode);
    void GetPlatformAttributes(MObject kTextureNode);
    
    NiPixelData *CreatePixelData();
    
    bool CreateTextureFile(int iTextureID, const char *pDrive, const char *pDirectory, 
        const char *pName,  const char *pExt);
    bool CreateNiTexture();
    
    NiPixelData* CreateTextureFromFile(char *szFileName);
    
    NiTexture::FormatPrefs CreatePlatformFormatPrefs();
    
    NiSourceTexturePtr CreateExternalNIFSaveFile(NiPixelData* pPixelData, NiTexture::FormatPrefs& kPrefs);
    
    NiSourceTexturePtr CreateExternalTextureOriginal(
        NiTexture::FormatPrefs& kPrefs);
    
    int GetTextureLocation(MayaSelfLoadingTextureFormat eTextureFormat);
    
    void CreatePlatformSpecificSubDirectoryAndSetConverter();
    
    void CreateDirectoryStructure(const char *pDirectory);
    
    bool CreateCubeMap();
    bool GetCubeMapFileName(MObject kTextureNode, const char* pcAttribute,
        char* pcFilePath);
    bool VerifyCubeMapFormats(NiPixelData* pkPosXRaw, NiPixelData* pkNegXRaw, 
        NiPixelData* pkPosYRaw, NiPixelData* pkNegYRaw, 
        NiPixelData* pkPosZRaw, NiPixelData* pkNegZRaw, const char* pacPosX, 
        const char* pacNegX, const char* pacPosY, const char* pacNegY, 
        const char* pacPosZ, const char* pacNegZ);
    
    bool CopyToDestinationDirectory(char* pcFilePath);
    
    static  bool CheckPixelDataForAlpha(NiPixelData* pRawData);

    void SaveTextureNameAsExtraData();

    NiPixelData* ConvertPixelData(NiPixelData* pkPixelData);

    void SavePixelDataAsNIF(NiPixelData* pPixelData, char* pcFilePath);

    NiSourceTexturePtr m_spTexture;
    char *m_pName;
    char *m_pFileName;
    char *m_pDir;
    char *m_pDrive;
    char *m_pExt;
    char m_szPlatformDirectory[_MAX_PATH];
    char m_szTextureFileName[_MAX_PATH];
    char m_szOriginalTextureFileName[_MAX_PATH];
    char m_szFullTexturePath[_MAX_PATH];
    
    unsigned char *m_pBuffer;
    int m_iWidth;
    int m_iHeight;
    int m_iComponents;
    bool m_bHasAlpha;
    bool m_bCubeMap;
    bool m_bBumpMap;
    bool m_bReducedSize;
    bool m_bMipMap;
    MObject m_kTextureNode;
    NiTexture::FormatPrefs m_kFormatPrefs;
    
    int m_iPlatformFormat;
    int m_iPlatformSizeReduction;
    int m_iPlatformTextureLocation;
    bool m_bPlaformLoadDirectlyToRenderer;
};

//---------------------------------------------------------------------------
inline NiSourceTexturePtr MyiTexture::GetTexture()
{
    return m_spTexture;
}
//---------------------------------------------------------------------------
inline bool MyiTexture::GetHasAlpha()
{ 
    return m_bHasAlpha; 
}
//---------------------------------------------------------------------------
inline char* MyiTexture::GetOriginalTextureFileName()
{ 
    return m_szOriginalTextureFileName; 
}
//---------------------------------------------------------------------------
inline MObject MyiTexture::GetTextureNode()
{
    return m_kTextureNode;
}
//---------------------------------------------------------------------------

#endif
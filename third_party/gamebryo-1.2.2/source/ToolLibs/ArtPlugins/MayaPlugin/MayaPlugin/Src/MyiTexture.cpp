7// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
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

// Precompiled Headers
#include "MayaPluginPCH.h"


#include "NiDevImageQuantizer.h"

#include <fstream>
#include <direct.h>
#include <stdlib.h>
#include <stdio.h>


// The purpose of the MyiTexture class is simply to create a structure to
// temporarly housed a newly allocated NiTextureProperty as well as some
// useful info on the texture such as the width, height, pixeldepth, etc.

//---------------------------------------------------------------------------
MyiTexture::~MyiTexture()
{
    // m_pFileName is an internal buffer - not to be freed by us.
    // m_pName is an internal buffer - not to be freed by us.
    // m_pBuffer is an internal buffer - not to be freed by us.
    // pDirectory & pDrive reference an outside char.
    m_spTexture = NULL;
    delete[] m_pExt;
    delete[] m_pName;
}
//---------------------------------------------------------------------------
MyiTexture::MyiTexture(int iTextureID) 
{
    Initialize();


    // Get the Attributes for this texture.
    if (!GetAttributes(iTextureID))
        return;

    if (!CreateNiTexture())
        return;

    // Ensure our Ni texture was create properly
    if (m_spTexture == NULL)
        return;

    m_bFail = false;
}
//---------------------------------------------------------------------------
MyiTexture::MyiTexture(char* szFileName) 
{
    Initialize();

    strcpy(m_szFullTexturePath, szFileName);

    MyiTexture::MayaSelfLoadingTextureFormat eTextureFormat = 
        IsSelfLoadTexture(m_szFullTexturePath);

    if (eTextureFormat == NOT_SELF_LOADING)
    {
        DtExt_Err("ERROR: with Texture %s Only .TGA and .BMP files are supported.\n",
            szFileName);
        return;
    }

    CreateTextureFromFile(m_szFullTexturePath);
    
    // Ensure our Ni texture was create properly
    if (m_spTexture == NULL)
        return;

    m_bFail = false;
}
//---------------------------------------------------------------------------
MyiTexture::MyiTexture(MObject kTexture)
{
    Initialize();

    // Get the Attributes for this texture.
    if (!GetAttributes(kTexture))
        return;

    if (!CreateNiTexture())
        return;

    // Ensure our Ni texture was create properly
    if (m_spTexture == NULL)
        return;

    m_bFail = false;
}
//---------------------------------------------------------------------------
void MyiTexture::Initialize()
{
    m_pDir          = NULL; 
    m_pDrive        = NULL; 
    m_pExt          = NULL;
    m_pName         = NULL;
    m_pFileName     = NULL;
    m_pBuffer       = NULL;
    m_bHasAlpha     = false;
    m_iWidth        = 1;
    m_iHeight       = 1;
    m_iComponents   = 0;
    m_bHasAlpha     = false;
    m_bCubeMap      = false;
    m_bBumpMap      = false;
    m_bReducedSize  = false;
    m_bMipMap       = false;
    m_kTextureNode = MObject::kNullObj;

    strcpy( m_szTextureFileName,"");
    strcpy( m_szPlatformDirectory, "");
    strcpy( m_szFullTexturePath, "");

    m_pExt = new char[_MAX_EXT];
    strcpy(m_pExt,"NIF");

    DtGetDirectory(&m_pDir);
    DtSceneGetName(&m_pFileName);

    m_iPlatformFormat = PLATFORM_FORMAT_PLATFORM_DEFAULT;
    m_iPlatformSizeReduction = PLATFORM_SIZE_REDUCTION_PLATFORM_DEFAULT;
    m_iPlatformTextureLocation = PLATFORM_TEXTURE_LOCATION_DEFAULT;
    m_bPlaformLoadDirectlyToRenderer = false;


    // Apply the Platform Defaults
    switch(gExport.m_eExportForPlatform)
    {
    case RENDER_DX8:
        m_iPlatformFormat = gExport.m_iPCTextureFormat;
        m_iPlatformSizeReduction = gExport.m_iPCTextureReduction;
        break;
    case RENDER_PS2:
        m_iPlatformFormat = gExport.m_iPS2TextureFormat;
        m_iPlatformSizeReduction = gExport.m_iPS2TextureReduction;
        break;
    case RENDER_GAMECUBE:
        m_iPlatformFormat = gExport.m_iGameCubeTextureFormat;
        m_iPlatformSizeReduction = gExport.m_iGameCubeTextureReduction;
        break;
    case RENDER_XBOX:
        m_iPlatformFormat = gExport.m_iXBoxTextureFormat;
        m_iPlatformSizeReduction = gExport.m_iXBoxTextureReduction;
        break;
    case RENDER_HURRICANE:
        m_iPlatformFormat = gExport.m_iHurricaneTextureFormat;
        m_iPlatformSizeReduction = gExport.m_iHurricaneTextureReduction;
        break;
    }
}
//---------------------------------------------------------------------------
bool MyiTexture::CreateTextureFile(
    int iTextureID, const char *pDrive, const char *pDirectory, 
    const char *pName, const char *pExt)
{
    char path[_MAX_PATH];
    char szTextureFileFullPath[_MAX_PATH];
    bool bResult = false;

    MyiTexture::MayaSelfLoadingTextureFormat eTextureFormat = 
        IsSelfLoadTexture(m_szFullTexturePath);
    
    if (eTextureFormat != NOT_SELF_LOADING)
    {
        // SAVE THE FILE NAME BRIEFLY
        strcpy(szTextureFileFullPath, m_szFullTexturePath);

        ReplaceChar(szTextureFileFullPath, '/', '\\');
        DuplicateChar(szTextureFileFullPath,'\\');

            // GET THE TEXTURE FILE NAME AND BUILD THE PATH
        GetFileNameFromPath( szTextureFileFullPath, m_szTextureFileName, m_szOriginalTextureFileName );

        _makepath(path, pDrive, pDirectory, m_szTextureFileName, pExt);

        ReplaceChar(path, '/', '\\');
        DuplicateChar(path,'\\');


        // EXTERNAL TEXTURE FILE ie .TGA
        char szCommand[ _MAX_PATH + _MAX_PATH + 25 ];

            // MOVE THE TEXTURE TO THE DESTINATION DIRECTORY
        sprintf( szCommand, "system(\"copy \\\"%s\\\" \\\"%s\\\"\");", szTextureFileFullPath, path);


        bResult = MGlobal::executeCommand( szCommand ) == MS::kSuccess;
    }
    else
    {
        _makepath(path, pDrive, pDirectory, pName, pExt);


        ReplaceChar(path, '/', '\\');

        // Write image to the file.
        bResult = DtImageLibFileSave(iTextureID, path);
    }

    assert(bResult);
    return bResult;
}
//---------------------------------------------------------------------------
bool MyiTexture::CreateNiTexture()
{
    NiPixelData *pPixelData = NULL;

    MayaSelfLoadingTextureFormat eTextureFormat = 
        IsSelfLoadTexture(m_szFullTexturePath);

    // Create the Texture as External Original Format
    if (GetTextureLocation(eTextureFormat) == TEXTURE_SAVE_EXTERNAL_AS_ORIGINAL)
    {
        if (!CreateCubeMap())
        {
            m_kFormatPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PIX_DEFAULT;
            m_kFormatPrefs.m_eMipMapped = NiTexture::FormatPrefs::MIP_DEFAULT;
            m_spTexture = CreateExternalTextureOriginal(m_kFormatPrefs);
        }

        // VERIFY THE TEXTURE IS A POWER OF TWO
        CheckPowerOfTwoTexture(m_pName, m_iWidth, m_iHeight);

        SaveTextureNameAsExtraData();

        // We need to determine if this texture needs an alpha property.
        if (eTextureFormat == NOT_SELF_LOADING)
        {
            // If it isn't self loading we assume an alpha property
            // because we can't tell.
            m_bHasAlpha = true;
        }
        else
        {
            // Load the texture so we know if it needs an alpha property.
            // Then discard the texture because we don't need it any more.
            NiSourceTexturePtr spTexture;
            int iWidth;
            int iHeight;

            CreateTextureFromFile(m_szFullTexturePath, iWidth, iHeight, 
                m_bHasAlpha, spTexture);
        }

        return true;
    }

    // Create the Cube Map
    if (CreateCubeMap())
    {
        SaveTextureNameAsExtraData();
        return true;
    }

    // Create a Regular Texture
    if (eTextureFormat != NOT_SELF_LOADING)
    {
        // CLEAN UP THE PATH
        char szTextureFileFullPath[_MAX_PATH];
        strcpy(szTextureFileFullPath, m_szFullTexturePath);
        
        // CLEAN UP THE PATH SEPARATOR
        ReplaceChar(szTextureFileFullPath, '/', '\\');
        
        pPixelData = CreateTextureFromFile(szTextureFileFullPath);
        
        if (pPixelData == NULL)
            return false;
    }
    else
    {   
        // CREATE THE IMAGE FROM WHAT MAYA HAS
        pPixelData = CreatePixelData(); 
        if (pPixelData == NULL) 
            return false;
    }
    
    // VERIFY THE TEXTURE IS A POWER OF TWO
    CheckPowerOfTwoTexture(m_pName, m_iWidth, m_iHeight);
    
    // CONVERT FOR PIXEL OPTIONS
    pPixelData = ConvertPixelData(pPixelData);

    
    switch(GetTextureLocation(eTextureFormat))
    {
    case TEXTURE_SAVE_INTERNAL:
        {
            // Create the Texture
            NiPixelDataPtr spOldTexture = pPixelData;
            m_spTexture = NiSourceTexture::Create(pPixelData, m_kFormatPrefs);
            
            // FAILED TO CREATE TEXTURE?
            if (m_spTexture == NULL)
                return false;

            // Set the Textures File Name
            if ( strcmp(m_szTextureFileName,"")==0)
                m_spTexture->SetFilename(m_pName);
            else
                m_spTexture->SetFilename(m_szOriginalTextureFileName);
            
        }
        break;
    case TEXTURE_SAVE_EXTERNAL_AS_NIF:
        {
            // Load the texture from that file
            NiPixelDataPtr spOldTexture = pPixelData;

            m_kFormatPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PIX_DEFAULT;
            m_kFormatPrefs.m_eMipMapped = NiTexture::FormatPrefs::MIP_DEFAULT;
            m_kFormatPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::ALPHA_DEFAULT;

            m_spTexture = CreateExternalNIFSaveFile(pPixelData, m_kFormatPrefs);
            
        }
        break;
    default:
        assert(false);  // You should never get here
        break;
    }

    SaveTextureNameAsExtraData();
    return true;
}
//---------------------------------------------------------------------------
NiTexture::FormatPrefs MyiTexture::CreatePlatformFormatPrefs()
{
    NiTexture::FormatPrefs kPrefs;

    // Setup MipMaping
    if ((NiTexturingProperty::FilterMode)gExport.m_FilterType == NiTexturingProperty::FILTER_TRILERP)
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
    }
    else
    {
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::MIP_DEFAULT;
    }

    // Set the Texture Quality
    if (m_bBumpMap)
        kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PixelLayout::BUMPMAP;
    else
        kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PIX_DEFAULT;


    // Set the Alpha Preferences
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::ALPHA_DEFAULT;

    return kPrefs;
}
//---------------------------------------------------------------------------
NiSourceTexturePtr MyiTexture::CreateExternalNIFSaveFile(NiPixelData* pPixelData, 
    NiTexture::FormatPrefs& kPrefs)
{
    // Check for NULL PIXEL DATA
    if (pPixelData == NULL)
    {
        return NULL;
    }


    // CREATE THE FILE WITH THE CORRECT NIF EXTENSION
    char szFullFileName[_MAX_PATH];
    
    if ( strcmp(m_szTextureFileName,"")==0)
        sprintf(szFullFileName,"%s.NIF", m_pName);
    else
        sprintf(szFullFileName,"%s.NIF", m_szTextureFileName);

    
    // Try and create the platform specific directory
    CreatePlatformSpecificSubDirectoryAndSetConverter();
    
    // CREATE THE STREAM AND SAVE THE TEXTURE
    NiStream TextureStream;
    TextureStream.InsertObject(pPixelData); 
    TextureStream.Save(NiImageConverter::ConvertFilenameToPlatformSpecific(szFullFileName));

    NiSourceTexture* pNewTexture = NiSourceTexture::Create(szFullFileName, kPrefs);  

    // Create just the file name again
    if ( strcmp(m_szTextureFileName,"")==0)
        sprintf(szFullFileName,"%s.NIF", m_pName);
    else
        sprintf(szFullFileName,"%s.NIF", m_szTextureFileName);

    // Put the File name in the Source Texture
    pNewTexture->SetFilename(szFullFileName);

    return pNewTexture;
}
//---------------------------------------------------------------------------
NiPixelData *MyiTexture::CreatePixelData(void) 
{
    NiPixelData *pPixelData;
    NiPixelFormat::Format eFormat;
    
    unsigned int uiPixelSize;
    int i, j;

    // In Maya, the RGBA values for these images always will be one
    // byte (8 bits) for each component.

    // Not clear if Maya supports any other formats... so for now,
    // RGBA at component depth is assumed.

    eFormat     = NiPixelFormat::RGBA;

    uiPixelSize = m_iComponents;
        
    pPixelData = new NiPixelData(m_iWidth, m_iHeight,eFormat );
    if (pPixelData == NULL)  
        return NULL;
    
    unsigned char *pDst, *pSrc, *pImage;

    pSrc = m_pBuffer;
    pImage = pPixelData->GetPixels();


    if (gExport.m_bFlipTexturesInsteadOfUVs)
    {
        // Textures are already flipped as they come from Maya so
        // if we are flipping textures instead of UV's then we DO NOT need  
        // to flip Maya textures

        for (i=0; i<m_iHeight;i++)
        {
            pDst = &pImage[i * m_iWidth * uiPixelSize];
            for (j = 0; j < m_iWidth; j++)
            {
                // For each component...(component is 3 or 4)
                
                // MAYA apparently stores it's values as 
                // BGRA and not RGBA...?
                pDst[0] = pSrc[2];
                pDst[1] = pSrc[1];
                pDst[2] = pSrc[0];
                pDst[3] = pSrc[3];
                
                // SET THE HAS ALPHA
                if ( pSrc[3] < 255 )
                    m_bHasAlpha = true;
                
                pDst += uiPixelSize;
                pSrc += 4;
            }
        }
    }
    else
    {
        // Textures are already flipped as they come from Maya so
        // if we are NOT flipping textures instead of UV's then we MUST  
        // flip Maya textures.


        for (i=0; i<m_iHeight;i++)
        {
            pDst = &pImage[ (m_iHeight - i - 1) * m_iWidth * uiPixelSize];
            for (j = 0; j < m_iWidth; j++)
            {
                // For each component...(component is 3 or 4)
                
                // MAYA apparently stores it's values as 
                // BGRA and not RGBA...?
                pDst[0] = pSrc[2];
                pDst[1] = pSrc[1];
                pDst[2] = pSrc[0];
                pDst[3] = pSrc[3];
                
                // SET THE HAS ALPHA
                if ( pSrc[3] < 255 )
                    m_bHasAlpha = true;
                
                pDst += uiPixelSize;
                pSrc += 4;
            }
        }
    }

    return pPixelData;
}
//---------------------------------------------------------------------------
bool MyiTexture::GetAttributes(int iTextureID)
{
    char* pName;
    DtTextureGetNameID(iTextureID, &pName);

    // Allocate the name;
    m_pName = new char[strlen(pName) + 1];
    strcpy(m_pName, pName);

    DtTextureGetImageSizeByID( iTextureID, &m_iWidth, &m_iHeight, &m_iComponents);
    DtTextureGetImageByID( iTextureID, &m_pBuffer );


    // GET THE TEXTURE FILE NAME
    char *pTempFileFullPath;
    DtTextureGetFileNameID( iTextureID, &pTempFileFullPath );

    GetFileNameFromPath(pTempFileFullPath, m_szTextureFileName, m_szOriginalTextureFileName, '/');

    // Save the Textures Full Path
    strcpy(m_szFullTexturePath, pTempFileFullPath);

    // Fail if we don't have a texture size
    if (((m_iWidth == 0) || (m_iHeight == 0)) &&
        (IsSelfLoadTexture(m_szFullTexturePath) < MayaSelfLoadingTextureFormat::RGBA))
        return false;

    m_bBumpMap = DtTextureGetBumpMapID(iTextureID);

    m_bMipMap = DtTextureNeedsMipMap(iTextureID);

    // Get the Texture Node
    DtTextureGetTextureNodeID(iTextureID, m_kTextureNode);

    // Look for any Platform Texture Properties
    GetPlatformAttributes(m_kTextureNode);

    m_kFormatPrefs = CreatePlatformFormatPrefs(); 
    return true;
}
//---------------------------------------------------------------------------
bool MyiTexture::GetAttributes(MObject kTextureNode)
{
    // Save the Texture Node
    m_kTextureNode = kTextureNode;

    // Get the Dependency Node
    MStatus kStatus;
    MFnDependencyNode dgNode;
    kStatus = dgNode.setObject(m_kTextureNode);

    // Get the Node Name
    m_pName = new char[strlen(dgNode.name().asChar()) + 1];
    strcpy(m_pName, dgNode.name().asChar());


    // Get the File name
    MPlug kPlug = dgNode.findPlug("fileTextureName", &kStatus);
    if (kStatus == MS::kSuccess)
    {
        MString kFileName;
        kStatus = kPlug.getValue(kFileName);
   
        if (kStatus != MS::kSuccess)
            return false;

        GetFileNameFromPath((char*)kFileName.asChar(), m_szTextureFileName, 
            m_szOriginalTextureFileName, '/');

        // Save the Textures Full Path
        strcpy(m_szFullTexturePath, kFileName.asChar());
    }
    else
    {
        kPlug = dgNode.findPlug("front", &kStatus);

        if (kStatus != MS::kSuccess)
            return false;

        strcpy(m_szTextureFileName, "Environmental Cube Map");
        strcpy(m_szOriginalTextureFileName, "Environmental Cube Map");
        strcpy(m_szFullTexturePath, "Environmental Cube Map");
    }
    
    // Look for any Platform Texture Properties
    GetPlatformAttributes(m_kTextureNode);

    m_kFormatPrefs = CreatePlatformFormatPrefs(); 
    return true;
}
//---------------------------------------------------------------------------
void MyiTexture::GetPlatformAttributes(MObject kTextureNode)
{
    // Get the Dependency Node
    MStatus kStatus;
    MFnDependencyNode dgNode;
    kStatus = dgNode.setObject(kTextureNode);

    assert(kStatus == MS::kSuccess);

    int iTextureFormat = PLATFORM_FORMAT_PLATFORM_DEFAULT;
    int iTextureSizeReduction = PLATFORM_SIZE_REDUCTION_PLATFORM_DEFAULT;
    int iTextureLocation = PLATFORM_TEXTURE_LOCATION_DEFAULT;

    switch(gExport.m_eExportForPlatform)
    {
    case RENDER_DX8:
        GetExtraAttribute(dgNode, "Ni_PC_Format", true, iTextureFormat);
        GetExtraAttribute(dgNode, "Ni_PC_Texture_Size", true, iTextureSizeReduction);
        GetExtraAttribute(dgNode, "Ni_PC_Location", true, iTextureLocation);
        GetExtraAttribute(dgNode, "Ni_PC_Load_Directly_To_Renderer", true, m_bPlaformLoadDirectlyToRenderer);
        break;
    case RENDER_PS2:
        GetExtraAttribute(dgNode, "Ni_PS2_Format", true, iTextureFormat);
        GetExtraAttribute(dgNode, "Ni_PS2_Texture_Size", true, iTextureSizeReduction);
        GetExtraAttribute(dgNode, "Ni_PS2_Location", true, iTextureLocation);
        break;
    case RENDER_GAMECUBE:
        GetExtraAttribute(dgNode, "Ni_GameCube_Format", true, iTextureFormat);
        GetExtraAttribute(dgNode, "Ni_GameCube_Texture_Size", true, iTextureSizeReduction);
        GetExtraAttribute(dgNode, "Ni_GameCube_Location", true, iTextureLocation);
        break;
    case RENDER_XBOX:
        GetExtraAttribute(dgNode, "Ni_XBOX_Format", true, iTextureFormat);
        GetExtraAttribute(dgNode, "Ni_XBOX_Texture_Size", true, iTextureSizeReduction);
        GetExtraAttribute(dgNode, "Ni_XBOX_Location", true, iTextureLocation);
        GetExtraAttribute(dgNode, "Ni_XBOX_Load_Directly_To_Renderer", true, m_bPlaformLoadDirectlyToRenderer);
        break;
    case RENDER_HURRICANE:
        GetExtraAttribute(dgNode, "Ni_Hurricane_Format", true, iTextureFormat);
        GetExtraAttribute(dgNode, "Ni_Hurricane_Texture_Size", true, iTextureSizeReduction);
        GetExtraAttribute(dgNode, "Ni_Hurricane_Location", true, iTextureLocation);
        break;
    }

    // Only Update if the Texture is overriding the Platform Default Settings
    if (iTextureFormat != PLATFORM_FORMAT_PLATFORM_DEFAULT)
    {
        // Convert from the Texture Enum to the Platform Format Enum
        m_iPlatformFormat = iTextureFormat - 1;
    }

    if (iTextureSizeReduction != PLATFORM_SIZE_REDUCTION_PLATFORM_DEFAULT)
    {
        m_iPlatformSizeReduction = iTextureSizeReduction - 1;
    }

    if (iTextureLocation != PLATFORM_TEXTURE_LOCATION_DEFAULT)
        m_iPlatformTextureLocation = iTextureLocation;

}
//---------------------------------------------------------------------------
MyiTexture::MayaSelfLoadingTextureFormat 
MyiTexture::IsSelfLoadTexture(char *szFileName)
{

    // FILE NAME DOES NOT EXIST
    if (szFileName == NULL)
        return NOT_SELF_LOADING;

    // CHECK FOR EMPTY STRING
    if (strcmp(szFileName, "")==0)
        return NOT_SELF_LOADING;

    // FIND THE BEGINNING OF THE EXTENSION
    char *pCurrent = strrchr(szFileName, '.');

    if (pCurrent == NULL)
        return NOT_SELF_LOADING;

    // IS IT A TARGA FILE?
    if (stricmp( pCurrent, ".TGA" ) == 0 || stricmp( pCurrent, ".TARGA" ) == 0)
        return TARGA;

    // IS IT A BMP FILE?
    if (stricmp( pCurrent, ".BMP" )==0)
        return BMP;

    // IS IT A RGB FILE?
    if ((stricmp(pCurrent, ".SGI") == 0) || 
       (stricmp(pCurrent, ".RGB") == 0) || 
       (stricmp(pCurrent, ".RGBA") == 0) || 
       (stricmp(pCurrent, ".INT") == 0) || 
       (stricmp(pCurrent, ".INTA") == 0))
        return RGBA;

    // IS IT A DDS FILE?
    if (stricmp( pCurrent, ".DDS" )==0)
        return DDS;

    // NON SUPPORTED FILE FORMAT
    return NOT_SELF_LOADING;
}
//---------------------------------------------------------------------------
void MyiTexture::ReplaceChar(char *szPath, char cFindChar, char cReplaceChar)
{
    char *pCurrent;

        // REPLACE ALL BACK SLASHES WITH FORWARD SLASHES
    for(pCurrent = szPath; *pCurrent != '\0'; pCurrent++)
    {
        if (*pCurrent == cFindChar)
            *pCurrent = cReplaceChar;
    }

}
//---------------------------------------------------------------------------
void MyiTexture::DuplicateChar(char *szPath, char cDupChar)
{
    char szTempPath[_MAX_PATH];
    char *pCurrentSrc = szPath;
    char *pCurrentDest = szTempPath;


        // COPY TO THE TEMP PATH DUPLICATING THE DUP CHARACTER
    while(*pCurrentSrc != '\0')
    {
        if (*pCurrentSrc == cDupChar)
            *pCurrentDest++ = cDupChar;

        *pCurrentDest++ = *pCurrentSrc++;
    }

    // PLACE THE NULL TERMINATOR
    *pCurrentDest = '\0';

    strcpy(szPath, szTempPath);
}
//---------------------------------------------------------------------------
void MyiTexture::GetFileNameFromPath(char *szTextureFilePath, 
                                      char *szTextureFileName, 
                                      char *szOriginalTextureFileName,
                                      char cPathSeperator/*='\\'*/)
{
    // RETURN THE STRING BEFORE THE LAST
    char *pCurrent = strrchr(szTextureFilePath, cPathSeperator);

        // BREAK NOT FOUND? COPY ENTIRE STRING
    if (pCurrent == NULL)
    {
        pCurrent = szTextureFilePath;
    }
    else
    {   // MOVE PAST THE SEPARATOR 
        pCurrent++;
    }

    // Save Original File Name
    strcpy(szOriginalTextureFileName, pCurrent);

    strcpy(szTextureFileName, pCurrent);

    // Remove Any Extension
    pCurrent = strrchr(szTextureFileName, '.');

    if (pCurrent != NULL)
        *pCurrent = '\0';
}
//---------------------------------------------------------------------------
void MyiTexture::GetDirectoryPathFromFilePath(char *szTextureFilePath, 
        char *szDirectoryPath, char cPathSeperator/*='\\'*/)
{
    // RETURN THE STRING BEFORE THE LAST
    char *pCurrent = strrchr(szTextureFilePath, cPathSeperator);

        // BREAK NOT FOUND? COPY ENTIRE STRING
    if (pCurrent != NULL)
    {
        strncpy(szDirectoryPath, szTextureFilePath, pCurrent - szTextureFilePath);

        // Apply a NULL Terminator
        *(szDirectoryPath + (pCurrent - szTextureFilePath) + 1) = '\0';
    }
}
//---------------------------------------------------------------------------
void MyiTexture::CreateSequentialTexturePath(char *szOriginalPath, 
        char *szNewPath, int iSequenceNumber, char cPathSeperator/*='\\'*/)
{
    char szDirectoryPath[MAX_PATH] = "";
    char szFileName[MAX_PATH] = "";;
    char szExtension[MAX_PATH] = "";
    char szOriginalTextureFileName[MAX_PATH] = "";
    char* pCurrent = NULL;



    // Save the Extension
    pCurrent = strrchr(szOriginalPath, '.');
    if (pCurrent != NULL)
        strcpy(szExtension, pCurrent);

    // Get Just the FileName
    MyiTexture::GetFileNameFromPath(szOriginalPath, szFileName, szOriginalTextureFileName, '/');
    MyiTexture::GetDirectoryPathFromFilePath(szOriginalPath, szDirectoryPath, '/');

    // Strip off the Numbers
    pCurrent = szFileName + strlen(szFileName) - 1;

    int iDigits = 0;

    while((pCurrent >= szFileName) &&
          (*pCurrent >= '0') &&
          (*pCurrent <= '9') )
    {
        *pCurrent-- = '\0';
        iDigits++;
    }

    iDigits = NiMax(1, iDigits);
    char acFormat[128];
    sprintf(acFormat, "%%s/%%s%%0%dd%%s", iDigits);

    // "%s/%s%03d%s"
    sprintf(szNewPath,acFormat, szDirectoryPath, szFileName, iSequenceNumber, szExtension);
}
//---------------------------------------------------------------------------
bool MyiTexture::CheckPowerOfTwoTexture( char* szTextureName, 
                                         int iWidth,
                                         int iHeight,
                                         int* pOptimalWidth/*=NULL*/, 
                                         int* pOptimalHeight/*=NULL*/ )
{

    // Can Maya read the foramt?
    if ((iWidth == 0) && (iHeight == 0))
        return true;

    int iWidthValue = 1;
    int iHeightValue = 1;

    // VERIFY THAT THE WIDTH AND HEIGHT ARE POWERS OF 2

    for( iWidthValue = 1; iWidthValue <= 0x8000000; iWidthValue <<= 1)
    {
        if (iWidth <= iWidthValue)
            break;
    }


    for( iHeightValue = 1; iHeightValue <= 0x8000000; iHeightValue <<= 1)
    {
        if ( iHeight <= iHeightValue )
            break;
    }

    if ((iWidth != iWidthValue) || (iHeight != iHeightValue))
    {

        // Echo to the Output Window
        DtExt_Err("OPTIMIZE: The texture %s is not a power of 2.  Width=%d Height=%d\n", 
                    szTextureName, iWidth, iHeight );


        // RETURN THE OPTIMAL VALUES
        if (pOptimalWidth != NULL)
            *pOptimalWidth = iWidthValue;

        if (pOptimalHeight != NULL)
            *pOptimalHeight = iHeightValue;

        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
NiPixelData* MyiTexture::CreateTextureFromFile(char *szFileName)
{

    return CreateTextureFromFile(szFileName, m_iWidth, m_iHeight, m_bHasAlpha, 
                m_spTexture);
}
//---------------------------------------------------------------------------
NiPixelData* MyiTexture::CreateTextureFromFile(char *szFileName, int &iWidth, 
    int &iHeight, bool &bHasAlpha, NiSourceTexturePtr &spTexture)
{
    // *******************************************
    // *******************************************
    // THIS IS A WORK AROUND TO DEAL WITH MAYA
    // MAYA FLIPS ALL OF ITS TEXTURES INTERNALLY
    // AS A WORK AROUND WE WILL FLIP THE TEXTURE MAP
    // TO MAINTAIN CONSISTANCY WITH WHAT THE ARTIST
    // SEES IN MAYA
    // *******************************************
    // *******************************************

    NiImageConverter* pNiIC = NiImageConverter::GetImageConverter();

    NiPixelData *pPixelData = NULL;
    pPixelData = pNiIC->ReadImageFile(szFileName,pPixelData);
    if (pPixelData==NULL)
    {
        return NULL;
    }

    // set width and height based on the file we loaded
    iWidth = pPixelData->GetWidth(); 
    iHeight = pPixelData->GetHeight();  


    // Flip if requested and NOT a compressed format
    if ( gExport.m_bFlipTexturesInsteadOfUVs &&
        (pPixelData->GetPixelFormat().GetFormat() != NiPixelFormat::COMPRESS1))
    {
        unsigned char* pCurrentTop;
        unsigned char* pCurrentBottom;
        unsigned char HoldChar;
        
        for( int iImageHeight = 0; iImageHeight < (int)(pPixelData->GetHeight()/2); iImageHeight++)  
        {
            pCurrentTop = (*pPixelData)(0,iImageHeight);
            pCurrentBottom = (*pPixelData)(0,pPixelData->GetHeight() - iImageHeight -1);
            
            for( int iWidth = 0; iWidth < (int)(pPixelData->GetWidth() * pPixelData->GetPixelStride()); iWidth++ )
            {
                HoldChar = *pCurrentTop;
                *pCurrentTop = *pCurrentBottom;
                *pCurrentBottom = HoldChar;
                
                // CHECK FOR A VALID ALPHA VALUE
                pCurrentTop++;
                pCurrentBottom++;
            }
        }
    }

    // SCAN THE IMAGE LOOKING FOR A NONE OPAQUE ALPHA VALUE
    bHasAlpha = CheckPixelDataForAlpha(pPixelData);   


    spTexture = NiSourceTexture::Create(pPixelData);

    // FAILED TO CREATE TEXTURE?
    if (spTexture == NULL)
    {
        // Echo to the Output Window
        DtExt_Err("Failed to Load Texture:%s\n", szFileName);

        return NULL;
    }


    // VERIFY THE TEXTURE IS A POWER OF TWO
    CheckPowerOfTwoTexture(szFileName, iWidth, iHeight);

    return pPixelData; 
}
//---------------------------------------------------------------------------
bool MyiTexture::CheckPixelDataForAlpha(NiPixelData* pPixelData)
{

    // We can read the pixel data so we must assume it has alpha
    if ((pPixelData->GetPixelFormat() == NiPixelFormat::PALALPHA) ||
        (pPixelData->GetPixelFormat() == NiPixelFormat::COMPRESS1) ||
        (pPixelData->GetPixelFormat() == NiPixelFormat::COMPRESS3) ||
        (pPixelData->GetPixelFormat() == NiPixelFormat::COMPRESS5) )
    {
        return true;
    }


    // SCAN THE IMAGE LOOKING FOR A NONE OPAQUE ALPHA VALUE
    if (pPixelData->GetPixelFormat() == NiPixelFormat::RGBA)
    {
        unsigned long* pRGBA;

        //for( int iHeight = 0; iHeight < pRawData->GetHeight(); iHeight++)
        for( int iHeight = 0; iHeight < (int)pPixelData->GetHeight(); iHeight++)
        {
            
            //pRGBA = (unsigned long*)((*pRawData)(0,iHeight));
            pRGBA = (unsigned long*)((*pPixelData)(0,iHeight));
            
            //for( int iWidth = 0; iWidth < pRawData->GetWidth(); iWidth++ )
            for( int iWidth = 0; iWidth < (int)pPixelData->GetWidth(); iWidth++ )
            {
                // CHECK FOR THE ALPHA VALUE OTHER THAN 0xFF
                if ((*pRGBA++ | 0xff000000) != 0xff000000 )
                    return true;
            }
        }

        return false;
    }


    // Get the check the format supports alpha
    if ( (pPixelData->GetPixelFormat().GetMask(NiPixelFormat::ALPHA) != 0) ||
        (pPixelData->GetPixelFormat().GetPalettized() && 
          pPixelData->GetPixelFormat().GetPaletteHasAlpha()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiSourceTexturePtr MyiTexture::CreateExternalTextureOriginal(
    NiTexture::FormatPrefs& kPrefs  )
{
    char szDestinationDir[_MAX_PATH];
    char szTextureFileFullPath[_MAX_PATH];
    char szDestinationFullPath[_MAX_PATH];
    bool bResult = false;

    
    // GET THE TEXTURE FILE NAME AND BUILD THE PATH
    strcpy(szDestinationDir, m_pDir);

    CreatePlatformSpecificSubDirectoryAndSetConverter();

    strcat(szDestinationDir, "\\");
    strcat(szDestinationDir, m_szPlatformDirectory);

    // Create the Destination Full Path for loading the texture
    strcpy(szDestinationFullPath, szDestinationDir);
    strcat(szDestinationFullPath, "\\");
    strcat(szDestinationFullPath, m_szOriginalTextureFileName);
    ReplaceChar(szDestinationFullPath, '/', '\\');
    


    
    // SAVE THE FILE NAME BRIEFLY
    strcpy(szTextureFileFullPath, m_szFullTexturePath);
    
    // Add in the seperators for MEL
    ReplaceChar(szTextureFileFullPath, '/', '\\');
    DuplicateChar(szTextureFileFullPath,'\\');

    ReplaceChar(szDestinationDir, '/', '\\');
    DuplicateChar(szDestinationDir,'\\');
    
    // EXTERNAL TEXTURE FILE ie .TGA
    char szCommand[ _MAX_PATH + _MAX_PATH + 25 ];
    
    // MOVE THE TEXTURE TO THE DESTINATION DIRECTORY
    sprintf( szCommand, "system(\"copy \\\"%s\\\" \\\"%s\\\"\");", szTextureFileFullPath, szDestinationDir);
    
    bResult = MGlobal::executeCommand( szCommand ) == MS::kSuccess;

    NiSourceTexture* pkNewTexture = NiSourceTexture::Create(szDestinationFullPath, kPrefs);

    // Only Use the File name don't use the Full Path.
    pkNewTexture->SetFilename(m_szOriginalTextureFileName);

    // Set the Hint if the texture should be loaded directly the Renderer
    pkNewTexture->SetLoadDirectToRendererHint(m_bPlaformLoadDirectlyToRenderer);
    return pkNewTexture;
}
//---------------------------------------------------------------------------
int MyiTexture::GetTextureLocation(MayaSelfLoadingTextureFormat eTextureFormat)
{
    // Get the Global Location Setting
    int iTextureSaveLocation = gExport.m_iTextureSaveLocation;

    // Get the platform texture location if Any
    if (m_iPlatformTextureLocation != PLATFORM_TEXTURE_LOCATION_DEFAULT)
    {
        // Convert from the platform enum to the global enum
        iTextureSaveLocation = (m_iPlatformTextureLocation - 1);
    }

    // Non Self Loading textures can't be saved as external original
    // it is saved externally as a NIF
    if ((iTextureSaveLocation == TEXTURE_SAVE_EXTERNAL_AS_ORIGINAL) &&
       (eTextureFormat == NOT_SELF_LOADING))
    {
        iTextureSaveLocation = TEXTURE_SAVE_EXTERNAL_AS_NIF;
    }


    // Setup NifViewerMode to be Save Internal
    char* pcFileName;
    DtSceneGetName(&pcFileName);
    
    if (strcmp(pcFileName, "NifViewerMode") == 0)
    {
        iTextureSaveLocation = TEXTURE_SAVE_INTERNAL;
    }

    return iTextureSaveLocation;
}
//---------------------------------------------------------------------------
void MyiTexture::CreatePlatformSpecificSubDirectoryAndSetConverter()
{
    // Try and create the platform specific directory
    switch (gExport.m_eExportForPlatform)
    {
    case RENDER_DX8:
        if (gExport.m_szPCTextureSaveDirectory != NULL)
        {
            char szNewDir[_MAX_PATH];
        
            sprintf(szNewDir,"%s\\%s", m_pDir, gExport.m_szPCTextureSaveDirectory);
            ReplaceChar(szNewDir, '/', '\\');

            CreateDirectoryStructure(szNewDir);

            strcpy(m_szPlatformDirectory, gExport.m_szPCTextureSaveDirectory);
        }

        // Setup the Image converter to use the platform specific SubDirectory
        NiImageConverter::SetPlatformSpecificSubdirectory(gExport.m_szPCTextureSaveDirectory);
        break;
    case RENDER_PS2:
        if (gExport.m_szPS2TextureSaveDirectory != NULL)
        {
            char szNewDir[_MAX_PATH];
        
            sprintf(szNewDir,"%s\\%s", m_pDir, gExport.m_szPS2TextureSaveDirectory);
            ReplaceChar(szNewDir, '/', '\\');
        
            CreateDirectoryStructure(szNewDir);

            strcpy(m_szPlatformDirectory, gExport.m_szPS2TextureSaveDirectory);
        }

        // Setup the Image converter to use the platform specific SubDirectory
        NiImageConverter::SetPlatformSpecificSubdirectory(gExport.m_szPS2TextureSaveDirectory);
        break;
    case RENDER_GAMECUBE:
        if (gExport.m_szGameCubeTextureSaveDirectory != NULL)
        {
            char szNewDir[_MAX_PATH];
        
            sprintf(szNewDir,"%s\\%s", m_pDir, gExport.m_szGameCubeTextureSaveDirectory);
            ReplaceChar(szNewDir, '/', '\\');
        
            CreateDirectoryStructure(szNewDir);

            strcpy(m_szPlatformDirectory, gExport.m_szGameCubeTextureSaveDirectory);
        }

        // Setup the Image converter to use the platform specific SubDirectory
        NiImageConverter::SetPlatformSpecificSubdirectory(gExport.m_szGameCubeTextureSaveDirectory);
        break;
    case RENDER_XBOX:
        if (gExport.m_szXBoxTextureSaveDirectory != NULL)
        {
            char szNewDir[_MAX_PATH];
        
            sprintf(szNewDir,"%s\\%s", m_pDir, gExport.m_szXBoxTextureSaveDirectory);
            ReplaceChar(szNewDir, '/', '\\');
        
            CreateDirectoryStructure(szNewDir);

            strcpy(m_szPlatformDirectory, gExport.m_szXBoxTextureSaveDirectory);
        }

        // Setup the Image converter to use the platform specific SubDirectory
        NiImageConverter::SetPlatformSpecificSubdirectory(gExport.m_szXBoxTextureSaveDirectory);
        break;
    case RENDER_HURRICANE:
        if (gExport.m_szHurricaneTextureSaveDirectory != NULL)
        {
            char szNewDir[_MAX_PATH];
        
            sprintf(szNewDir,"%s\\%s", m_pDir, gExport.m_szHurricaneTextureSaveDirectory);
            ReplaceChar(szNewDir, '/', '\\');
        
            CreateDirectoryStructure(szNewDir);

            strcpy(m_szPlatformDirectory, gExport.m_szHurricaneTextureSaveDirectory);
        }

        // Setup the Image converter to use the platform specific SubDirectory
        NiImageConverter::SetPlatformSpecificSubdirectory(gExport.m_szHurricaneTextureSaveDirectory);
        break;
    }


}
//---------------------------------------------------------------------------
void MyiTexture::CreateDirectoryStructure(const char *pDirectory)
{
    char* pEnd = strstr(pDirectory, "\\");

    if (pEnd == NULL)
        return;

    // Skip the first slash
    pEnd = strstr(++pEnd, "\\");

    // Keep Building until you have made full directory path
    while(pEnd != NULL)
    {
        // Set this slash to NULL
        *pEnd = 0;

        _mkdir(pDirectory);

        // Reset back to a slash
        *pEnd = '\\';

        // move beyond the slash and find the next one
        pEnd = strstr(++pEnd, "\\");
    }


    // Try and make the last directory
    _mkdir(pDirectory);


}
//---------------------------------------------------------------------------
bool MyiTexture::CreateCubeMap()
{
    char acPosX[MAX_PATH];
    char acNegX[MAX_PATH];
    char acPosY[MAX_PATH];
    char acNegY[MAX_PATH];
    char acPosZ[MAX_PATH];
    char acNegZ[MAX_PATH];
    char acTextureFileName[_MAX_PATH];
    char acOriginalTextureFileName[_MAX_PATH];


    if (!GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Positive_X", 
            acPosX) &&
        !GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Right", 
            acPosX) &&
        !GetCubeMapFileName(m_kTextureNode, "right", acPosX))
    {
        return false;
    }

    if (!GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Negative_X", 
            acNegX) &&
        !GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Left", 
            acNegX) &&
        !GetCubeMapFileName(m_kTextureNode, "left", acNegX))
    {
        return false;
    }

    if (!GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Positive_Y", 
            acPosY) &&
        !GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Top", 
            acPosY) &&
        !GetCubeMapFileName(m_kTextureNode, "top", acPosY))
    {
        return false;
    }

    if (!GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Negative_Y", 
            acNegY) &&
        !GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Bottom", 
            acNegY) &&
        !GetCubeMapFileName(m_kTextureNode, "bottom", acNegY))
    {
        return false;
    }

    if (!GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Positive_Z", 
            acPosZ) &&
        !GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Front", 
            acPosZ) &&
        !GetCubeMapFileName(m_kTextureNode, "front", acPosZ))
    {
        return false;
    }

    if (!GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Negative_Z", 
            acNegZ) &&
        !GetCubeMapFileName(m_kTextureNode, "Ni_CubeMap_Back", 
            acNegZ) &&
        !GetCubeMapFileName(m_kTextureNode, "back", acNegZ))
    {
        return false;
    }

    ReplaceChar(acPosX, '/', '\\');
    ReplaceChar(acNegX, '/', '\\');
    ReplaceChar(acPosY, '/', '\\');
    ReplaceChar(acNegY, '/', '\\');
    ReplaceChar(acPosZ, '/', '\\');
    ReplaceChar(acNegZ, '/', '\\');

    // Verify these are self loading textures
    if ((IsSelfLoadTexture(acPosX) == NOT_SELF_LOADING) ||
        (IsSelfLoadTexture(acNegX) == NOT_SELF_LOADING) ||
        (IsSelfLoadTexture(acPosY) == NOT_SELF_LOADING) ||
        (IsSelfLoadTexture(acNegY) == NOT_SELF_LOADING) ||
        (IsSelfLoadTexture(acPosZ) == NOT_SELF_LOADING) ||
        (IsSelfLoadTexture(acNegZ) == NOT_SELF_LOADING))
    {
        DtExt_Err("ERROR: Texture %s contains an unsupported texture format.\n",
            m_pName);
        return false;
    }



    // Adjust the Original file name of the cube map because it is nolonger valid.
    // 
    strcpy(m_szOriginalTextureFileName, "CubeMap:");

    // Strip to just the file name
    GetFileNameFromPath(acPosX, acTextureFileName,
        acOriginalTextureFileName, '\\');
    strcat(m_szOriginalTextureFileName, acOriginalTextureFileName);

    GetFileNameFromPath(acNegX, acTextureFileName, 
        acOriginalTextureFileName, '\\');
    strcat(m_szOriginalTextureFileName, ";");
    strcat(m_szOriginalTextureFileName, acOriginalTextureFileName);

    GetFileNameFromPath(acPosY, acTextureFileName,
        acOriginalTextureFileName, '\\');
    strcat(m_szOriginalTextureFileName, ";");
    strcat(m_szOriginalTextureFileName, acOriginalTextureFileName);

    GetFileNameFromPath(acNegY, acTextureFileName, 
        acOriginalTextureFileName, '\\');
    strcat(m_szOriginalTextureFileName, ";");
    strcat(m_szOriginalTextureFileName, acOriginalTextureFileName);

    GetFileNameFromPath(acPosZ, acTextureFileName, 
        acOriginalTextureFileName, '\\');
    strcat(m_szOriginalTextureFileName, ";");
    strcat(m_szOriginalTextureFileName, acOriginalTextureFileName);

    GetFileNameFromPath(acNegZ, acTextureFileName, 
        acOriginalTextureFileName, '\\');
    strcat(m_szOriginalTextureFileName, ";");
    strcat(m_szOriginalTextureFileName, acOriginalTextureFileName);



    switch(GetTextureLocation(TARGA))
    {
    case TEXTURE_SAVE_EXTERNAL_AS_ORIGINAL:
        CopyToDestinationDirectory(acPosX);
        CopyToDestinationDirectory(acNegX);
        CopyToDestinationDirectory(acPosY);
        CopyToDestinationDirectory(acNegY);
        CopyToDestinationDirectory(acPosZ);
        CopyToDestinationDirectory(acNegZ);

        // Strip to just the file name
        GetFileNameFromPath(acPosX, acTextureFileName, acOriginalTextureFileName, '\\');
        strcpy(acPosX, acOriginalTextureFileName);

        GetFileNameFromPath(acNegX, acTextureFileName, acOriginalTextureFileName, '\\');
        strcpy(acNegX, acOriginalTextureFileName);

        GetFileNameFromPath(acPosY, acTextureFileName, acOriginalTextureFileName, '\\');
        strcpy(acPosY, acOriginalTextureFileName);

        GetFileNameFromPath(acNegY, acTextureFileName, acOriginalTextureFileName, '\\');
        strcpy(acNegY, acOriginalTextureFileName);

        GetFileNameFromPath(acPosZ, acTextureFileName, acOriginalTextureFileName, '\\');
        strcpy(acPosZ, acOriginalTextureFileName);

        GetFileNameFromPath(acNegZ, acTextureFileName, acOriginalTextureFileName, '\\');
        strcpy(acNegZ, acOriginalTextureFileName);


        // Create the Cube Map
        m_spTexture = NiSourceCubeMap::Create(acPosX, acNegX, acPosY, acNegY, 
            acPosZ, acNegZ, NULL );

        break;
    case TEXTURE_SAVE_INTERNAL:
    case TEXTURE_SAVE_EXTERNAL_AS_NIF:
        {
            NiImageConverter* pNiIC = NiImageConverter::GetImageConverter();
            NiPixelData* pkPX = pNiIC->ReadImageFile(acPosX, NULL);
            NiPixelData* pkNX = pNiIC->ReadImageFile(acNegX, NULL);
            NiPixelData* pkPY = pNiIC->ReadImageFile(acPosY, NULL);
            NiPixelData* pkNY = pNiIC->ReadImageFile(acNegY, NULL);
            NiPixelData* pkPZ = pNiIC->ReadImageFile(acPosZ, NULL);
            NiPixelData* pkNZ = pNiIC->ReadImageFile(acNegZ, NULL);

            // Check for any of the textures failing to load
            if (!pkPX || !pkNX || !pkPY || !pkNY || !pkPZ || !pkNZ)
                return false;

            // Convert the Pixel Data
            pkPX = ConvertPixelData(pkPX);
            pkNX = ConvertPixelData(pkNX);
            pkPY = ConvertPixelData(pkPY);
            pkNY = ConvertPixelData(pkNY);
            pkPZ = ConvertPixelData(pkPZ);
            pkNZ = ConvertPixelData(pkNZ);

            // Verify the different faces of the cube map.
            if (VerifyCubeMapFormats(pkPX, pkNX, pkPY, pkNY, pkPZ, pkNZ, 
                acPosX, acNegX, acPosY, acNegY, acPosZ, acNegZ))
            {
                return false;
            }


            // Create the NIF FILES
            if (GetTextureLocation(TARGA) == TEXTURE_SAVE_EXTERNAL_AS_NIF)
            {
                SavePixelDataAsNIF(pkPX, acPosX);
                SavePixelDataAsNIF(pkNX, acNegX);
                SavePixelDataAsNIF(pkPY, acPosY);
                SavePixelDataAsNIF(pkNY, acNegY);
                SavePixelDataAsNIF(pkPZ, acPosZ);
                SavePixelDataAsNIF(pkNZ, acNegZ);

                // Strip to just the file name
                GetFileNameFromPath(acPosX, acTextureFileName, acOriginalTextureFileName, '\\');
                sprintf(acPosX, "%s.nif", acTextureFileName);
                
                GetFileNameFromPath(acNegX, acTextureFileName, acOriginalTextureFileName, '\\');
                sprintf(acNegX, "%s.nif", acTextureFileName);
                
                GetFileNameFromPath(acPosY, acTextureFileName, acOriginalTextureFileName, '\\');
                sprintf(acPosY, "%s.nif", acTextureFileName);
                
                GetFileNameFromPath(acNegY, acTextureFileName, acOriginalTextureFileName, '\\');
                sprintf(acNegY, "%s.nif", acTextureFileName);
                
                GetFileNameFromPath(acPosZ, acTextureFileName, acOriginalTextureFileName, '\\');
                sprintf(acPosZ, "%s.nif", acTextureFileName);
                
                GetFileNameFromPath(acNegZ, acTextureFileName, acOriginalTextureFileName, '\\');
                sprintf(acNegZ, "%s.nif", acTextureFileName);

                m_spTexture = NiSourceCubeMap::Create(acPosX, acNegX, acPosY, acNegY, 
                    acPosZ, acNegZ, NULL );
            }
            else
            {
                m_spTexture = NiSourceCubeMap::Create(pkPX, pkNX, pkPY, pkNY, pkPZ, pkNZ, 
                    NULL);
            }
        }
        break;
    }

    if (m_spTexture == NULL)
        return false;

    m_iWidth = 1;
    m_iHeight = 1;
    m_bCubeMap = true;
    return true;
}
//---------------------------------------------------------------------------
bool MyiTexture::GetCubeMapFileName(MObject kTextureNode, 
    const char* pcAttribute, char* pcFilePath)
{
    // Find what the color is connected to 
    MObject kFaceMap = FollowInputAttribute(kTextureNode, 
        MString(pcAttribute));

    if (kFaceMap == MObject::kNullObj)
        return false;

    MFnDependencyNode dgNode(kFaceMap);

    // Create the plug for this attribute
    MStatus kStatus;
    MPlug kPlug;

    kPlug = dgNode.findPlug(MString("fileTextureName"), &kStatus);

    if (kStatus != MS::kSuccess)
        return false;

    MString kFilePath;
    kStatus = kPlug.getValue(kFilePath);

    strcpy(pcFilePath, kFilePath.asChar());

    return true;
}
//---------------------------------------------------------------------------
bool MyiTexture::VerifyCubeMapFormats(NiPixelData* pkPosXRaw, 
    NiPixelData* pkNegXRaw, NiPixelData* pkPosYRaw, 
    NiPixelData* pkNegYRaw, NiPixelData* pkPosZRaw, 
    NiPixelData* pkNegZRaw, const char* pacPosX, const char* pacNegX,
    const char* pacPosY, const char* pacNegY, const char* pacPosZ,
    const char* pacNegZ)
{
    bool bError = false;

    // All Faces of a cube map must be square and the same size
    if (pkPosXRaw->GetWidth() != pkPosXRaw->GetHeight())
    {
        DtExt_Err("CUBE MAP: %s :: Positive X,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacPosX);
        bError = true;
    }

    if (pkPosXRaw->GetWidth() != pkNegXRaw->GetWidth())
    {
        DtExt_Err("CUBE MAP: %s :: Negative X,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacNegX);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkNegXRaw->GetHeight())
    {
        DtExt_Err("CUBE MAP: %s :: Negative X,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacNegX);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkPosYRaw->GetWidth())
    {
        DtExt_Err("CUBE MAP: %s :: Positive Y,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacPosY);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkPosYRaw->GetHeight())
    {
        DtExt_Err("CUBE MAP: %s :: Positive Y,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacPosY);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkNegYRaw->GetWidth())
    {
        DtExt_Err("CUBE MAP: %s :: Negative Y,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacNegY);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkNegYRaw->GetHeight())
    {
        DtExt_Err("CUBE MAP: %s :: Negative Y,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacNegY);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkPosZRaw->GetWidth())
    {
        DtExt_Err("CUBE MAP: %s :: Positive Z,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacPosZ);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkPosZRaw->GetHeight())
    {
        DtExt_Err("CUBE MAP: %s :: Positive Z,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacPosZ);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkNegZRaw->GetWidth())
    {
        DtExt_Err("CUBE MAP: %s :: Negative Z,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacNegZ);
        bError = true;
    }
    if (pkPosXRaw->GetWidth() != pkNegZRaw->GetHeight())
    {
        DtExt_Err("CUBE MAP: %s :: Negative Z,  All Textures of a cube map must be square and the same size.  %s is Invalid\n", 
                    m_pName, pacNegZ);
        bError = true;
    }

    // Make Sure That Non of the Formats are Palletized
    if (pkPosXRaw->GetPixelFormat().GetFormat() == NiPixelFormat::PAL)
    {
        DtExt_Err("CUBE MAP: %s :: Positive X,  All Textures of a cube map must NOT be Palletized.  %s is Invalid\n", 
                    m_pName, pacPosX);
        bError = true;
    }

    if (pkNegXRaw->GetPixelFormat().GetFormat() == NiPixelFormat::PAL)
    {
        DtExt_Err("CUBE MAP: %s :: Negative X,  All Textures of a cube map must NOT be Palletized.  %s is Invalid\n", 
                    m_pName, pacNegX);
        bError = true;
    }

    if (pkPosYRaw->GetPixelFormat().GetFormat() == NiPixelFormat::PAL)
    {
        DtExt_Err("CUBE MAP: %s :: Positive Y,  All Textures of a cube map must NOT be Palletized.  %s is Invalid\n", 
                    m_pName, pacPosY);
        bError = true;
    }

    if (pkNegYRaw->GetPixelFormat().GetFormat() == NiPixelFormat::PAL)
    {
        DtExt_Err("CUBE MAP: %s :: Negative Y,  All Textures of a cube map must NOT be Palletized.  %s is Invalid\n", 
                    m_pName, pacNegY);
        bError = true;
    }

    if (pkPosZRaw->GetPixelFormat().GetFormat() == NiPixelFormat::PAL)
    {
        DtExt_Err("CUBE MAP: %s :: Positive Z,  All Textures of a cube map must NOT be Palletized.  %s is Invalid\n", 
                    m_pName, pacPosZ);
        bError = true;
    }

    if (pkNegZRaw->GetPixelFormat().GetFormat() == NiPixelFormat::PAL)
    {
        DtExt_Err("CUBE MAP: %s :: Negative Z,  All Textures of a cube map must NOT be Palletized.  %s is Invalid\n", 
                    m_pName, pacNegZ);
        bError = true;
    }

    // All Faces of a cube map must be the same format
    if (pkPosXRaw->GetPixelFormat() != pkNegXRaw->GetPixelFormat())
    {
        DtExt_Err("CUBE MAP: %s :: Negative X,  All Textures of a cube map must be the same format.  %s is Invalid\n", 
                    m_pName, pacNegX);
        bError = true;
    }

    if (pkPosXRaw->GetPixelFormat() != pkPosYRaw->GetPixelFormat())
    {
        DtExt_Err("CUBE MAP: %s :: Positive Y,  All Textures of a cube map must be the same format.  %s is Invalid\n", 
                    m_pName, pacPosY);
        bError = true;
    }

    if (pkPosXRaw->GetPixelFormat() != pkNegYRaw->GetPixelFormat())
    {
        DtExt_Err("CUBE MAP: %s :: Negative Y,  All Textures of a cube map must be the same format.  %s is Invalid\n", 
                    m_pName, pacNegY);
        bError = true;
    }

    if (pkPosXRaw->GetPixelFormat() != pkPosZRaw->GetPixelFormat())
    {
        DtExt_Err("CUBE MAP: %s :: Positive Z,  All Textures of a cube map must be the same format.  %s is Invalid\n", 
                    m_pName, pacPosZ);
        bError = true;
    }

    if (pkPosXRaw->GetPixelFormat() != pkNegZRaw->GetPixelFormat())
    {
        DtExt_Err("CUBE MAP: %s :: Negative Z,  All Textures of a cube map must be the same format.  %s is Invalid\n", 
                    m_pName, pacNegZ);
        bError = true;
    }


    return bError;
}
//---------------------------------------------------------------------------
bool MyiTexture::CopyToDestinationDirectory(char* pcFilePath)
{
    char szDestinationDir[_MAX_PATH];
    char szTextureFileFullPath[_MAX_PATH];
    char szDestinationFullPath[_MAX_PATH];
    char szTextureFileName[_MAX_PATH];
    char szOriginalTextureFileName[_MAX_PATH];

    
    // GET THE TEXTURE FILE NAME AND BUILD THE PATH
    strcpy(szDestinationDir, m_pDir);

    CreatePlatformSpecificSubDirectoryAndSetConverter();

    strcat(szDestinationDir, "\\");
    strcat(szDestinationDir, m_szPlatformDirectory);

    // Get the File Name from the Path
    GetFileNameFromPath(pcFilePath, szTextureFileName, szOriginalTextureFileName, '\\');


    // Create the Destination Full Path for loading the texture
    strcpy(szDestinationFullPath, szDestinationDir);
    strcat(szDestinationFullPath, "\\");
    strcat(szDestinationFullPath, szOriginalTextureFileName);
    ReplaceChar(szDestinationFullPath, '/', '\\');
    

    
    // SAVE THE FILE NAME BRIEFLY
    strcpy(szTextureFileFullPath, pcFilePath);
    
    // Add in the seperators for MEL
    ReplaceChar(szTextureFileFullPath, '/', '\\');
    DuplicateChar(szTextureFileFullPath,'\\');

    ReplaceChar(szDestinationDir, '/', '\\');
    DuplicateChar(szDestinationDir,'\\');
    
    // EXTERNAL TEXTURE FILE ie .TGA
    char szCommand[ _MAX_PATH + _MAX_PATH + 25 ];
    
    // MOVE THE TEXTURE TO THE DESTINATION DIRECTORY
    sprintf( szCommand, "system(\"copy \\\"%s\\\" \\\"%s\\\"\");", szTextureFileFullPath, szDestinationDir);
    
    return(MGlobal::executeCommand( szCommand ) == MS::kSuccess);
}
//---------------------------------------------------------------------------
void MyiTexture::SaveTextureNameAsExtraData()
{
    // Save the File name as Extra Data
    if (gExport.m_bSaveTextureNameAsExtraData)
    {
        NiStringExtraData* pData;
        
        if ( strcmp(m_szTextureFileName,"")==0)
            pData = new NiStringExtraData( m_pName );
        else
            pData = new NiStringExtraData( m_szTextureFileName );
        
        m_spTexture->AddExtraData("Texture File Name", pData);
    }
}
//---------------------------------------------------------------------------
NiPixelData* MyiTexture::ConvertPixelData(NiPixelData* pkPixelData)
{

    NiDevImageConverter::Platform ePlatform;
    float fOutputLevel = 255.0f;


    switch(gExport.m_eExportForPlatform)
    {
    case RENDER_DX8:
    case RENDER_HURRICANE:
        ePlatform = NiDevImageConverter::ANY;
        break;
    case RENDER_GAMECUBE:
        ePlatform = NiDevImageConverter::GAMECUBE;
        break;
    case RENDER_XBOX:
        ePlatform = NiDevImageConverter::XBOX;
        break;
    case RENDER_PS2:
        ePlatform = NiDevImageConverter::PLAYSTATION2;
        fOutputLevel = 127.0f;
        break;
    }

    NiPixelFormat kFormat;
    bool bHasAlpha = false;

    // Check for palettes and alpha
    if (pkPixelData->GetPixelFormat().GetPalettized() &&
        pkPixelData->GetPixelFormat().GetPaletteHasAlpha())
    {
        bHasAlpha = true;
    }

    // Currently all compressed textures support alpha
    if (pkPixelData->GetPixelFormat().GetCompressed())
    {
        bHasAlpha = true;
    }
    
    // Check the alpha pixel mask
    if (pkPixelData->GetPixelFormat().GetMask(NiPixelFormat::ALPHA) != 0)
    {
        bHasAlpha = true;
    }


    switch(m_iPlatformFormat)
    {
    case TEXTURE_QUALITY_DEFAULT:
        kFormat = pkPixelData->GetPixelFormat();
        break;
    case TEXTURE_QUALITY_TRUE_COLOR:
        if (bHasAlpha)
            kFormat = NiPixelFormat::RGBA32;
        else
            kFormat = NiPixelFormat::RGB24;
        break;
    case TEXTURE_QUALITY_HIGH:

        kFormat = NiPixelFormat::RGBA16;
        break;
    case TEXTURE_QUALITY_PALLETIZED:
        if (bHasAlpha)
            kFormat = NiPixelFormat::PALA8;
        else
            kFormat = NiPixelFormat::PAL8;
        break;
    case TEXTURE_QUALITY_PALETTIZED_4:
        if (bHasAlpha)
            kFormat = NiPixelFormat::PALA4;
        else
            kFormat = NiPixelFormat::PAL4;
        break;
    case TEXTURE_QUALITY_COMPRESSED1:
        kFormat = NiPixelFormat(NiPixelFormat::COMPRESS1);
        break;
    case TEXTURE_QUALITY_COMPRESSED3:
        kFormat = NiPixelFormat(NiPixelFormat::COMPRESS3);
        break;
    case TEXTURE_QUALITY_COMPRESSED5:
        kFormat = NiPixelFormat(NiPixelFormat::COMPRESS5);
        break;
    }


    unsigned int uiSizeDivideBy = (unsigned int)NiPow(2.0f, (float)m_iPlatformSizeReduction);

    NiPixelDataPtr spPixelData = pkPixelData;

    char pcErrorBuffer[256] = "";


    NiPixelDataPtr spFinalPixels = NiDevImageQuantizer::ProcessPixelData(
        spPixelData, m_kFormatPrefs, m_bMipMap, true, kFormat, uiSizeDivideBy, 
        false, ePlatform, fOutputLevel, m_szOriginalTextureFileName, 
        pcErrorBuffer, 256);


    if (!spFinalPixels)
    {
        DtExt_Err("ERROR: Texture (%s) %s\n",m_pName, pcErrorBuffer);

        // Check for conversion failure
        pkPixelData = new NiPixelData(1, 1, NiPixelFormat::RGBA32);
        unsigned char* pPixels = pkPixelData->GetPixels();
        
        *((unsigned int*)pPixels) = 0xffff00ff;

        return pkPixelData;
    }

    spFinalPixels->IncRefCount();

    return spFinalPixels;
}
//---------------------------------------------------------------------------
void MyiTexture::SavePixelDataAsNIF(NiPixelData* pPixelData, char* pcFilePath)
{
    assert(pPixelData != NULL);

    // Try and create the platform specific directory
    CreatePlatformSpecificSubDirectoryAndSetConverter();
    
    char szTextureFileName[_MAX_PATH];
    char szOriginalTextureFileName[_MAX_PATH];

    // Get the File Name from the Path
    GetFileNameFromPath(pcFilePath, szTextureFileName, szOriginalTextureFileName, '\\');

    // append on the NIF
    strcat(szTextureFileName, ".NIF");

    // CREATE THE STREAM AND SAVE THE TEXTURE
    NiStream TextureStream;
    TextureStream.InsertObject(pPixelData); 
    TextureStream.Save(NiImageConverter::ConvertFilenameToPlatformSpecific(szTextureFileName));
}
//---------------------------------------------------------------------------

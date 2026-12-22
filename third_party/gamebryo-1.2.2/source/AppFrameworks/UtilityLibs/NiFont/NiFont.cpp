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
//---------------------------------------------------------------------------
// Precompiled Header
#include "NiFontPCH.h"

#include "NiFont.h"
#include <NiSourceTexture.h>

//---------------------------------------------------------------------------
NiImplementRootRTTI(NiFont);

unsigned int NiFont::ms_uiCurrentVersion = 1;

//---------------------------------------------------------------------------
NiFont::NiFont()
{
    m_uiHeight = 0;
    m_uiCharHeight = 0;
    m_uiFlags = 0;
    m_iGlyphCount = 0;
    m_pcGlyphMap = NULL;
    m_uiTextureWidth = 0;
    m_uiTextureHeight = 0;
    m_fTextureScale = 0.0f;
    m_pfTextureCoords = NULL;
    m_eLastError = ERR_OK;
}
//---------------------------------------------------------------------------
NiFont::NiFont(NiRenderer* pkRenderer) :
    m_spRenderer(pkRenderer)
{
    m_uiHeight = 0;
    m_uiCharHeight = 0;
    m_uiFlags = 0;
    m_iGlyphCount = 0;
    m_pcGlyphMap = 0;
    m_uiTextureWidth = 0;
    m_uiTextureHeight = 0;
    m_fTextureScale = 0.0f; 
    m_pfTextureCoords = NULL;
    m_eLastError = ERR_OK;

    assert(pkRenderer);
}
//---------------------------------------------------------------------------
#if defined(WIN32) && !defined(_XBOX)
//---------------------------------------------------------------------------
NiFont::NiFont(NiRenderer* pkRenderer, unsigned int uiHeight, 
    bool bAntiAlias, bool bPS2, const char* pcFileName, const char* pcFontName,
    int iGlyphCount, char* pcGlyphMap, LOGFONT* pkLogFont) :
    m_spRenderer(pkRenderer)
{
    m_pcGlyphMap = NULL;
    m_uiTextureWidth = 0;
    m_uiTextureHeight = 0;
    m_fTextureScale = 0.0f; 
    m_pfTextureCoords = NULL;
    m_eLastError = ERR_OK;

    m_uiHeight = uiHeight;
    m_uiCharHeight = 0;

    m_iGlyphCount = iGlyphCount;
    if (m_iGlyphCount && pcGlyphMap)
    {
        m_pcGlyphMap = new char[m_iGlyphCount];
        assert(m_pcGlyphMap);
        memcpy((void*)m_pcGlyphMap, (const void*)pcGlyphMap, m_iGlyphCount);
    }
    else
    {
        // Use default glyph map --> ASCII 32 thru 127
        m_iGlyphCount = 128 - 32;
        m_pcGlyphMap = new char[m_iGlyphCount];
        // Fill in the map
        for (int ii = 0; ii < m_iGlyphCount; ii++)
        {
            m_pcGlyphMap[ii] = (char)(ii + 32);
        }
    }

    CreateFont(pkLogFont, pcFontName, bAntiAlias, bPS2);
}
//---------------------------------------------------------------------------
#endif  //#if defined(WIN32) && !defined(_XBOX)
//---------------------------------------------------------------------------
NiFont::~NiFont()
{
    delete[] m_pcGlyphMap;
    delete[] m_pfTextureCoords;
}
//---------------------------------------------------------------------------
NiFont* NiFont::Create(NiRenderer* pkRenderer, const char* pcFontFile)
{
    NiFont* pkFont = new NiFont(pkRenderer);
    if (pkFont)
    {
        if (!pkFont->Load(pcFontFile))
        {
            delete pkFont;
            pkFont = 0;
        }
    }
    return pkFont;
}
//---------------------------------------------------------------------------
void NiFont::GetTextExtent(char* pcText, float& fWidth, float& fHeight)
{
    assert(pcText != NULL);

    float fRowWidth = 0.0f;
    float fRowHeight = m_uiTextureHeight * 
        (TexCoord(0, 3) - TexCoord(0, 1));
    
    fWidth = 0.0f;
    fHeight = fRowHeight;
    while (*pcText)
    {
        char c = *pcText++;
        if (c == '\n')
        {
            fRowWidth = 0.0f;
            fHeight += fRowHeight;
            continue;
        }
        
        if (c >= 32)
        {
            float fTx1 = TexCoord(c - 32, 0);
            float fTx2 = TexCoord(c - 32, 2);
            
            fRowWidth += (fTx2 - fTx1) * m_uiTextureWidth;
            if (fRowWidth > fWidth)
                fWidth = fRowWidth;
        }
    }
}
//---------------------------------------------------------------------------
void NiFont::GetCharExtent(char cChar, float& fWidth, float& fHeight)
{
    assert((unsigned char)cChar >= 32);

    fHeight = m_uiTextureHeight * (TexCoord(0, 3) - TexCoord(0, 1));
        
    float fTx1 = TexCoord(cChar - 32, 0);
    float fTx2 = TexCoord(cChar - 32, 2);
    
    fWidth  = (fTx2 - fTx1) * m_uiTextureWidth;
}
//---------------------------------------------------------------------------
const float* NiFont::GetCharUVPair(char cChar)
{
    assert((unsigned char)cChar >= 32);
    return &m_pfTextureCoords[4 * (cChar - 32)];
}
//---------------------------------------------------------------------------
#if defined(WIN32) && !defined(_XBOX)
//---------------------------------------------------------------------------
bool NiFont::CreateFont(LOGFONT* pkLogFont, const char *pcFontName, 
    bool bAntiAlias, bool bPS2)
{
    char c;

    // Determine texture size
    m_uiTextureWidth = 256;
    m_uiTextureHeight = 256;
    m_fTextureScale = 1.0f;

    int ii;
    unsigned int uiHeight;
    unsigned int uiCharWidth;
    unsigned int uiBold;
    const unsigned int uiItalic = FALSE;
    unsigned int uiStrikeout;
    unsigned int uiUnderline;
    unsigned int uiQuality;
    HFONT hFont = 0;
    HDC hDC = 0;
    HBITMAP hBitmap = 0;
    DWORD* pdwBitmapBits;
    BITMAPINFO bmi;
    unsigned int uiX, uiY;
    char str[2] = "X";
    SIZE size;
    unsigned int uiMaxW, uiMaxH;
    DWORD* pdwDest;

    // Get Max allowed texture width and height
    uiMaxW = 1024;
    uiMaxH = 1024;

    // If font is large, need larger texture.
    // Also, if device can't handle it, scale it down
    if (m_uiHeight > 18)
    {
        if (uiMaxH >= 512)
        {
            m_uiTextureWidth = 512;
            m_uiTextureHeight = 512;
        }
        else
        {
            assert(!"Scaling doesn't work in this release!");
            m_eLastError = ERR_CREATEFAILED;
            return false;
        }
    }

    if (m_uiHeight >= 36)
    {
        if (uiMaxH >= 1024)
        {
            m_uiTextureWidth = 1024;
            m_uiTextureHeight = 1024;
        }
        else
        {
            assert(!"Scaling doesn't work in this release!");
            m_eLastError = ERR_CREATEFAILED;
            return false;
        }
    }

    // Generate an NiPixelData instance...
    const NiPixelFormat& kDesc = NiPixelFormat::RGBA32;

    m_spPixelData = new NiPixelData(m_uiTextureWidth, m_uiTextureHeight,
        kDesc);
    if (m_spPixelData == 0)
    {
        m_eLastError = ERR_PIXELDATAFAILED;
        return false;
    }

    // Allocate the texture coordinate array
    m_pfTextureCoords = new float[4 * m_iGlyphCount];

    // Create the font (Windows font)
    uiHeight = (unsigned int)(m_uiHeight * m_fTextureScale);
    uiBold = pkLogFont->lfWeight;
    m_uiFlags = 0;
    if (uiBold > FW_NORMAL)
        m_uiFlags |= BOLD;
    uiStrikeout = pkLogFont->lfStrikeOut;
    if (uiStrikeout)
        m_uiFlags |= STRIKEOUT;
    uiUnderline = pkLogFont->lfUnderline;
    if (uiUnderline)
        m_uiFlags |= UNDERLINE;
    if (bAntiAlias)
    {
        uiQuality = ANTIALIASED_QUALITY;
        m_uiFlags |= ANTIALIASED;
    }
    else
    {
        uiQuality = NONANTIALIASED_QUALITY;
    }
    uiQuality = (m_uiFlags & ANTIALIASED) ? ANTIALIASED_QUALITY :
        NONANTIALIASED_QUALITY;
    hFont = ::CreateFont(pkLogFont->lfHeight, 0, 0, 0, uiBold, 
        uiItalic, uiUnderline, uiStrikeout, DEFAULT_CHARSET, 
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, uiQuality, 
        VARIABLE_PITCH, pcFontName);
    if (hFont == 0)
    {
        m_eLastError = ERR_INVALIDFONT;
        return false;
    }

    // Create bitmap and DC for the bitmap
    memset((void*)&bmi, 0, sizeof(BITMAPINFOHEADER));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth =  (int)m_uiTextureWidth;
    bmi.bmiHeader.biHeight = -(int)m_uiTextureHeight;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biCompression = BI_RGB;
    bmi.bmiHeader.biBitCount = 32;

    hDC = CreateCompatibleDC(NULL);
    if (hDC == 0)
    {
        m_eLastError = ERR_CREATEFAILED;
        return false;
    }

    hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, 
        (void**)&pdwBitmapBits, NULL, 0);
    if (hBitmap == 0)
    {
        m_eLastError = ERR_CREATEFAILED;
        return false;
    }

    HGDIOBJ hOldBmp = ::SelectObject(hDC, hBitmap);
    HGDIOBJ hOldFont = ::SelectObject(hDC, hFont);

    // Set text properties
    ::SetTextColor(hDC, RGB(255,255,255));
    ::SetBkColor(hDC, 0x00000000);
    ::SetTextAlign(hDC, TA_TOP);

    // Loop through all printable chars & output them to the bitmap.
    // Track texture coords...
    uiX = 0;
    uiY = 0;
    
    str[0] = 'X';
    ::GetTextExtentPoint32(hDC, str, 1, &size);
    m_uiCharHeight  = size.cy;

    // Check the texture dimensions...
    uiCharWidth = size.cx;

    if ((uiCharWidth * m_uiCharHeight) > 
        (m_uiTextureWidth * m_uiTextureHeight))
    {
        // Chances are, we will run out of texture space here!
        MessageBox(0, "Texture may be too small!", "WARNING", MB_OK);
    }

    // Need to make this 'configurable'
    int iSpacing = 4;
    c = 32;
    float* pfTexCoord = m_pfTextureCoords;

    for (ii = 0; ii < m_iGlyphCount; ii++, c++)
    {
        str[0] = c;
        GetTextExtentPoint32(hDC, str, 1, &size);

        if ((unsigned int)(uiX + size.cx + iSpacing) > m_uiTextureWidth)
        {
            uiX  = 0;
            // Enforce the character height. Most fonts will have the
            // same height for all characters, but we will play it safe.
            uiY += m_uiCharHeight + iSpacing;
        }

        ExtTextOut(hDC, uiX + 0, uiY + 0, ETO_OPAQUE, NULL, str, 1, NULL);

        pfTexCoord[0] = ((FLOAT)(uiX + 0)) / m_uiTextureWidth;
        pfTexCoord[1] = ((FLOAT)(uiY + 0)) / m_uiTextureHeight;
        pfTexCoord[2] = ((FLOAT)(uiX + 0 + size.cx)) / 
            m_uiTextureWidth;
        pfTexCoord[3] = ((FLOAT)(uiY + 0 + m_uiCharHeight)) /
            m_uiTextureHeight;
        pfTexCoord += 4;

        uiX += size.cx + iSpacing;
    }

    // Copy into an NiPixelData

    pdwDest = (DWORD*)m_spPixelData->GetPixels();
    for (uiY = 0; uiY < m_uiTextureHeight; uiY++)
    {
        for (uiX = 0; uiX < m_uiTextureWidth; uiX++)
        {
            DWORD dwPixel = pdwBitmapBits[m_uiTextureWidth * uiY + uiX];

#ifdef _DEBUG
            // Each pixel should be a shade of gray:
            DWORD r = dwPixel & 0xff;
            DWORD g = (dwPixel >> 8) & 0xff;
            DWORD b = (dwPixel >> 16) & 0xff;
            assert(r == g && g == b);
#endif
            DWORD dwAlpha = dwPixel & 0xff;

            if (dwPixel)
            {
                if (bPS2)
                {
                    dwAlpha = (DWORD) (dwAlpha * (128.0f / 255.0f));
                }

                *pdwDest++ = (dwAlpha << 24) | 0xffffff;
            }
            else
            {
                // We could set all pixels to (dwAlpha << 24) | 0xffffff, but
                // we'll set completely transparent pixels to 0 so the texture
                // is recognizable if just its rgb channels are viewed.

                *pdwDest++ = 0;
            }
        }
    }



#ifdef _DEBUG
    // Write out a tga file
    {
        // Setup the TGA file header
        struct TargaHeader
        {
            BYTE IDLength;
            BYTE ColormapType;
            BYTE ImageType;
            BYTE ColormapSpecification[5];
            WORD XOrigin;
            WORD YOrigin;
            WORD ImageWidth;
            WORD ImageHeight;
            BYTE PixelDepth;
            BYTE ImageDescriptor;
        } tgaHeader;

        memset(&tgaHeader, 0, sizeof(tgaHeader));
        tgaHeader.IDLength        = 0;
        tgaHeader.ImageType       = 2;
        tgaHeader.ImageWidth      = (WORD)m_uiTextureWidth;
        tgaHeader.ImageHeight     = (WORD)m_uiTextureHeight;
        tgaHeader.PixelDepth      = 32;
        tgaHeader.ImageDescriptor = 0x28;

        char szFileName[_MAX_PATH];

        sprintf(szFileName, "%s%d.tga", pcFontName, m_uiHeight);
        // Create a new file
        FILE* file = fopen(szFileName, "wb");
        if (NULL != file)
        {
            // Write the Targa header and the surface pixels to the file
            fwrite(&tgaHeader, sizeof(TargaHeader), 1, file);

            unsigned int uiSize = m_uiTextureWidth * m_uiTextureHeight * 4;
            BYTE* pchData = (BYTE*)m_spPixelData->GetPixels();
            for (unsigned int ui = 0; ui < uiSize; ui++)
            {
                fwrite(&pchData[ui], 1, 1, file);
            }
            fclose(file);
        }
    }
#endif



    // Create a texture from the pixel data
    CreateTexture();

    ::SelectObject(hDC, hOldFont);
    ::SelectObject(hDC, hOldBmp);

    if (hBitmap)
        DeleteObject(hBitmap);
    if (hDC)
        DeleteDC(hDC);
    if (hFont)
        DeleteObject(hFont);

    return true;
}
//---------------------------------------------------------------------------
#endif  //#if defined(WIN32) && !defined(_XBOX)
//---------------------------------------------------------------------------
bool NiFont::Load(const char* pcFileName)
{
    assert(pcFileName);

    char acStandardPath[NI_MAX_PATH];
    strcpy(acStandardPath, pcFileName);
    NiStandardizeFilePath(acStandardPath);

    NiFile kFile(acStandardPath, NiFile::READ_ONLY);
    if (!kFile)
    {
        m_eLastError = ERR_BADFILE;
        return false;
    }

    return LoadFromStream(kFile);
}
//---------------------------------------------------------------------------
bool NiFont::LoadFromStream(NiBinaryStream& kStream)
{
    unsigned int uiVersion;

    if (!LoadFontHeader(kStream, uiVersion))
        return false;

    LoadPixelData(kStream);
    CreateTexture();

    return true;
}
//---------------------------------------------------------------------------
bool NiFont::LoadFontHeader(NiBinaryStream& kStream, unsigned int &uiVersion)
{
    unsigned int uiMagic;
    NiStreamLoadBinary(kStream, uiMagic);
    if (uiMagic != MAGIC_NUMBER)
    {
        m_eLastError = ERR_BADFILE;
        return false;
    }

    NiStreamLoadBinary(kStream, uiVersion);
    if (uiVersion > ms_uiCurrentVersion)
    {
        m_eLastError = ERR_INVALIDVERSION;
        return false;
    }

    if (uiVersion < 1)
    {
        enum
        {
            NAME_LEN = 128
        };

        char acName[NAME_LEN];
        NiStreamLoadBinary(kStream, acName, NAME_LEN);
    }

    NiStreamLoadBinary(kStream, m_uiHeight);
    NiStreamLoadBinary(kStream, m_uiCharHeight);
    NiStreamLoadBinary(kStream, m_uiFlags);
    NiStreamLoadBinary(kStream, m_iGlyphCount);

    m_pcGlyphMap = new char[m_iGlyphCount];
    assert(m_pcGlyphMap);
    NiStreamLoadBinary(kStream, m_pcGlyphMap, m_iGlyphCount);

    NiStreamLoadBinary(kStream, m_uiTextureWidth);
    NiStreamLoadBinary(kStream, m_uiTextureHeight);
    NiStreamLoadBinary(kStream, m_fTextureScale);

    m_pfTextureCoords = new float[4 * m_iGlyphCount];
    NiStreamLoadBinary(kStream, m_pfTextureCoords, 4 * m_iGlyphCount);

    // Because we're coming from a binary stream rather than an NiStream
    // we have to load each individually.
    NiStreamLoadBinary(kStream, m_kColor.r);
    NiStreamLoadBinary(kStream, m_kColor.g);
    NiStreamLoadBinary(kStream, m_kColor.b);
    NiStreamLoadBinary(kStream, m_kColor.a);

    return true;
}
//---------------------------------------------------------------------------
void NiFont::LoadPixelData(NiBinaryStream& kStream)
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiBitsPerPixel;
    
    NiStreamLoadBinary(kStream, uiWidth);
    NiStreamLoadBinary(kStream, uiHeight);
    NiStreamLoadBinary(kStream, uiBitsPerPixel);

#ifdef PS2
    assert(uiBitsPerPixel == 32 || uiBitsPerPixel == 4);
    const NiPixelFormat& kDesc = (uiBitsPerPixel == 32) ?
        NiPixelFormat::RGBA32 :
        NiPixelFormat::PALA4;
#else
    assert(uiBitsPerPixel == 32);
    const NiPixelFormat& kDesc = NiPixelFormat::RGBA32;
#endif

    m_spPixelData = new NiPixelData(m_uiTextureWidth, m_uiTextureHeight,
        kDesc);

#ifdef PS2
    if (uiBitsPerPixel == 4)
    {
        NiPalette* pkPalette = new NiPalette(true, 16);
        NiPalette::PaletteEntry* pkEntries = pkPalette->GetEntries();
        NiStreamLoadBinary(kStream, pkEntries, 16);
        m_spPixelData->SetPalette(pkPalette);
        m_spPixelData->MarkAsSwizzled(NiPixelFormat::SWIZZLE_PS2);
    }
#endif

    unsigned char* pucPixels = m_spPixelData->GetPixels();
    unsigned int uiBytes = uiWidth * uiHeight * uiBitsPerPixel / 8;
    NiStreamLoadBinary(kStream, pucPixels, uiBytes);
}
//---------------------------------------------------------------------------
#if defined(WIN32) && !defined(_XBOX)
//---------------------------------------------------------------------------
bool NiFont::Save(const char* pcFileName)
{
    OPENFILENAME ofn;
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = 
        "Gamebryo Font Files (*.NFF)\0*.NFF\0"
        "All Files (*.*)\0*.*\0\0";
    ofn.lpstrCustomFilter = NULL;
    ofn.nFilterIndex = 0;

    char acName[NI_MAX_PATH];
    strcpy(acName, pcFileName);
    ofn.lpstrFile = acName;

    ofn.lpstrFileTitle = NULL;

    ofn.nMaxFile = NI_MAX_PATH;

    // Use static storage for directory name so that after user saves one
    // font, the Save dialog will start in the same directory the next time.

    static char sacDir[NI_MAX_PATH];
    static bool sbFirst = true;
    if (sbFirst)
    {
        sacDir[0] = 0;
        sbFirst = false;
    }

    ofn.lpstrInitialDir = sacDir;
    ofn.lpstrTitle = NULL;
    ofn.Flags = OFN_OVERWRITEPROMPT;
    ofn.lpstrDefExt = "NFF";
    BOOL bSave = GetSaveFileName(&ofn);

    if (!bSave)
        return false;

    return SaveDirect(ofn.lpstrFile);
}
//---------------------------------------------------------------------------
bool NiFont::SaveDirect(const char* pcFilename)
{
    NiFile kFile(pcFilename, NiFile::WRITE_ONLY);
    if (!kFile)
    {
        m_eLastError = ERR_BADFILE;
        return false;
    }
    
    WriteToStream(kFile);

    return true;
}
//---------------------------------------------------------------------------
void NiFont::WriteToStream(NiBinaryStream& kStream)
{
    WriteFontHeader(kStream);
    WritePixelData(kStream);
}
//---------------------------------------------------------------------------
void NiFont::WriteFontHeader(NiBinaryStream& kStream)
{
    unsigned int uiMagic = MAGIC_NUMBER;
    // Write the magic number
    NiStreamSaveBinary(kStream, uiMagic);
    NiStreamSaveBinary(kStream, ms_uiCurrentVersion);
    NiStreamSaveBinary(kStream, m_uiHeight);
    NiStreamSaveBinary(kStream, m_uiCharHeight);
    NiStreamSaveBinary(kStream, m_uiFlags);
    NiStreamSaveBinary(kStream, m_iGlyphCount);
    NiStreamSaveBinary(kStream, m_pcGlyphMap, m_iGlyphCount);
    NiStreamSaveBinary(kStream, m_uiTextureWidth);
    NiStreamSaveBinary(kStream, m_uiTextureHeight);
    NiStreamSaveBinary(kStream, m_fTextureScale);
    NiStreamSaveBinary(kStream, m_pfTextureCoords, 4 * m_iGlyphCount);
    NiStreamSaveBinary(kStream, m_kColor);
}
//---------------------------------------------------------------------------
void NiFont::WritePixelData(NiBinaryStream& kStream)
{
    NiPixelData* pkPixelData = NULL;

    if (m_spPixelData)
        pkPixelData = m_spPixelData;
    else
        pkPixelData = m_spTexture->GetSourcePixelData();

    if (!pkPixelData)
        return;

    unsigned int uiWidth = pkPixelData->GetWidth();
    unsigned int uiHeight = pkPixelData->GetHeight();
    NiStreamSaveBinary(kStream, uiWidth);
    NiStreamSaveBinary(kStream, uiHeight);

    unsigned int uiBitsPerPixel = pkPixelData->GetPixelFormat().
        GetBitsPerPixel();
    assert(uiBitsPerPixel == 32 || uiBitsPerPixel == 4);
    NiStreamSaveBinary(kStream, uiBitsPerPixel);

    if (uiBitsPerPixel == 4)
    {
        const NiPalette* pkPalette = pkPixelData->GetPalette();
        const NiPalette::PaletteEntry* pkEntries = pkPalette->GetEntries();
        NiStreamSaveBinary(kStream, pkEntries, 16);
    }

    unsigned char* pucPixels = pkPixelData->GetPixels();
    unsigned int uiBytes = uiWidth * uiHeight * uiBitsPerPixel / 8;
    NiStreamSaveBinary(kStream, pucPixels, uiBytes);
}
//---------------------------------------------------------------------------
#endif  //#if defined(WIN32) && !defined(_XBOX)
//---------------------------------------------------------------------------
void NiFont::CreateTexture()
{
    assert(m_spPixelData != NULL);

    m_spTexture = NiSourceTexture::Create(m_spPixelData);

    // Clear the Creation Pixel Data
    m_spPixelData = NULL;
}
//---------------------------------------------------------------------------
void NiFont::GetViewerStrings(NiTArray<char*>* pStrings)
{
    pStrings->Add(NiGetViewerString(NiFont::m_RTTI.GetName()));
    pStrings->Add(NiGetViewerString("m_uiHeight", m_uiHeight));
    pStrings->Add(NiGetViewerString("m_uiCharHeight", m_uiCharHeight));
    pStrings->Add(NiGetViewerString("m_uiFlags", m_uiFlags));
    pStrings->Add(NiGetViewerString("m_iGlyphCount", m_iGlyphCount));
    pStrings->Add(NiGetViewerString("m_uiTextureWidth", m_uiTextureWidth));
    pStrings->Add(NiGetViewerString("m_uiTextureHeight", m_uiTextureHeight));
    pStrings->Add(NiGetViewerString("m_fTextureScale", m_fTextureScale));
}
//---------------------------------------------------------------------------

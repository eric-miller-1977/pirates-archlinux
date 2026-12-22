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
#include "SplashScreen.h"

#include <NiSourceTexture.h>
#include <NiApplication.h>
#include <NiRenderer.h>

//---------------------------------------------------------------------------
// Initializes the splash screen instance. Will create the NiScreenTexture
// used to display the splash screens.
//---------------------------------------------------------------------------
bool SplashScreen::Initialize(NiRenderer* pkRenderer)
{
    // We need to clear out any existing textures, just to be safe...
    Shutdown();

    if (!pkRenderer)
        return false;

    m_spRenderer = pkRenderer;

    // Create our screen texture
    m_spScreenTexture = new NiScreenTexture(0);
    if (m_spScreenTexture == 0)
        return false;

    // There are currently no images, so set the index to invalid
    m_iCurrImage = -1;

    m_bInitialized = true;

    return true;
}
//---------------------------------------------------------------------------
// Shuts the splash screen instance down, freeing any resources used.
//---------------------------------------------------------------------------
bool SplashScreen::Shutdown()
{
    // Free our resources
    m_spScreenTexture = 0;
    m_iCurrImage = -1;
    m_aspImages.RemoveAll();

    m_spRenderer = 0;

    m_bInitialized = false;

    return true;
}
//---------------------------------------------------------------------------
// Add an image to the splash screen collection. The return value is the
// index that image should be referred to as.
//---------------------------------------------------------------------------
int SplashScreen::AddImage(char* pszImage)
{
    // Check the parameters
    if (!pszImage || (strcmp(pszImage, "") == 0))
        return -1;

    // See if the image already exists!!!
    int iIndex = GetImage(NiApplication::ConvertMediaFilename(pszImage));
    if (iIndex != -1)
        return iIndex;

    NiSourceTexturePtr spTexture;
    NiTexture::FormatPrefs kPrefs;

    // This needs to switch based on the platform!!!
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;

    // Create the texture
    spTexture = NiSourceTexture::Create(
        NiApplication::ConvertMediaFilename(pszImage));
    if (spTexture == 0)
        return -1;

    // Add it to our list
    iIndex = m_aspImages.AddFirstEmpty(spTexture);

    return iIndex;
}
//---------------------------------------------------------------------------
// Change the image at the given index.
//---------------------------------------------------------------------------
bool SplashScreen::SetImage(int iImage, char* pszImage)
{
    // Check the parameters
    if (!pszImage || (strcmp(pszImage, "") == 0))
        return false;

    // If the image is already at this index, quick-out
    int iIndex = GetImage(NiApplication::ConvertMediaFilename(pszImage));
    if (iIndex == iImage)
    {
        return true;
    }
    else
    if (iIndex != -1)
    {
        // The image is already loaded, but at another index...
        // Just copy the pointer!
        m_aspImages.SetAt(iImage, m_aspImages.GetAt(iIndex));
        return true;
    }

    NiSourceTexturePtr spTexture;
    NiTexture::FormatPrefs kPrefs;

    // This needs to switch based on the platform!!!
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;

    // Create the texture
    spTexture = NiSourceTexture::Create(
        NiApplication::ConvertMediaFilename(pszImage));
    if (spTexture == 0)
        return false;

    // Insert it in our list
    m_aspImages.SetAt(iImage, spTexture);

    return true;
}
//---------------------------------------------------------------------------
// Remove the given image from the splash screen instance.
//---------------------------------------------------------------------------
void SplashScreen::RemoveImage(int iImage)
{
    // Just set the entry at this index to 0. The smart pointer will delete
    // the texture if it is ref-counted at 0 when this occurs.
    m_aspImages.SetAt(iImage, 0);
}
//---------------------------------------------------------------------------
// Set the current image to the one at the given index. This function will
// also clear the screen texture instance of any set rects, and then call
// DetermineImagePosition to 'place' the image within the screen rect.
//---------------------------------------------------------------------------
bool SplashScreen::SetCurrentImage(int iImage)
{
    // Check if we already have this image set
    if (m_iCurrImage == iImage)
        return true;

    // Ensure that we have a valid screen texture.
    if (m_spScreenTexture == 0)
        return false;

    // Grab the image
    NiSourceTexturePtr spTexture = m_aspImages.GetAt(iImage);
    if (spTexture == 0)
        return false;

    // Set it as the current image
    m_spScreenTexture->SetTexture(spTexture);
    m_iCurrImage = iImage;

    // Clear the screen texture rect array
    m_spScreenTexture->RemoveAllScreenRects();

    // Determine the proper position values...
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiBBWidth = m_spRenderer->GetBackbufferWidth();
    unsigned int uiBBHeight = m_spRenderer->GetBackbufferHeight();
    unsigned int uiLeft;
    unsigned int uiTop;

    if (!DetermineImagePosition(iImage, spTexture, uiBBWidth, uiBBHeight, 
        uiWidth, uiHeight, uiLeft, uiTop))
    {
        return false;
    }

    // Add the screen rect
    m_spScreenTexture->AddNewScreenRect(uiTop, uiLeft, uiWidth, 
        uiHeight, 0, 0);

    // Mark as changed to force a repack of the buffers
    m_spScreenTexture->MarkAsChanged(NiScreenTexture::EVERYTHING_MASK);
    
    return true;
}
//---------------------------------------------------------------------------
// Derived splash screen instance will override this function to allow for
// custom placement of images based on their index value.
//---------------------------------------------------------------------------
bool SplashScreen::DetermineImagePosition(int iImage, NiTexture* pkTexture, 
    unsigned int uiBackBuffW, unsigned int uiBackBuffH, 
    unsigned int& uiWidth, unsigned int& uiHeight,
    unsigned int& uiLeft, unsigned int& uiTop)
{
    if (!pkTexture)
        return false;

    // The base implementation centers the image on screen
    // Determine the proper position values...
    uiWidth = pkTexture->GetWidth();
    uiHeight = pkTexture->GetHeight();
    uiLeft = (uiBackBuffW - uiWidth) / 2;
    uiTop = (uiBackBuffH - uiHeight) / 2;

    return true;
}
//---------------------------------------------------------------------------
// Render the splash screen
//---------------------------------------------------------------------------
bool SplashScreen::Draw(void)
{
    if (!m_spScreenTexture)
        return false;

    m_spScreenTexture->Draw(m_spRenderer);

    return true;
}
//---------------------------------------------------------------------------
// Grab the image index for the given name. Return -1 if image not found.
//---------------------------------------------------------------------------
int SplashScreen::GetImage(const char* pszImage)
{
    int iSize = m_aspImages.GetSize();
    for (int ii = 0; ii < iSize; ii++)
    {
        NiSourceTexture* pkTexture = m_aspImages.GetAt(ii);
        if (pkTexture && pkTexture->GetFilename())
        {
            if (strcmp(pszImage, pkTexture->GetFilename()) == 0)
                return ii;
        }
    }

    return -1;
}
//---------------------------------------------------------------------------

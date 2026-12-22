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

#ifndef COLORPICKER_H
#define COLORPICKER_H

#include "ObjectPickShader.h"

#include <NiD3DRendererHeaders.h>
#include <NiMain.h>

#if defined(_DX9)
    #include <NiDX9RenderedTextureData.h>
    typedef NiDX9RenderedTextureData NiD3DRenderedTextureData;
#elif defined(_DX8)
    #include <NiDX8RenderedTextureData.h>
    typedef NiDX8RenderedTextureData NiD3DRenderedTextureData;
#elif defined(_XBOX)
    #include <NiXBoxRenderedTextureData.h>
    typedef NiXBoxRenderedTextureData NiD3DRenderedTextureData;
#endif

class ColorPicker : public NiRefObject
{
public:
    ColorPicker(NiRenderer* pkRenderer, unsigned int uiScreenW, 
        unsigned int uiScreenH);
    ~ColorPicker();

    void StartPick(NiCamera* pkCamera, unsigned int uiPickX, 
        unsigned int uiPickY);
    void RecursivePickRender(NiAVObject* pkObject);
    const NiAVObject* EndPick();

    void ToggleZBuffer();

    NiRenderedTexture* GetRenderTexture()
    {
        return m_spRenderTexture;
    };

protected:
    void CreateRenderTarget();
    void CreatePropertyAndEffectStates();
    void CreateShader();

    // Functions for handling device reset
    static bool ResetNotificationFunction(bool bBeforeReset, void* pvData);
    bool HandleReset(bool bBeforeReset);

    NiRendererPtr m_spRenderer;
    D3DDevicePtr m_pkD3DDevice;

    //  Width/Height parameters
    static unsigned int ms_uiDefaultPickW;
    static unsigned int ms_uiDefaultPickH;

    unsigned int m_uiScreenWidth;
    unsigned int m_uiScreenHeight;

    //  Last pick...
    unsigned int m_uiLastPickX;
    unsigned int m_uiLastPickY;

    NiCameraPtr m_spCamera;

    //  Viewport rect
    float m_fScaleHorz;
    float m_fScaleVert;
    NiFrustum m_kSaveFrustum;

    //  The target rendering surface...
    D3DFORMAT m_eFormat;
    NiRenderedTexturePtr m_spRenderTexture;
    D3DTexturePtr m_pkD3DTexture;
    D3DTexturePtr m_pkD3DReadTexture;

    //  PropertyState for Z buffering
    NiPropertyStatePtr m_spPropertyState;

    //  Shader for setting up the pick rendering
    ObjectPickShaderPtr m_spObjPickShader;

    bool m_bFirstObject;
    NiGeometry* m_pkFirstGeom;
    NiD3DShaderPtr m_spFirstShader;
};

typedef NiPointer<ColorPicker> ColorPickerPtr;

#endif  //#ifndef COLORPICKER_H

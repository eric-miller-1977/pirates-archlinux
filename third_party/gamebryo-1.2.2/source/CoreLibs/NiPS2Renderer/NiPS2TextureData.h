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

#ifndef NIPS2TEXTUREDATA_H
#define NIPS2TEXTUREDATA_H

#include "NiTexture.h"
#include "NiTexturingProperty.h"

class NiPS2GifDma;
class NiPS2Renderer;
class NiPS2VramSrcTxfr;
class NiPS2VramManager;

class NiPS2TextureData : public NiTexture::RendererData
{
public:
    // *** begin NDL internal use only ***
    NiPS2TextureData(NiTexture* pkTexture);
    virtual ~NiPS2TextureData();

    virtual unsigned int ApplyTextureModes(
        NiTexturingProperty::ApplyMode eApply, u_long128* puqRegData,
        int iL, int iK) = 0;

    void SetFilterFlag(NiTexturingProperty::FilterMode eFilterMode);
    virtual void RemoveFromVRAM(NiPS2VramManager* pkVramMgr) = 0;

    bool GetIsThreePass() const;
    virtual bool IsSource() const;

    unsigned int GetWidthLog() const;
    unsigned int GetHeightLog() const;
    unsigned int GetPSM() const;
    // *** end NDL internal use only ***

protected:
    virtual void Format() = 0;
    void FormatBase();

    static unsigned char 
        GetSceTexFunc(NiTexturingProperty::ApplyMode eApplyMode);

    unsigned char m_ucFilterFlag;
    unsigned char m_ucPSM;
    unsigned char m_ucIsThreePass;
    unsigned int m_uiLogWidth;
    unsigned int m_uiLogHeight;

    static unsigned int ms_auiNiFilterToSce[
        NiTexturingProperty::FILTER_MAX_MODES];
    static unsigned char ms_aucNiApplyToSce[
        NiTexturingProperty::APPLY_MAX_MODES];
};

#include "NiPS2TextureData.inl"

#endif // NIPS2TEXTUREDATA_H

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

#ifndef NITEXTUREBROWSER_H
#define NITEXTUREBROWSER_H

#include "NiConsole.h"

#include <NiAVObject.h>
#include <NiMaterialProperty.h>
#include <NiTexturingProperty.h>
#include <NiTextureEffect.h>
#include <NiColor.h>

#ifdef PS2
#define LK_EDIT
#endif

class NiTextureBrowser
{
public:
    class Entry
    {
    public:
        Entry() {}
        Entry(const NiMaterialProperty* pkMaterial,
            NiTexturingProperty* pkTexProp);
        
        const NiMaterialProperty* GetMaterial() const;
        NiTexturingProperty* GetTexturingProperty() const;
        NiTexturingProperty::Map* GetCurrentMap();
        
        void SwitchMap(int iAmt);
#ifdef LK_EDIT
        void ModifyLValue(int iAmt);
        void ModifyKValue(int iAmt);
#endif
        
        void AddMapString(unsigned int x, unsigned int y, NiConsole& kConsole);
        
    protected:
        enum
        {
            MAX_DECALS = 3,
            MAX_MAPS = NiTexturingProperty::DECAL_BASE + MAX_DECALS
        };
        
        const NiMaterialProperty* m_pkMaterial;
        NiTexturingProperty* m_pkTexProp;
        unsigned int m_uiMap;
    };

    NiTextureBrowser(NiTexture* pkSourceTexture,
        unsigned int uiCharacterWidth, unsigned int uiCharacterHeight,
        unsigned int uiColumns, unsigned int uiPosX, unsigned int uiPosY,
        NiAVObject* pkScene);
    ~NiTextureBrowser();

    bool HasEntries() const;
    void Draw(NiRenderer* pkRenderer);

    bool GetActive();
    void SetActive(bool bActive);

    void ButtonPress(unsigned int uiNewButtons, unsigned int uiButtons,
        bool& bExit);
    void HandlePadLUp();
    void HandlePadLDown();
    void HandlePadLeftRight(unsigned int uiButtons, int iMul);

#if defined(PS2) && defined(LK_EDIT)
    void WriteBack();
#endif

protected:
    enum
    {
        MATERIAL_NAME,
        MAP,
        TEXTURE_NAME,
        SIZE,
        FILTER,
#ifdef LK_EDIT
        L_VALUE,
        K_VALUE,
#endif
        EXIT,
        MODIFIER_COUNT
    };

    void CreateTextureArray(NiAVObject* pkScene);
    void CreateTextureArray(NiTSet<Entry>& kEntries,
        NiAVObject* pkObject, const NiMaterialProperty* pkMaterial);
    void ChangeCurrentEntry(int iDelta);

    static int CompareEntryTexProp(const void* pvEntry0,
        const void* pvEntry1);

    NiConsole m_kConsole;
    unsigned int m_uiCurrentModifier;
    bool m_bActive;
    Entry* m_pkEntries;
    unsigned int m_uiEntries;
    unsigned int m_uiCurrentEntry;
    float m_afRepeatTime[MODIFIER_COUNT];
    bool m_abSelectable[MODIFIER_COUNT];
};

//---------------------------------------------------------------------------
inline bool NiTextureBrowser::GetActive()
{
    return m_bActive;
}

//---------------------------------------------------------------------------
inline void NiTextureBrowser::SetActive(bool bActive)
{
    m_bActive = bActive;
    m_uiCurrentModifier = 0;
}

//---------------------------------------------------------------------------
inline bool NiTextureBrowser::HasEntries() const
{
    return m_uiEntries > 0;
}

// NiTextureBrowser::Entry

//---------------------------------------------------------------------------
inline const NiMaterialProperty* NiTextureBrowser::Entry::GetMaterial() const
{
    return m_pkMaterial;
}

//---------------------------------------------------------------------------
inline NiTexturingProperty* NiTextureBrowser::Entry::GetTexturingProperty()
    const
{
    return m_pkTexProp;
}

//---------------------------------------------------------------------------
inline NiTexturingProperty::Map* NiTextureBrowser::Entry::GetCurrentMap()
{
    return m_pkTexProp->GetMaps().GetAt(m_uiMap);
}

#endif  // NITEXTUREBROWSER_H
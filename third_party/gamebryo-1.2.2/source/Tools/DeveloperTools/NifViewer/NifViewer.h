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

#ifndef NIFVIEWER_H
#define NIFVIEWER_H

#include <NiApplication.h>
#include <NiTSet.h>
#include "NiMenu.h"

class NiTextureBrowser;
class NiStats;

class NifViewer : public NiApplication
{
public:
    NifViewer();
    virtual bool Initialize();
    virtual void Terminate();
    virtual void OnIdle();

//    virtual bool OnPadButtonPress(NiGamePad::Button eButton, 
//        long lModifiers);

    virtual void ProcessInput();

protected:
    struct Camera
    {
        NiCameraPtr m_spCamera;
        NiMatrix3 m_kInitialRot;
        NiPoint3 m_kInitialPos;
    };

    // scene creation/destruction
    bool CreateScene(const char *pcFileName);
    void CloseScene();
    bool SceneIsOpen() const;
    void Precache(NiAVObject* pkObject, unsigned int uiPrecacheFlags);
    void Traverse(NiAVObject* pkObject, bool& bNeedAlphaSort);

    // camera
    void CreateDefaultCamera();
    void CalcCameraFrustum(NiCamera *pkCamera) const;
    void CalcInitialCameraTransform(NiCamera *pkCamera) const;
    void SelectCamera(unsigned int uiCamera);
    void AddCamera(NiCamera *pkCamera);
    NiCamera *GetCamera(unsigned int i) const;
    
    // response to menu commands
    void OpenFile();
    void RequestScreenCapture();
    void ScreenCapture();
    void ViewReset();
    void ToggleWireframe(NiMenu::Entry* pkEntry);
#ifdef PS2
    void ToggleDither();
    void ToggleVSync(NiMenu::Entry* pkEntry);
    void ToggleSmartMip(NiMenu::Entry* pkEntry);
#endif
    void ResetAnimationTime(bool bUpdate);
    void ToggleTumbleMode(NiMenu::Entry* pkEntry);
    void AdjustRotationSpeed(bool bFaster);
    void AdjustTranslationSpeed(bool bFaster);
    void AdjustAnimationSpeed(float fAnimationSpeed);

    void SwitchCamera(int iIncrement);
    
    // misc
    void AttachGamePad();

    //  Menu
    void CreateMenu();
    void CreateMenuFile();
    void CreateMenuView();
    void CreateMenuAnimation();
    void CreateMenuGamepad();
#ifdef PS2
    void CreateMenuBuffers();
#endif

    static void MenuExecuteCallback(NiMenu::Entry* pkEntry, void* pvData);
    void OnMenuCommand(NiMenu::Entry* pkEntry);

    void DestroyMenu();

    enum MenuCommand
    {
        // File
        LKSAVE,
        SCREEN_SHOT,
        EXIT,

        // Edit
        LKEDIT,

        // View
        WIRE,
        VRAM,
        SMART_MIP,
        VIEW_RESET,
        STATS,
        VSYNC,

        // View->Sorter
        SORTER_NONE,
        SORTER_ALPHA,
        SORTER_TEXTURE,

        // Animation
        FREEZE,
        ANIMATION_TIME_RESET,
        LOOP,
        ANIMATE_FASTER,
        ANIMATE_SLOWER,
        ANIMATE_SPEED_RESET,

        // Gamepad
        TUMBLE,
        ROTATE_FASTER,
        ROTATE_SLOWER,
        TRANSLATE_FASTER,
        TRANSLATE_SLOWER,

        Z24,
        Z16,

        COLOR32,
        COLOR16,
        DITHER,

        // SELECT_CAMERA must be the last enumerated command since it is used
        // to create a variable number of entries in a submenu of the View menu.
        SELECT_CAMERA,

        NUM_COMMANDS
    };

    void CreateTextureBrowser();
    void DestroyTextureBrowser();
    void ActivateTextureBrowser();
    void DeactivateTextureBrowser();

#ifdef PS2
    void SetFBPSM(unsigned int uiFBPSM);
    void SetZBPSM(unsigned int uiZBPSM);
    void ConfigureVRAM();

    void SetSmartMip(NiAVObject* pkObject, bool bSmartMip);
    
    //  Nif output
    void SaveScene();
#endif

    //  Create the camera list
    void CreateCameraList(NiAVObject* pkObject);

    bool m_bMaxImmerseMode;
    bool m_bSaveNifEnable;
    
    // data
    NiObjectPtr* m_pspNifObjects;
    unsigned int m_uiNifObjCnt;
    
    NiNodePtr m_spCenterNode;
    NiTSet<Camera> m_kCameras;
    NiTArray<NiLightPtr> m_kLights;
    NiWireframePropertyPtr m_spWireframe;
    NiDitherPropertyPtr m_spDither;
    NiAlphaAccumulatorPtr m_spAlphaAccumulator;
    NiTextureAccumulatorPtr m_spTextureAccumulator;
    NiTurret m_kTurret;
    unsigned int m_uiActiveCamera;
    float m_fRotSpeed, m_fTrnSpeed;
    int m_iRotSpeed, m_iTrnSpeed;
    float m_fAnimationSpeed;
    float m_fLoopTime;
    bool m_bLoop;
    bool m_bTumble;
    bool m_bFreeze;
    bool m_bCompress;
    unsigned int m_uiFramesTilCapture;

    // allow setting of near and far plane via the command line
    float m_fAppNear, m_fAppFar;
    
    // file to view (from command line)
    char m_acFileName[NI_MAX_PATH];

    NiTexturePtr m_spFontTexture;
    unsigned int m_uiFontHeight;
    unsigned int m_uiFontWidth;
    unsigned int m_uiFontColumns;

    NiMenu* m_pkMenu;
    NiTextureBrowser* m_pkTextureBrowser;

#ifdef PS2
    NiMenu::Entry* m_pkColor32;
    NiMenu::Entry* m_pkColor16;
    NiMenu::Entry* m_pkZ24;
    NiMenu::Entry* m_pkZ16;
    NiMenu::Entry* m_pkDither;
    bool m_bSmartMip;
#endif

    NiMenu::Entry* m_pkCameraEntry;
    NiMenu::Entry* m_pkSorterNoneEntry;
    NiMenu::Entry* m_pkSorterAlphaEntry;
    NiMenu::Entry* m_pkSorterTextureEntry;
    NiMenu::Entry* m_pkAnimateSpeedEntry;
    NiMenu::Entry* m_pkRotateSpeedEntry;
    NiMenu::Entry* m_pkTranslateSpeedEntry;

    NiStats* m_pkStats;
    bool m_bStatsEnabled;
};

#endif // NIFVIEWER_H

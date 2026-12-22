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

#ifndef OBJECTPICK_H
#define OBJECTPICK_H

#include "ColorPicker.h"
#include <NiApplication.h>
#include <NiCursor.h>
#include <NiFont.h>
#include <NiString2D.h>

class ObjectPick : public NiApplication
{
public:
    ObjectPick ();

    virtual bool Initialize();
    virtual void OnIdle();
    virtual void Terminate();

    virtual void ProcessInput();

protected:

    void HandleMouse();
    void HandleKeyboard();
    void HandleGamePad();

    virtual bool CreateScreenSpaceCamera();
    virtual bool CreateScene();

    NiNodePtr CreateRoom();
    void RemoveLights(NiAVObject* pkObject);
    void ResetAnimation(NiAVObject* pkObject);

    bool CreateViewScreenGeometry();
    bool CreatePicker();

    void PerformPick();

    const NiAVObject* GetPickedObject();

    void SceneTranslateX(float fFactor);
    void SceneTranslateY(float fFactor);
    void SceneTranslateZ(float fFactor);
    void SceneRotateX(float fAngle);
    void SceneRotateY(float fAngle);
    void SceneRotateZ(float fAngle);
    void SceneScaleUp(float fFactor);
    void SceneScaleDown(float fFactor);

    void QuitObjectPick();

    bool CreateMousePointer();

    NiNodePtr m_spHarley;
    NiNodePtr m_spClone;

    NiCursorPtr m_spCursor;

    ColorPickerPtr m_spColorPicker;

    NiFontPtr m_spFont;
    NiString2DPtr m_spText;
    unsigned int m_uiPickNumber;

    bool m_bPickWholeScene;

    const NiAVObject* m_pkCurrentPick;

    static const char* ms_pcFilename;
};

#endif  //#ifndef OBJECTPICK_H

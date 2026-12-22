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

#include "MaxImmerse.h"

#ifdef ALLOW_VIEWPORT_RENDERER
#include <MiViewportConfigurableUIMap.h>
#include <MiResource.h>

//---------------------------------------------------------------------------

MiViewportConfigurableUIMap::MiViewportConfigurableUIMap(
                                          NiConfigurableUIMap* pkUIMap,
                                          NiWin32SceneViewerWindow* pkWindow)
{
    CHECK_MEMORY();
    assert(pkUIMap != NULL);
    NiConfigurableUIMap::NiConfigurableUIMap();
   
    m_pcName = new char[strlen(pkUIMap->GetName())+1];
    strcpy(m_pcName, pkUIMap->GetName());
    

    m_pkKeyboardMap        = new NiSceneCommandList();
    for(unsigned int ui =0 ; ui < pkUIMap->GetKeyboardList()->GetSize(); ui++)
    {
        NiSceneCommandInfo* pkInfo = pkUIMap->GetKeyboardList()->GetAt(ui);
        if(pkInfo)
        {
            m_pkKeyboardMap->Add(pkInfo->Clone());
        }
    }

    m_pkMouseMap        = new NiSceneCommandList();
    for(ui =0 ; ui < pkUIMap->GetMouseList()->GetSize(); ui++)
    {
        NiSceneCommandInfo* pkInfo = pkUIMap->GetMouseList()->GetAt(ui);
        if(pkInfo)
        {
            m_pkMouseMap->Add(pkInfo->Clone());
        }
    }
    
    m_pkGamePadMap        = new NiSceneCommandList();
    for(ui =0 ; ui < pkUIMap->GetGamePadList()->GetSize(); ui++)
    {
        NiSceneCommandInfo* pkInfo = pkUIMap->GetGamePadList()->GetAt(ui);
        if(pkInfo)
        {
            m_pkGamePadMap->Add(pkInfo->Clone());
        }
    }
    
    m_pkExternalMap = new NiTQueue<NiSceneCommand*>(50);
    m_iCommandMode = 0;
    m_pkWindow = pkWindow;
}
//---------------------------------------------------------------------------

NiTQueue<NiSceneCommand*>* MiViewportConfigurableUIMap::CreateMouseCommands()
{ 
    CHECK_MEMORY();
    if(!m_bUseMaxMouseCommands)
        return NiConfigurableUIMap::CreateMouseCommands();
    
    if(m_pkMouse == NULL)
        return NULL;

    int iX = 0;
    int iY = 0;
    m_pkMouse->GetCurrentMouseLocation(iX,iY);
    int iPrevX = 0;
    int iPrevY = 0;
    m_pkMouse->GetPreviousMouseLocation(iPrevX, iPrevY);
    if(iPrevX == -1 || iPrevY == 0)
        iPrevX = iX;
    if(iPrevY == -1 || iPrevY == 0)
        iPrevY = iY;
    
    int iDx = iX - iPrevX;
    int iDy = iY - iPrevY;

    m_pkMouse->UpdatePreviousMousePosition(iX, iY);
    NiTQueue<NiSceneCommand*>* pkQueue = new NiTQueue<NiSceneCommand*>(25);
    NiSceneCommand* pkCommand = NULL;
                
    if(m_pkMouse->ButtonIsDown(NiSceneMouse::SCENEMOUSE_LBUTTON))
    {
        switch(m_iCommandMode)
        {
            case CID_ZOOMVIEW:
            case CID_ZOOMALL:
            case CID_CAMPERSP:
            case CID_CAMDOLLY:
            case CID_CAMFOV:
                {
                    NiPoint3 kPoint(-iDy, 0.0f, 0.0f);
                    pkCommand = 
                        new NiCameraTranslateCommand(kPoint, false);
                }
                break;                      
            case CID_PANVIEW:
            case CID_CAMTRUCK:
                {
                    NiPoint3 kPoint(0.0f, iDy,-iDx);
                    pkCommand = 
                        new NiCameraTranslateCommand(kPoint, false);
                }
                break;                   
            case CID_ROTATEVIEW:
            case CID_CAMROTATE :
                {
                    if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_CONTROL ))
                    {
                        NiSceneViewer* pkViewer = m_pkWindow->GetSceneViewer();
                        NiNode* pkScene = pkViewer->GetScene();
                        NiPoint3 kSceneOrigin = 
                            pkScene->GetWorldBound().GetCenter();
                        NiPoint3 kPoint(0.0f, iDx, iDy);
                        pkCommand = new NiCameraTumbleCommand(kPoint, 
                            NiPoint3::ZERO, false); 
                    }
                    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_SHIFT))
                    {
                        NiPoint3 kPoint(iDy, iDx, 0.0f);
                        pkCommand = new NiCameraRotateCommand(kPoint, false);
                    }
                    else
                    {
                        NiPoint3 kPoint(0.0f, iDx, iDy);
                        pkCommand = new NiCameraTumbleCommand(kPoint, 
                            NiPoint3::ZERO, false);
                    }
                }break;                  
            case CID_CAMROLL:
                {
                    NiPoint3 kRotationAnglesInDegrees(0.0f, 0.0f, iDx);
                    pkCommand = 
                        new NiCameraRotateCommand(kRotationAnglesInDegrees,
                                                          false);
                }
                break;                   
            default:
                break;
        }
    }

    if (m_pkMouse->ButtonIsDown(NiSceneMouse::SCENEMOUSE_MBUTTON) && 
        (m_iCommandMode == CID_ROTATEVIEW || m_iCommandMode == CID_CAMROTATE))
    {
        NiPoint3 kPoint(0.0f, iDy,-iDx);
        pkQueue->Add(new NiCameraTranslateCommand(kPoint, false));
    }

    short sWheelDelta = m_pkMouse->GetWheelDelta();
    if( sWheelDelta != 0)
    {
        NiPoint3 kPoint(sWheelDelta,0.0f, 0.0f);
        pkQueue->Add(new NiCameraTranslateCommand(kPoint, false));
    }

    pkQueue->Add(pkCommand);
    return pkQueue;
}
//---------------------------------------------------------------------------
NiTQueue<NiSceneCommand*>* 
MiViewportConfigurableUIMap::CreateKeyboardCommands()
{
    CHECK_MEMORY();
    if(!m_bUseMaxMouseCommands)
        return NiConfigurableUIMap::CreateKeyboardCommands();
    
    if(m_pkKeyboard == NULL || m_pkWindow == NULL)
        return NULL;

    NiSceneViewer* pkViewer = m_pkWindow->GetSceneViewer();
    int iNumCameras = pkViewer->GetCameraCount();

    NiTQueue<NiSceneCommand*>* pkQueue = new NiTQueue<NiSceneCommand*>(25);
    
    if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_F)) // Front
    {
        pkQueue->Add(new NiCameraCutToCommand(-2));
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_K)) // Back
    {
        pkQueue->Add(new NiCameraCutToCommand(-3));
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_T)) // Top
    {
        pkQueue->Add(new NiCameraCutToCommand(-4));
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_B)) // Bottom
    {
        pkQueue->Add(new NiCameraCutToCommand(-5));
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_L)) // Left
    {
        pkQueue->Add(new NiCameraCutToCommand(-6));
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_R)) // Right
    {
        pkQueue->Add(new NiCameraCutToCommand(-7));
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_P)) // Perspective
    {
        pkQueue->Add(new NiCameraCutToCommand(-1));
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_C) &&
            m_pkKeyboard->GetDeviceState(NiSceneKeyboard::KEY_C) 
            == NiDevice::PRESSED ) // Camera Selection Dialog
    {
        if(pkViewer->GetCameraCount() == 8)
            pkQueue->Add(new NiCameraCutToCommand(0));
        else
            pkQueue->Add(DoCameraMenu());  
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_E)) // Zoom Extents
    {
        pkQueue->Add(new NiCameraZoomExtentsCommand());
    }
    else if(m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_Z) && 
            m_pkKeyboard->KeyIsDown(NiSceneKeyboard::KEY_CONTROL)) // Zoom Extents
    {
        pkQueue->Add(new NiCameraZoomExtentsCommand());
    }
    else 
    {
        delete pkQueue;
        return NiConfigurableUIMap::CreateKeyboardCommands();
    }
    return pkQueue;
}
//---------------------------------------------------------------------------

void MiViewportConfigurableUIMap::SetUseMaxMouseCommands(bool bUseMaxMouse)
{
    this->m_bUseMaxMouseCommands = bUseMaxMouse;
}
//---------------------------------------------------------------------------
bool MiViewportConfigurableUIMap::GetUseMaxMouseCommands()
{ 
    return m_bUseMaxMouseCommands;
}
//---------------------------------------------------------------------------
int  MiViewportConfigurableUIMap::GetMode()
{ 
    return m_iCommandMode;
}
//---------------------------------------------------------------------------
void MiViewportConfigurableUIMap::SetMode(int iMode)
{ 
    m_iCommandMode = iMode;
}
//---------------------------------------------------------------------------
void 
MiViewportConfigurableUIMap::ModeChanged(CommandMode *oldM, CommandMode *newM)
{
    if(!newM)
        return;
    /*
    char acString[256];
    sprintf(acString, "Command Mode: %d\n Class: %d\n SuperClass: %d\n", 
        newM->ID(),newM->Class(),newM->SuperClass());
    NiMessageBox(acString, "Command Mode Changed!");
    */

    switch(newM->ID())
    {
        case CID_ZOOMVIEW:
            m_iCommandMode = newM->ID();
            break;
      /* case CID_ZOOMREGION:
            m_iCommandMode = newM->ID();
            break;*/
        case CID_PANVIEW:
            m_iCommandMode = newM->ID();
            break;
        case CID_ROTATEVIEW:
            m_iCommandMode = newM->ID();
            break;
        case CID_ZOOMALL:
            m_iCommandMode = newM->ID();
            break;
        case CID_CAMFOV:
            m_iCommandMode = newM->ID();
            break;     
        case CID_CAMDOLLY  :
            m_iCommandMode = newM->ID();
            break;                  
        case CID_CAMPERSP :
            m_iCommandMode = newM->ID();
            break;                   
        case CID_CAMTRUCK :
            m_iCommandMode = newM->ID();
            break;                   
        case CID_CAMROTATE :
            m_iCommandMode = newM->ID();
            break;                  
        case CID_CAMROLL  :
            m_iCommandMode = newM->ID();
            break;                   
       default:
            {
               m_iCommandMode = 0;
            }
            break;
    }
    //NiOutputDebugString(acString);    
}
//---------------------------------------------------------------------------
void MiViewportConfigurableUIMap::RegisterCommandSet()
{
    NiConfigurableUIMap::RegisterCommandSet();
}
//---------------------------------------------------------------------------
NiSceneCommand* MiViewportConfigurableUIMap::DoCameraMenu()
{
    CHECK_MEMORY();
    NiSceneViewer* pkViewer = m_pkWindow->GetSceneViewer();
    int iNumCameras = pkViewer->GetCameraCount();
    NiSceneCommand* pkCommand = NULL;

    int iSelectedCamera = 0;
    int iLastCam = pkViewer->GetCameraCount() - 8;
    if(pkViewer->GetCurrentCameraID() < iLastCam)
    {
        iSelectedCamera = pkViewer->GetCurrentCameraID() + 1;
    }

    return new NiCameraCutToCommand(iSelectedCamera);
}
//---------------------------------------------------------------------------

#endif
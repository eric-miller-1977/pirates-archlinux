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

#ifndef NIRENDERERCREATOR_H
#define NIRENDERERCREATOR_H

// NiRendererCreator is designed to allow an application to create
// a renderer of any type at run time.  The simplest use is
//
//     static NiRendererCreator gRC;  // global creator
//
//     NiRender* SampleCreation (HWND hWnd)
//     {
//         gRC.Fullscreen(false);
//         gRC.Hardware(true);
//         return gRC.Create(hWnd,NiRendererCreator::DIRECT3D);
//     }
//
// This creates a Direct3D renderer for windowed hardware (e.g. for a Voodoo
// Rush card).  To create an OpenGL or Glide renderer, change the flag to
// NiRendererCreator::OPENGL or NiRendererCreator::GLIDE.  If the second 
// argument to Create is omitted, a default will be supplied that depends 
// on what renderers were compiled into the application.  For fullscreen,
// the window size will be 640x480.  For a different size fullscreen window,
// you will need to edit NiRenderCreator.cpp and change the width and
// height parameters.  For a non-fullscreen window, the window dimensions
// used are those provided by the hWnd handle.
//
// There are three conditional compilation flags that a project can set for
// NiRendererCreator:  NI_USE_D3D, NI_USE_GLIDE, and NI_USE_OGL.  Any
// combination of these can be set depending on what renderers you want
// your project to support.
//
// An application may not create a Glide renderer and a Direct3D renderer
// within the same run.  This is a known problem that is mentioned in the
// Glide documentation.  NiRendererCreator is set up to prevent an application
// from creating one of each in the same run.  If you create a Direct3D
// renderer, destroy it, then attempt to create a Glide renderer, the
// creation method will return null.

#include <NiDirectXVersion.h>

#include <windows.h>
#include <NiRenderer.h>

class NiRenderer;

NiSmartPointer(NiRenderer);

class NiRendererCreator
{
public:
    NiRendererCreator ();

    NiRendererPtr Create ( HWND hWnd );

    // only need for Direct3d, but safe to call for any renderer type
    static void Shutdown ();
};

#endif


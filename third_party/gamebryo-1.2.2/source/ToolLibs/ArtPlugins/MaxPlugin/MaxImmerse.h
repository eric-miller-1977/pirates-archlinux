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

#ifndef MAXIMMERSE_H
#define MAXIMMERSE_H

#define MAXIMMERSEBUILDSTRING __DATE__
#define MAXIMMERSEVERSION "5.2.0 d"
// a - original version
// b - New animation system integration
// c - Max 7 build
// d - Gamebryo 1.2.1 release


#define MAXIMMERSEVERSIONINT 5200004
#define LAST_VERSION_AFFECTING_OPTIONS  5000002
// The format for the MAXIMMERSEVERSIONINT is determined
// from the MAXIMMERSEVERSION using two digits for each
// component i.e."12.34.56.a" converts to "12345601"
// Pad with zeroes where appropriate, except in the first component 
// as this will make the number octal instead of base 10
#include <crtdbg.h>

#ifndef _DEBUG
#define NI_RELEASE_MODE_LOGGING
#endif

#if 0
#define CHECK_MEMORY() \
{ \
    assert( _CrtCheckMemory( ) );\
}
#else
#define CHECK_MEMORY() \
{ \
}
#endif

#define NIECHOPOS() \
{\
    NILOG(NIMESSAGE_GENERAL_0, "Got to: %s, %d\n", __FILE__, __LINE__);\
}\


//#define ALLOW_VIEWPORT_RENDERER
#include <NiSystem.h>
#include <NiMain.h>
#include <NiAnimation.h>

#include <NiOldParticle.h>
#include <NiParticle.h>

#undef NiOutputDebugString
#define NiOutputDebugString(x) NILOG(NIMESSAGE_GENERAL_0, x)

#include <NiOptimize.h>
#include <NiShaderToolkit.h>

#include "MiLibTypes.h"
#include "NiMAX.h"
#include "MiResource.h"
#include "MiUtils.h"
#include "NiMAXScriptUtils.h"
#include "MiViewerPlugin.h"
#include "MiExportPlugin.h"
#include "NiMaxShader.h"
#include "NiDevImageQuantizer.h"

#ifdef ALLOW_VIEWPORT_RENDERER
#include "MiViewportPlugin.h"
#endif

#include <assert.h>
#include <NiFramework.h>
#include <NiPluginManager.h>
#include <NiScriptTemplateManager.h>
#include "NiMAXExporter.h"

#undef STRICT // Avoid a warning b/c Maxscrpt.h defines STRICT too
#include "Maxscrpt.h"
#include "Name.h"
#include "Numbers.h"    
#include "Arrays.h"
#include "Strings.h"
#include "MaxObj.h"
#include "bitmaps.h"
#include "maxmats.h"
#include "colorval.h"
#include "definsfn.h"   // generate static instances from def_x macros for 
                        // MaxScript

#include "NiMAXConverter.h"
#define NILOGERROR(x) NiMAXConverter::LogError(x)
#define NILOGWARNING(x) NiMAXConverter::LogWarning(x)

#endif
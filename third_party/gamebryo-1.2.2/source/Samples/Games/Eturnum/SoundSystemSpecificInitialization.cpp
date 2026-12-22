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

#include <NiApplication.h>

#ifndef NO_SOUND
// This block of code is necessary to do the AUDIO system 
// specific initialization. Each different audio system
// will require a unique implementation

#ifdef MILES_AUDIO_SYSTEM

//---------------------------------------------------------------------------
//
//                  MILES AUDIO SYSTEM
//
//---------------------------------------------------------------------------

#include <NiMilesAudio.h>

bool SoundSystemSpecificInitialization()
{
    //
    // Start the sound system
    //
    NiApplication* pkApp = NiApplication::ms_pkApplication;
    NiMilesAudioSystem* pkSS = 
        (NiMilesAudioSystem*)NiAudioSystem::GetAudioSystem();


    NiWindowRef pkWnd;
    if (pkApp->GetFullscreen())
        pkWnd = pkApp->GetWindowReference();
    else
        pkWnd = pkApp->GetRenderWindowReference();

    pkSS->SetHWnd(pkWnd);

    // Put the path to the Miles redist files here.
    if (!pkSS->Startup(NiApplication::ConvertMediaFilename("Miles")))
    {
        char acStr[256];
        sprintf(acStr, "Error starting Audio system\n %s", 
            NiAudioSystem::GetAudioSystem()->GetLastError());
        if (pkApp->GetFullscreen())
        {
            NiOutputDebugString(acStr);
        }
        else
        {
            NiMessageBox(acStr, "Error");
        }
        return false;
    }


    // Get a provider by iterating through the provider list looking first for
    // "DirectSound3D Hardware Support" (hardware accelerated) and, if it's
    // unavailable, then for "Miles Fast 2D Positional Audio" (software
    // emulated), as "best choice" defaults.  If neither provider is
    // available, report an error and return false.

    NiTListIterator kIter;
    NiProviderInfo* pkProvider = pkSS->GetFirstProvider(kIter);
    while (pkProvider)
    {
        if (strstr(pkProvider->GetProviderName(),
            "DirectSound3D Hardware Support"))
        {
            break;
        }
        pkProvider = pkSS->GetNextProvider(kIter);
    }

    if ((!pkProvider) || (!pkProvider->OpenProvider()))
    {
        pkProvider = pkSS->GetFirstProvider(kIter);
        while (pkProvider)
        {
            if (strstr(pkProvider->GetProviderName(),
                "Miles Fast 2D Positional Audio"))
            {
                break;
            }
            pkProvider = pkSS->GetNextProvider(kIter);
        }

        if ((!pkProvider) || (!pkProvider->OpenProvider()))
        {
            char acStr[256];
            sprintf(acStr, "%s%s%s",
                "Error:  These two providers are not available:\n",
                "  DirectSound3D Hardware Support\n",
                "  Miles Fast 2D Positional Audio\n");
            if (pkApp->GetFullscreen())
            {
                NiMessageBox(acStr, "Error");
            }
            else
            {
                NiOutputDebugString(acStr);
            }
            return false;
        }
    }


    // Set the Default Provider to be used
    pkSS->SetDefaultProvider(pkProvider);

    // set up the listener with the selected provider
    pkSS->GetListener()->Startup(pkProvider);
    return true;
}

#endif

#ifdef SENSAURA_AUDIO_SYSTEM

//---------------------------------------------------------------------------
//
//                  SENSAURA AUDIO SYSTEM
//
//---------------------------------------------------------------------------

bool SoundSystemSpecificInitialization()
{
    return false;
}

#endif

#ifdef FMOD_AUDIO_SYSTEM

//---------------------------------------------------------------------------
//
//                  FMOD AUDIO SYSTEM
//
//---------------------------------------------------------------------------

bool SoundSystemSpecificInitialization()
{
    return false;
}

#endif

#endif
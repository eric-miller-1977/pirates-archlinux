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

#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <NiSmartPointer.h>

class NiAVObject;
NiSmartPointer(NiAudioSource);

class SoundManager
{
public:
    SoundManager();
    ~SoundManager();

    bool Initialize();
    void ToggleSounds();

    NiAVObject* GetListener();

    void Update(float fTime);

    void PlayAmbientSound();

    void RewindAmbientSound();

    void SetAmbientGain(float fGain);

protected:
    NiAudioSource* m_pkAmbientSound;
};

#endif // SOUNDMANAGER_H

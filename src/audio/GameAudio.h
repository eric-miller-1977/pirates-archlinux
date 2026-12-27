#ifndef AUDIO_GAMEAUDIO_H
#define AUDIO_GAMEAUDIO_H

#include <NiAVObject.h>
#include <NiPoint3.h>

#include "audio/AudioManager.h"
#include "core/Remarks.h"
#include "game/GameGlobals.h"

// The game's calls into the audio manager: each checks that the audio system is up (a remark when it is not) and
// queues the command for the audio thread. Scripts, volumes, pans and handles are AudioManager's
// (audio/AudioManager.h); -1 for an int and -1.0f for a fade are "the script's own". The handle, when not NULL, is
// filled when the sound starts.

class SceneModel;

// A remark in the group "Sound" at the level (eRemarkLevel).
bool OutputSoundRemarksF(int level, const char* format, ...);

// Whether the audio system is up; a remark when it is not. Inline at every call in the original.
__forceinline bool CheckAudioManager() {
#ifdef PIRATES_TAVERN_UTF8_TEST
    // The headless Tavern integration target stubs scene audio at its boundary.
    return false;
#else
    if (!GetAudioSystem().IsInitialised()) {
        OutputSoundRemarksF(RL_Info, "The audio manager has not been properly initialized yet", 0);
        return false;
    }
    return true;
#endif
}

// Plays the named sound (a text key's "PlaySound,<name>") at the object's position.
void PlaySoundAtObject(const char* name, NiAVObject* object);

void QueuePlaySound2D(int script, int volume, int pan, int pitch, Sound2D** handle, float fadeIn, int variant);
// QueuePlaySound2D, unless the handle's sound is this script's and playing.
void QueuePlayOrResume2D(Sound2D** handle, int script, int volume, int pan, int pitch, float fadeIn, int variant);
void QueueStopSound2D(Sound2D** handle, int script, float fadeTime);

void QueuePlaySound3D(int script, NiPoint3 position, int volume, int pitch, int minDistance, int maxDistance,
                      Sound3D** handle, float fadeIn, int variant);
void QueuePlayOrResume3D(Sound3D** handle, int script, NiPoint3 position, int volume, int pitch, int minDistance,
                         int maxDistance, float fadeIn, int variant);
// The sound follows the model's root.
void QueuePlaySound3DAtModel(int script, SceneModel* model, int volume, int pitch, int minDistance, int maxDistance,
                             Sound3D** handle, float fadeIn, int variant);
void QueuePlayOrResume3DAtModel(Sound3D** handle, int script, SceneModel* model, int volume, int pitch, int minDistance,
                                int maxDistance, float fadeIn, int variant);
// The sound follows the node.
void QueuePlaySound3DAtNode(int script, NiAVObject* node, int volume, int pitch, int minDistance, int maxDistance,
                            Sound3D** handle, float fadeIn, int variant);
void QueueStopSound3D(Sound3D** handle, int script, float fadeTime);

// Inline at most of their callers in the original.
inline void QueuePlayMusic(int script, bool loop, float fadeTime, bool fullFadeOut, int volume, int pan, int pitch,
                           Sound2D** handle, int variant) {
#ifdef PIRATES_TAVERN_UTF8_TEST
    (void)script; (void)loop; (void)fadeTime; (void)fullFadeOut;
    (void)volume; (void)pan; (void)pitch; (void)handle; (void)variant;
#else
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.PlayMusic(true, script, volume, pan, pitch, loop, fadeTime, fullFadeOut, handle, variant);
#endif
}
// QueuePlayMusic unless music is playing; the scenes post it every frame.
inline void QueuePlayMusicIfIdle(int script, bool loop, float fadeTime, bool fullFadeOut, int volume, int pan,
                                 int pitch, Sound2D** handle, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.PlayMusicIfIdle(true, script, volume, pan, pitch, loop, fadeTime, fullFadeOut, handle, variant);
}
// Stops the music if it plays this script's sound.
void QueueStopMusic(int script, float fadeTime);
void QueueStopAllMusic(float fadeTime);
void QueueSetMusicVolume(Sound2D** handle, int script, int volume);

// Forgetting clears the handle and leaves the sound playing; releasing stops the sound and clears the handle.
void ForgetSound2D(Sound2D** handle);
void ReleaseSound2D(Sound2D** handle);
void ForgetSound3D(Sound3D** handle);
void ReleaseSound3D(Sound3D** handle);

// The town scene's dialog sounds. Inline at most of their callers in the original.
inline void StopTownDialogSounds() {
    ReleaseSound2D(&g_governorSpeech);
    ReleaseSound2D(&g_daughterSpeech);
    ReleaseSound2D(&g_sceneSpeech);
}

#endif

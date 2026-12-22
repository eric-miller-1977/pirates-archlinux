// Physical key-to-character translation for the custom keyboard schemes (src/platform/SdlKeys.h).
#include "platform/SdlKeys.h"

#include <stdio.h>

static int s_failures;

static void Check(bool ok, const char* description) {
    printf("%s: %s\n", ok ? "ok  " : "FAIL", description);
    s_failures += !ok;
}

int main() {
    Check(USCharacterForScancode(SDL_SCANCODE_H, (SDL_Keymod)0) == 'h',
          "physical H produces h independently of the active keyboard layout");
    Check(USCharacterForScancode(SDL_SCANCODE_H, SDL_KMOD_SHIFT) == 'H',
          "Shift+H produces the shifted movement key");
    Check(USCharacterForScancode(SDL_SCANCODE_H, SDL_KMOD_CAPS) == 'H',
          "Caps Lock uppercases letters");
    Check(USCharacterForScancode(SDL_SCANCODE_H, (SDL_Keymod)(SDL_KMOD_SHIFT | SDL_KMOD_CAPS)) == 'h',
          "Shift reverses Caps Lock for letters");
    Check(USCharacterForScancode(SDL_SCANCODE_A, (SDL_Keymod)0) == 'a' &&
              USCharacterForScancode(SDL_SCANCODE_W, (SDL_Keymod)0) == 'w',
          "WASD positions produce their US-layout letters");
    Check(USCharacterForScancode(SDL_SCANCODE_SLASH, (SDL_Keymod)0) == '/',
          "the physical slash key produces slash without Shift");
    Check(USCharacterForScancode(SDL_SCANCODE_SLASH, SDL_KMOD_SHIFT) == '?',
          "Shift+/ produces the Vim keypad-toggle key");
    Check(USCharacterForScancode(SDL_SCANCODE_1, SDL_KMOD_SHIFT) == '!',
          "shifted number-row symbols use US physical positions");
    Check(USCharacterForScancode(SDL_SCANCODE_BACKSLASH, (SDL_Keymod)0) == '\\',
          "the physical backslash key produces a backslash");
    Check(USCharacterForScancode(SDL_SCANCODE_BACKSLASH, SDL_KMOD_SHIFT) == '|',
          "Shift+backslash produces a vertical bar");
    Check(USCharacterForScancode(SDL_SCANCODE_SPACE, (SDL_Keymod)0) == ' ' &&
              USCharacterForScancode(SDL_SCANCODE_SPACE, SDL_KMOD_SHIFT) == ' ',
          "space remains printable with or without Shift");
    Check(USCharacterForScancode(SDL_SCANCODE_BACKSPACE, (SDL_Keymod)0) == 0 &&
              USCharacterForScancode(SDL_SCANCODE_TAB, (SDL_Keymod)0) == 0 &&
              USCharacterForScancode(SDL_SCANCODE_RETURN, (SDL_Keymod)0) == 0,
          "editing and navigation keys do not produce printable characters");
    Check(USCharacterForScancode(SDL_SCANCODE_NONUSBACKSLASH, (SDL_Keymod)0) == 0 &&
              USCharacterForScancode(SDL_SCANCODE_KP_DIVIDE, (SDL_Keymod)0) == 0,
          "non-US and keypad-only positions do not invent US printable characters");
    Check(USCharacterForScancode(SDL_SCANCODE_ESCAPE, (SDL_Keymod)0) == 0 &&
              USCharacterForScancode(SDL_SCANCODE_F1, (SDL_Keymod)0) == 0,
          "escape and function keys do not produce characters");
    return s_failures != 0;
}

#ifndef UNK_PLAY_CCC4_H
#define UNK_PLAY_CCC4_H

#include "z3Dlayout.h"

// Functions of the object PlayState.unk_CCC4 points to, the HUD (PlayHud, z3Dlayout.h: 0x170680 hands it to
// PlayHud_Draw): they make and free its minigame countdown and "Perfect" layouts.

/* The names those layouts are made from. */
typedef struct UnkPlayCCC4Names {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ const char* countdownLayout;  // "Joker.Main.Play.Countdown.countdown"
    /* 0x08 */ const char* countdownArchive; // "Joker.Main.Play.Countdown.gar"
    /* 0x0C */ const char* perfectLayout;    // "Joker.Main.Play.Perfect.Perfect"
    /* 0x10 */ const char* perfectArchive;   // "Joker.Main.Play.Perfect.gar"
} UnkPlayCCC4Names;

extern "C" {
extern UnkPlayCCC4Names D_00656628;

void FUN_001687b4(PlayHud* self);
void FUN_00168898(PlayHud* self);
void FUN_005f2a68(PlayHud* self);
}

#endif

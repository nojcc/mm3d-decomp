// The screen that plays the hint movies (z_movie.cpp), as far as its setup (FUN_0010fe30, 0x10FE30), FUN_0012a1e0 and
// the two objects that call back into it show it. No assert string names it, so the name is a placeholder.
#ifndef MM3D_UNK_10FE30_H
#define MM3D_UNK_10FE30_H

#include "global.h"

struct Unk158448;
struct Unk63A7F0;
struct Unk63A9F4;

struct Unk10FE30 {
    /* 0x000 */ GameState state; // the listener of its layout tests the pad through it (0x614744)
    /* 0x094 */ char unk_094[0x70];
    /* 0x104 */ void (*main)(void);
    /* 0x108 */ void (*destroy)(void);
    /* 0x10C */ char unk_10C[0x30];
    /* 0x13C */ u8 unk_13C;
    /* 0x13D */ char unk_13D[0xB];
    /* 0x148 */ UiLayout* movie;
    /* 0x14C */ UiLayout* hint;
    /* 0x150 */ UiLayout* titleBar;
    /* 0x154 */ Unk158448* book;
    /* 0x158 */ UiLayout* unk_158;
    /* 0x15C */ UiLayout* message;
    /* 0x160 */ UiLayout* fade;
    /* 0x164 */ u32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ char unk_16C[0x4];
    /* 0x170 */ Unk63A9F4* unk_170;
    /* 0x174 */ Unk63A7F0* unk_174;
    /* 0x178 */ UiWidget* text; // of the message
};

// The layout Joker.Main.Play.HintMovie.MenuHintMovieHint, as far as the setup writes it. MenuHintMovie is Unk63C420
// (include/grezzo/class_0063c420.h).
struct UiHintMovieHintLayout {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ char unk_16C[0x36C];
    /* 0x4D8 */ Unk10FE30* owner;
};

extern "C" {
void FUN_0012a1e0(Unk10FE30* self, s32 messageId); // 0x12A1E0: shows a message on `message`, or hides it for -1
}

#endif

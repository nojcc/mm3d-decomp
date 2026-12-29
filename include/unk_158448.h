// What shows a book of pages, pictures read from a file: a layout for the page and one for its buttons, on the two
// screens. FUN_00169074's object keeps which books there are, by id. No assert string names it, so the name is a
// placeholder. Written from the game's code.
#ifndef MM3D_UNK_158448_H
#define MM3D_UNK_158448_H

#include "global.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063c814.h"
#include "grezzo/class_0063ceb8.h"
#include "grezzo/class_0063c7e4.h"

// What it reads: the touch screen, then the pad's buttons.
struct Unk158448Input {
    /* 0x00 */ TouchInput touch;
    /* 0x28 */ char unk_28[0x8];
    /* 0x30 */ u32 buttonsHeld;
    /* 0x34 */ u32 buttonsPressed;
}; // size = 0x38 (at least)

// The file: each page's size, then its picture.
struct Unk158448Book {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 count;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ u32 pages[1]; // the first page's size
};

struct Unk158448Page {
    /* 0x00 */ void* data;
    /* 0x04 */ u32 size;
    /* 0x08 */ char texture[0x58];

    Unk158448Page(); // 0x134144
}; // size = 0x60

struct Unk158448;

extern "C" {
void FUN_00143d14(Unk158448* self); // 0x143D14: frees the book
void FUN_00143df0(Unk158448* self); // 0x143DF0: once the file is read, takes its pages and opens on the first
void FUN_00143ab8(Unk158448* self); // 0x143AB8: the buttons, while a page is up
void FUN_00158448(Unk158448* self); // 0x158448: shows the arrows for the pages before and after
void FUN_0015839c(Unk158448* self); // 0x15839C: gives the three views their pages' textures
void FUN_001584f8(Unk158448* self); // 0x1584F8: starts to close
void FUN_00133c68(Unk158448* self); // 0x133C68: draws it
void FUN_00125db4(Unk158448* self); // 0x125DB4: FUN_0010fe30 calls it on a new one

// FUN_00169074's object, by book.
bool FUN_0014649c(void* books, s32 id);   // 0x14649C: whether a book's halfword at +0x32 is 1 or 2
u32 FUN_0015ac18(struct Unk63C7E4* self); // 0x15AC18: whether the movie's state is 4
}

struct Unk158448 {
    void Next() {
        index++;
        UiAnimPlayer_Play(pagePlayer, nextAnim, 0, 0.0f);
        FUN_00158448(this);
        if (index + 1 >= count) {
            UiAnimPlayer_Play(arrowPlayer, arrowOutAnim, 0, 0.0f);
        }
        Audio_PlaySfx(0x1000775);
        state = 5;
    }

    void Previous() {
        bool last = index + 1 >= count;

        index--;
        UiAnimPlayer_Play(pagePlayer, previousAnim, 0, 0.0f);
        FUN_00158448(this);
        if (last) {
            UiAnimPlayer_Play(arrowPlayer, arrowInAnim, 0, 0.0f);
        }
        Audio_PlaySfx(0x1000775);
        state = 6;
    }

    Unk158448();             // 0x12601C
    virtual void vfunc_00(); // [0] 0x5F8CDC
    virtual void vfunc_04(); // [1] 0x5F8AF0
    virtual void vfunc_08(); // [2] 0x5F8B84
    virtual ~Unk158448();    // [3] 0x5F8D90; [4] is 0 (--vfe removed the deleting destructor)

    /* 0x004 */ u8 state; // 2 while the file loads, 3 opening, 5 and 6 turning a page, 7 closing, 8 decided
    /* 0x005 */ char unk_005[0x3];
    /* 0x008 */ Unk158448Input* input;
    /* 0x00C */ s32 id;             // the book's
    /* 0x010 */ UiLayout* page;     // queue 2, except in state 2
    /* 0x014 */ UiLayout* controls; // queue 5
    /* 0x018 */ UiAnimPlayer* pagePlayer;
    /* 0x01C */ UiAnimPlayer* arrowPlayer;
    /* 0x020 */ UiAnim* inAnim;
    /* 0x024 */ UiAnim* outAnim;
    /* 0x028 */ UiAnim* nextAnim;
    /* 0x02C */ UiAnim* previousAnim;
    /* 0x030 */ UiAnim* arrowInAnim;
    /* 0x034 */ UiAnim* arrowOutAnim;
    /* 0x038 */ UiStateLayout* buttons[2]; // close (B) and next (A)
    /* 0x040 */ UiWidget* previous;
    /* 0x044 */ UiWidget* next;
    /* 0x048 */ Unk639D78* request;
    /* 0x04C */ Unk158448Book* book;
    /* 0x050 */ u32 bookSize;
    /* 0x054 */ Unk63CEB8* views[6]; // the pages before, at and after index, each for both eyes
    /* 0x06C */ Unk158448Page pages[8];
    /* 0x36C */ s32 count;
    /* 0x370 */ s32 index;
    /* 0x374 */ s32 timer;
}; // size = 0x378 (at least)

#endif

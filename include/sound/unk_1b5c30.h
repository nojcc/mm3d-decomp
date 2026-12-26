// The sound thread's object, a guarded function-local static that FUN_001b5c30 returns, and the lists it keeps: what
// wants to be told once its data goes away, and the voices it steps. No assert string names any of this, so the names
// are placeholders.
#ifndef MM3D_SOUND_UNK_1B5C30_H
#define MM3D_SOUND_UNK_1B5C30_H

#include "global.h"
#include "grezzo/link_list.h"
#include "sound/iterator.h"

// What a voice's second base is: something with data in memory (vtable address point 0x63B58C within 0x63B55C's).
struct Unk63B58C {
    virtual void Range_vfunc_00();
    virtual void Range_vfunc_04();
    virtual void Range_vfunc_08(u32 lo, u32 hi); // the memory from lo to hi is about to go away

    /* 0x4 */ SoundListNode link;
}; // size = 0xC

// What the list at +0x1DC holds: a voice's third base, or a stream's second.
struct Unk1D0F1C {
    virtual void Entry_vfunc_00();
    virtual void Entry_vfunc_04();
    virtual void Entry_vfunc_08();
    virtual void Entry_vfunc_0C();

    /* 0x4 */ SoundListNode node;
}; // size = 0xC

// What the list at +0x1D0 holds.
struct Unk19474C {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ LinkNode node;
};

struct Unk1B5C30 {
    /* 0x000 */ char unk_000[0x1C4];
    /* 0x1C4 */ OsCriticalSection lock; // FUN_00155d7c initialises it
    /* 0x1D0 */ SoundList<Unk19474C, 0x4> unk_1D0;
    /* 0x1DC */ SoundList<Unk1D0F1C, 0x4> unk_1DC; // FUN_001b4e08 adds to it and FUN_001d0f1c removes
    /* 0x1E8 */ char unk_1E8[0x14];
    /* 0x1FC */ u32 unk_1FC; // how often a bank's sound was started
};

// The list that FUN_001ccd24 returns, a guarded function-local static: what wants to know that memory goes away.
typedef SoundList<Unk63B58C, 0x4> Unk1CCD24;

extern "C" {
Unk1CCD24* FUN_001ccd24();                            // 0x1CCD24
void FUN_001ccd78(Unk1CCD24* self, Unk63B58C* entry); // 0x1CCD78: puts the entry last in the list
void FUN_001b4dd4(Unk1CCD24* self, Unk63B58C* entry); // 0x1B4DD4: takes the entry out of the list
Unk1B5C30* FUN_001b5c30();                            // 0x1B5C30
void FUN_001d0f1c(Unk1B5C30* self, Unk1D0F1C* entry); // 0x1D0F1C: takes the entry out of the list at +0x1DC
void FUN_0019474c(Unk1B5C30* self, Unk19474C* entry); // 0x19474C: puts the entry last in the list at +0x1D0
}

#endif

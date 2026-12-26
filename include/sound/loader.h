// What reads a stream's blocks for a sound player, and the tasks that the loading thread runs for it (vtable address
// points 0x63B4F8 and 0x63B50C). No assert string names any of this, so the names are placeholders.
#ifndef MM3D_SOUND_LOADER_H
#define MM3D_SOUND_LOADER_H

#include "global.h"
#include "grezzo/class_0063b6c0.h"
#include "sound/archive_stream.h"
#include "sound/command.h"
#include "sound/event.h"
#include "sound/iterator.h"

// A guarded function-local static object; FUN_005d4a44 unregisters an object from it.
struct Unk19405C {
    static Unk19405C* FUN_0019405c(); // 0x19405C
    void FUN_005d4a44(void* obj);     // 0x5D4A44

    static void Unregister(void* obj) {
        FUN_0019405c()->FUN_005d4a44(obj);
    }
};

struct SoundCommand41 : SoundCommand { // the stream's header was read
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ bool ok;
    /* 0x15 */ char unk_15[0x27];
}; // size = 0x3C

struct SoundCommand42 : SoundCommand { // a block was read
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ bool ok;
    /* 0x15 */ char unk_15[0x3B];
}; // size = 0x50

extern "C" void FUN_001d0a6c(Unk19405C* self, struct Unk63B4E4* task, s32 priority); // 0x1D0A6C: queues a task

// Two words that FUN_005d5e74 clears.
struct Unk5D5E74 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
};

struct Unk5D5E6C {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ Unk5D5E74 unk_4;
};

extern "C" {
void FUN_005d5e6c(Unk5D5E6C* self); // 0x5D5E6C: clears its member at +4
void FUN_005d5e74(Unk5D5E74* self); // 0x5D5E74
}

// Which block to read, and where to.
struct Unk5D6BF8Args {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ f32 unk_8;
};

struct Unk5D6350;

// A task the loading thread has, with an event set once it is finished (vtable address point 0x63B4E4).
struct Unk63B4E4 {
    Unk63B4E4();             // 0x1B5740
    virtual void vfunc_00(); // [0] 0x5D5EAC
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] pure: does it

    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ SoundEvent event;
    /* 0x14 */ u8 unk_14;
    /* 0x18 */ s32 unk_18;
}; // size = 0x1C

// The task that reads a block. The loader keeps it in a list.
struct Unk63B4F8 : Unk63B4E4 {
    Unk63B4F8();             // 0x1B5C88
    virtual void vfunc_00(); // [0] 0x5D5EA8
    virtual void vfunc_08(); // [2] 0x5D6A64

    /* 0x1C */ char unk_1C[0x20];
    /* 0x3C */ u32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ Unk5D6350* loader;
    /* 0x48 */ SoundListNode link;
}; // size = 0x50

struct Unk5D6350 {
    void FUN_005d69cc();                                            // 0x5D69CC: waits for its tasks and closes the file
    bool FUN_005d6350(SoundCommand41* command);                     // 0x5D6350: reads the header, kind 0
    bool FUN_005d674c(SoundCommand41* command);                     // 0x5D674C: kind 1
    bool FUN_005d6bf8(SoundCommand42* command, Unk5D6BF8Args args); // 0x5D6BF8: reads a block, kind 0
    bool FUN_005d7370(SoundCommand42* command, Unk5D6BF8Args args); // 0x5D7370: kind 1

    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ Unk63B3D0Base* file;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ u8 kind;
    /* 0x1D */ char unk_1D[0x38];
    /* 0x55 */ u8 unk_55; // nothing is read once it is set
    /* 0x56 */ char unk_56[0x1E];
    /* 0x74 */ OsLightEvent event;
    /* 0x7C */ char unk_7C[0xC];
    /* 0x88 */ SoundList<Unk63B4F8, 0x48> tasks;
    /* 0x94 */ Unk63B6C0FreeList freeList; // where a finished task's block goes
};

struct Unk63B50C : Unk63B4E4 {
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_08(); // [2] 0x5D6B4C

    /* 0x1C */ Unk5D6350* loader;
};

#endif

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
#include "sound/wave_reader.h"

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
    /* 0x18 */ struct Unk5D6350Coef* unk_18[8]; // each channel's, NULL when its encoding has none
    /* 0x38 */ u16 unk_38;
}; // size = 0x3C

struct SoundCommand42 : SoundCommand { // a block was read
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ bool ok;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ s32 position;
    /* 0x20 */ u32 frameCount;
    /* 0x24 */ Unk1CDC1CLoop* contexts[8]; // each channel's
    /* 0x44 */ u32 unk_44;
    /* 0x48 */ s32 loopCount;
    /* 0x4C */ bool unk_4C;
}; // size = 0x50

extern "C" void FUN_005d4a48(Unk19405C* self, void* obj); // 0x5D4A48: takes an object's tasks out of its three lists
extern "C" void FUN_001d0a6c(Unk19405C* self, struct Unk63B4E4* task, s32 priority); // 0x1D0A6C: queues a task

extern "C" {
extern u8 D_007C4D60[0x4000]; // where a stream's header is read to

void FUN_005d5e6c(Unk60CC2C* self); // 0x5D5E6C: clears its member at +4
void FUN_005d5e74(Unk1CDC1C* self); // 0x5D5E74
}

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

    /* 0x1C */ void* buffers[8]; // one for each channel
    /* 0x3C */ u32 unk_3C;
    /* 0x40 */ u32 skip; // the frames to pass over first
    /* 0x44 */ Unk5D6350* loader;
    /* 0x48 */ SoundListNode link;
}; // size = 0x50

// A stream's channels that play together: up to two.
struct Unk5D6350Track {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 unk_3;
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ u8 unk_5[2];
    /* 0x7 */ u8 unk_7;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u8 count;
    /* 0xB */ u8 channels[2];
}; // size = 0xD

// What the player learns of the stream from its header.
struct Unk5D6350Info {
    /* 0x00 */ u8 encoding;
    /* 0x04 */ u32 rate;
    /* 0x08 */ bool loops;
    /* 0x0C */ u32 loopStart;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x18 */ u32 loopEnd;
    /* 0x1C */ u32 blockFrames;
    /* 0x20 */ u32 blockSize;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 channelCount;
    /* 0x30 */ u32 trackCount;
    /* 0x34 */ Unk5D6350Track tracks[4];
}; // size = 0x68

// A channel's decoding values.
struct Unk5D6350Coef {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ Unk1CDC1CLoop loop;
}; // size = 0x2C

struct Unk5D6350 {
    void FUN_005d69cc();                        // 0x5D69CC: waits for its tasks and closes the file
    bool FUN_005d6350(SoundCommand41* command); // 0x5D6350: reads the header, kind 0
    bool FUN_005d674c(SoundCommand41* command); // 0x5D674C: kind 1
    // 0x5D6BF8: reads a block of kind 0 into the channels' buffers, past the frames to skip
    bool FUN_005d6bf8(SoundCommand42* command, void** buffers, u32 arg2, u32 skip);
    bool FUN_005d7370(SoundCommand42* command, void** buffers, u32 arg2, u32 skip); // 0x5D7370: kind 1

    /* 0x00 */ Unk60CC2C reader;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ Unk63B3D0Base* file;
    /* 0x18 */ Unk5D6350Info* info;
    /* 0x1C */ u8 kind;
    /* 0x1D */ char unk_1D[0x3];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u8 unk_24;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3C */ char unk_3C[0x4];
    /* 0x40 */ u32 lastBlock;
    /* 0x44 */ u32 loopBlock;
    /* 0x48 */ u32 dataOffset;
    /* 0x4C */ u32 loopOffset;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ char unk_54[0x1];
    /* 0x55 */ u8 unk_55;  // nothing is read once it is set
    /* 0x58 */ u32 unk_58; // what the callback gave
    /* 0x5C */ u32 unk_5C;
    /* 0x60 */ u32 rangeStart;
    /* 0x64 */ u32 rangeEnd;
    /* 0x68 */ char unk_68[0xC];
    /* 0x74 */ OsLightEvent event;
    /* 0x7C */ char unk_7C[0xC];
    /* 0x88 */ SoundList<Unk63B4F8, 0x48> tasks;
    /* 0x94 */ Unk63B6C0FreeList freeList; // where a finished task's block goes
    /* 0x98 */ char unk_98[0xA00];
    /* 0xA98 */ u8 encoding;
    /* 0xA9A */ Unk5D6350Coef coefs[8];
    /* 0xBFA */ Unk1CDC1CLoop contexts[8]; // where each channel's decoding is, as the last block left it
    /* 0xC2A */ char unk_C2A[0x2];
    /* 0xC2C */ bool (*callback)(u32* out, void* arg); // gives where the stream starts from
    /* 0xC30 */ void* callbackArg;
};

struct Unk63B50C : Unk63B4E4 {
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_08(); // [2] 0x5D6B4C

    /* 0x1C */ Unk5D6350* loader;
};

#endif

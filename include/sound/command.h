// The sound library's commands. The game's threads do not touch the sounds that are playing: they queue commands in a
// list, which the sound thread runs. A command is taken from the list's own ring of words (FUN_0017cff8), filled in and
// linked in last (FUN_0017d1bc). No assert string names any of this, so the names are placeholders.
#ifndef MM3D_SOUND_COMMAND_H
#define MM3D_SOUND_COMMAND_H

#include "global.h"
#include "unk_15cc28.h"

struct SoundCommand {
    /* 0x00 */ SoundCommand* next;
    /* 0x04 */ u8 id; // what to do; the numbers are those the functions store
    /* 0x05 */ char unk_05[0x3];
    /* 0x08 */ s32 batch; // of the first command in a batch: the batch's number
    /* 0x0C */ u32 end;   // where the ring's next command starts once this one is taken
}; // size = 0x10

// The game has two, at 0x7C47E0 (FUN_001665a8) and 0x7C4970 (FUN_0017d1e0).
struct SoundCommandList {
    SoundCommandList();  // 0x155CFC
    ~SoundCommandList(); // 0x16BC98

    /* 0x000 */ Unk15CC28 unk_000; // the queue of batches sent off
    /* 0x034 */ char unk_034[0x80];
    /* 0x0B4 */ Unk15CC28 unk_0B4; // the queue of finished batches
    /* 0x0E8 */ char unk_0E8[0x84];
    /* 0x16C */ SoundCommand* first;
    /* 0x170 */ SoundCommand* last;
    /* 0x174 */ s32 batch;     // the number the next batch gets
    /* 0x178 */ s32 doneBatch; // the last finished one's
    /* 0x17C */ u32* words;    // the ring
    /* 0x180 */ u32 wordCount;
    /* 0x184 */ u32 writePos;
    /* 0x188 */ u32 readPos;
    /* 0x18C */ bool full;
    /* 0x18D */ u8 unk_18D;
}; // size = 0x190

extern "C" {
SoundCommandList* FUN_001665a8(void);                            // 0x1665A8: the list for the sound thread
SoundCommandList* FUN_0017d1e0(void);                            // 0x17D1E0: the list for the thread that loads
void* FUN_0017cff8(SoundCommandList* self, u32 wordCount);       // 0x17CFF8: takes words from the ring
s32 FUN_0017d1bc(SoundCommandList* self, SoundCommand* command); // 0x17D1BC: adds the command to the batch; its number
u32* FUN_00155bf8(SoundCommandList* self, u32 wordCount);        // 0x155BF8: words from the ring, NULL if too few
s32 FUN_00166600(SoundCommandList* self, s32 wait);              // 0x166600: sends the batch off; its number
void FUN_00166718(SoundCommandList* self, s32 batch);            // 0x166718: waits until the batch is finished
void FUN_00194598(SoundCommandList* self);                       // 0x194598: runs the batches sent off
void FUN_001b4f34(SoundCommand* command);                        // 0x1B4F34
void FUN_001666bc(u8 arg0, void* arg1);                          // 0x1666BC
bool FUN_00193b54(u8 arg0, void* arg1);                          // 0x193B54
SoundCommand* FUN_0015ccb4(void* queue); // 0x15CCB4: takes the oldest batch from the queue, waiting for one
void FUN_00155c90(void* self);           // 0x155C90: collects the finished command lists
}

// Takes a command of the type T from the list.
template <typename T> inline T* NewSoundCommand(SoundCommandList* list) {
    T* command = (T*)FUN_0017cff8(list, sizeof(T) / sizeof(u32));

    command->end = list->writePos;
    return command;
}

// The commands, by their numbers. The first word after the header is mostly the player the command is for.

struct SoundCommandTarget : SoundCommand { // 48 and the ones below that hold nothing else
    /* 0x10 */ struct Unk1B5D68* target;
}; // size = 0x14

struct SoundCommand4 : SoundCommandTarget { // lets go of the player
    /* 0x14 */ u8 unk_14;                   // not set
}; // size = 0x18

struct SoundCommandFlag : SoundCommandTarget { // 9, 10, 11 and 37
    /* 0x14 */ bool unk_14;
    /* 0x15 */ bool unk_15;
}; // size = 0x18

struct SoundCommand3 : SoundCommandTarget {
    /* 0x14 */ u8* status; // the player's +0x98
}; // size = 0x18

struct SoundCommand6 : SoundCommandTarget {
    /* 0x14 */ u8 unk_14;
}; // size = 0x18

// A player's sound, as it is now: its volume, pitch and the rest, from its own values and its settings'.
struct SoundCommand8 : SoundCommandTarget {
    /* 0x14 */ f32 volume;
    /* 0x18 */ f32 pitch;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
}; // size = 0x3C

struct SoundCommand13 : SoundCommandTarget {
    // Two words the game passes and copies together.
    struct Pair {
        /* 0x0 */ u32 unk_0;
        /* 0x4 */ u32 unk_4;
    };

    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ s8 unk_21;
    /* 0x24 */ Pair unk_24;
}; // size = 0x2C

// Eight bytes that commands 14 and 35 copy at once.
struct SoundCommandPair {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
};

struct SoundCommand19 : SoundCommandTarget {
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
}; // size = 0x20

// Three words that commands 14, 34 and 35 carry.
struct Unk5DB074 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
};

struct SoundCommand14 : SoundCommandTarget {
    /* 0x14 */ Unk5DB074 unk_14;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ SoundCommandPair unk_2C[5];
}; // size = 0x54

struct SoundCommand34 : SoundCommandTarget {
    /* 0x14 */ Unk5DB074 unk_14;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ u8 unk_28;
}; // size = 0x2C

struct SoundCommand35 : SoundCommandTarget {
    /* 0x14 */ Unk5DB074 unk_14;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ SoundCommandPair unk_2C;
    /* 0x34 */ u32 unk_34;
}; // size = 0x38

struct SoundCommand39 : SoundCommandTarget {
    /* 0x14 */ void* loader; // the player's +0x1EC0
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
}; // size = 0x20

struct SoundCommand40 : SoundCommandTarget {
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
}; // size = 0x20

struct SoundCommand43 : SoundCommandTarget {
    /* 0x14 */ u32 trackMask;
    /* 0x18 */ f32 volume;
}; // size = 0x1C

struct SoundCommand47 : SoundCommand {
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
}; // size = 0x18

struct SoundCommand51 : SoundCommand {
    /* 0x10 */ u8 unk_10;
    /* 0x14 */ void* unk_14;
}; // size = 0x18

struct SoundCommand55 : SoundCommand {
    /* 0x10 */ u8 unk_10;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ void* unk_18;
}; // size = 0x1C

struct SoundCommand56 : SoundCommand {
    /* 0x10 */ u32 flags;
}; // size = 0x14

typedef void (*Unk5DAE64Callback)(u32 arg0, u32 arg1);

extern "C" {
void* FUN_005dae64(struct Unk5DAE64** self, u32 size, Unk5DAE64Callback callback, void* arg); // 0x5DAE64
void FUN_005db13c(u32 arg0, u32 arg1);                                                        // 0x5DB13C
}

#endif

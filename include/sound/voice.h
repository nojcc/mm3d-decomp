// The sound library's voices, what a player's commands take as their target: a base class and the three kinds derived
// from it, one for each kind of player. Their vtable address points are 0x63B5BC, 0x63B55C, 0x63B5F4 and 0x63B654; the
// first two slots of each are 0 (--vfe removed the destructors). The sound thread keeps each voice in lists through its
// second and third bases. No assert string names any of this, so the names are placeholders after the constructors'
// addresses, or the vtable's where there is no constructor out of line.
#ifndef MM3D_SOUND_VOICE_H
#define MM3D_SOUND_VOICE_H

#include "sound/archive.h"
#include "sound/event.h"
#include "sound/track.h"
#include "sound/unk_1b5c30.h"
#include "sound/wave_file.h"

struct Unk5D5420;

struct Unk60CB10;

extern "C" {
bool FUN_0060cb10(Unk17CF94* self, Unk60CB10* out, s32 index); // 0x60CB10: what one of the sounds gives its voice
void FUN_001d0d28(void* output);                               // 0x1D0D28: stops an output
void FUN_001d0cc0(void* output);                               // 0x1D0CC0: gives an output back
void FUN_001cc864(void* pool, void* block);                    // 0x1CC864: gives a block back to its pool
void FUN_005d88f4(Unk63B520Node* node, s32 reason, void* arg); // 0x5D88F4: its channel lets go of the voice
void FUN_005d5420(Unk5D5420* self);                            // 0x5D5420: lets go of the bank
void FUN_005d5e84(struct Unk5D5E84* self);                     // 0x5D5E84
void FUN_005d7a0c(Unk63B520* track, bool flag);                // 0x5D7A0C: pauses each of a track's voices
}

// What a player hands its voice: the volume, the pitch and the rest.
struct Unk1B5D68Settings {
    Unk1B5D68Settings() {
        Reset();
    }
    void Reset() {
        unk_00 = 1.0f;
        unk_04 = 1.0f;
        unk_08 = 0.0f;
        unk_0C = 0.0f;
        unk_10 = 0.0f;
        unk_1A = 0;
        unk_18 = -1;
        unk_14 = 0.0f;
        unk_1C = 0.0f;
        unk_20 = 0;
        unk_21 = 0;
        unk_24 = 0.0f;
        unk_28 = 0.0f;
    }

    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s8 unk_1A;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
}; // size = 0x2C

struct Unk1B5D68 {
    Unk1B5D68();                          // 0x1B5D68
    virtual void vfunc_00();              // [0] 0
    virtual void vfunc_04();              // [1] 0
    virtual void vfunc_08();              // [2] 0x5D8D3C: back to its first settings
    virtual void vfunc_0C();              // [3] 0x1CC85C: lets go of what it uses
    virtual void vfunc_10() = 0;          // [4] starts it
    virtual void vfunc_14() = 0;          // [5] stops it
    virtual void vfunc_18(bool flag) = 0; // [6] pauses it or lets it go on

    /* 0x04 */ SoundEvent event; // set once the sound thread has let go of it
    /* 0x0C */ u8 unk_0C;        // set while it has what it needs
    /* 0x0D */ u8 unk_0D;        // set while it is started
    /* 0x0E */ bool unk_0E;      // set while it is paused
    /* 0x0F */ u8 unk_0F;        // set once it is done
    /* 0x10 */ u8 unk_10;
    /* 0x14 */ Unk1B5D68Settings unk_14;
    /* 0x40 */ s32 unk_40;
}; // size = 0x44

// What a voice's wave information gives it.
struct Unk60CB10 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ Unk1805E8Envelope envelope;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10;
}; // size = 0x14

// Which wave to play, and from where.
struct Unk1C29B4Info {
    /* 0x0 */ s32 index; // which of the wave information's entries
    /* 0x4 */ u8 unit;   // 0: start is in samples, 1: in milliseconds
    /* 0x8 */ s32 start;
};

// The files of a wave's voice, once they are in memory.
struct Unk1B5CD8Loaded {
    Unk1B5CD8Loaded() : unk_8(0) {
    }

    /* 0x0 */ void* unk_0; // the wave information's
    /* 0x4 */ void* unk_4; // the wave's
    /* 0x8 */ s8 unk_8;
};

// A voice that plays one wave.
struct Unk1B5CD8 : Unk1B5D68, Unk63B58C, Unk1D0F1C {
    Unk1B5CD8();                                 // 0x1B5CD8
    virtual void vfunc_00();                     // [0] 0
    virtual void vfunc_08();                     // [2] 0x5D84F4
    virtual void vfunc_0C();                     // [3] 0x5D8C1C
    virtual void vfunc_10();                     // [4] 0x5D898C
    virtual void vfunc_14();                     // [5] 0x5D8910
    virtual void vfunc_18(bool flag);            // [6] 0x5D8950
    virtual void Range_vfunc_08(u32 lo, u32 hi); // [2] of the second vtable: 0x618324
    virtual void Entry_vfunc_08();               // [2] of the third vtable: 0x5D8998
    virtual void Entry_vfunc_0C();               // [3] of the third vtable: 0x5D6304

    bool FUN_005d8570(); // 0x5D8570: gets a channel and starts it
    void FUN_005d86cc(); // 0x5D86CC: hands its settings to its channel

    // Stops, as its data is no longer there.
    void Finish() {
        unk_0F = 1;
        if (unk_A2) {
            FUN_001d0f1c(FUN_001b5c30(), this);
            unk_A2 = 0;
        }
        if (unk_0D) {
            unk_0D = 0;
        }
    }

    // Starts with the files that were loaded.
    void SetFiles(const Unk1B5CD8Loaded& loaded) {
        if (unk_0C) {
            Finish();
        }
        state = 3;
        unk_64 = loaded.unk_0;
        unk_68 = loaded.unk_4;
        unk_5F = loaded.unk_8;
        unk_0C = 1;
        FUN_001ccd78(FUN_001ccd24(), this);
    }

    inline Unk1B5CD8Loaded GetLoaded() const; // what its task loaded

    void FUN_001c29b4(const Unk1C29B4Info* info, const Unk1B5CD8Files* files); // 0x1C29B4: what to play

    /* 0x5C */ bool unk_5C; // set once it has a channel
    /* 0x5D */ u8 unk_5D;
    /* 0x5E */ u8 unk_5E; // its priority, less 64
    /* 0x5F */ s8 unk_5F;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ void* unk_64; // the wave information's file
    /* 0x68 */ void* unk_68; // the wave's file
    /* 0x6C */ Unk1C29B4Info unk_6C;
    /* 0x78 */ Unk1C2074 unk_78;
    /* 0x88 */ Unk60CB10 unk_88;
    /* 0x9C */ Unk63B520Node* channel;
    /* 0xA0 */ u8 state; // 1: no task yet, 2: a task loads its files, 3: they are loaded
    /* 0xA1 */ u8 unk_A1;
    /* 0xA2 */ u8 unk_A2; // set while the sound thread has it in its list
    /* 0xA4 */ struct Unk63B344* pool;
    /* 0xA8 */ struct Unk63B548* task; // what loads its files
    /* 0xAC */ Unk1B5CD8Files files;
}; // size = 0xC4

// One channel of a stream, and its blocks.
struct Unk1B5CB4 {
    Unk1B5CB4(); // 0x1B5CB4
    void Clear() {
        unk_000 = NULL;
        output = NULL;
    }

    /* 0x000 */ void* unk_000;
    /* 0x004 */ char unk_004[0x2C];
    /* 0x030 */ Unk5D60F8* output;
    /* 0x034 */ Unk1C151C blocks[32];
    /* 0x334 */ char unk_334[0xC];
}; // size = 0x340

// One track of a stream: which channels it plays on, and how.
struct Unk5D912C {
    void Reset() {
        unk_00 = 0;
        count = 0;
        unk_0D = 127;
        unk_0E = 64;
        unk_18 = 1.0f;
        unk_1C = 0.0f;
        unk_20 = 0.0f;
    }

    /* 0x00 */ u8 unk_00; // set while it is used
    /* 0x04 */ Unk1B5CB4* channels[2];
    /* 0x0C */ u8 count;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
}; // size = 0x24

// A voice that plays a stream.
struct Unk63B5F4 : Unk1B5D68, Unk1D0F1C {
    Unk63B5F4();                      // 0x194AC0
    virtual void vfunc_00();          // [0] 0
    virtual void vfunc_08();          // [2] 0x5D8DBC
    virtual void vfunc_0C();          // [3] 0x5D97CC
    virtual void vfunc_10();          // [4] 0x5D94D4
    virtual void vfunc_14();          // [5] 0x5D93DC
    virtual void vfunc_18(bool flag); // [6] 0x5D9454
    virtual void vfunc_1C();          // [7] 0
    virtual void Entry_vfunc_08();    // [2] of the second vtable: 0x5D9620
    virtual void Entry_vfunc_0C();    // [3] of the second vtable: 0x5D8E7C

    void FUN_005d912c(Unk5D912C* track); // 0x5D912C: hands the settings to a track's channels

    void FreeBlocks() {
        for (u32 i = 0; i < channelCount; i++) {
            if (channels[i].unk_000 != NULL) {
                FUN_001cc864(unk_64, channels[i].unk_000);
                channels[i].unk_000 = NULL;
            }
        }
    }
    void FreeOutputs() {
        for (s32 i = 0; i < channelCount; i++) {
            Unk1B5CB4& channel = channels[i];

            if (channel.output != NULL) {
                FUN_001d0cc0(channel.output);
                channel.output = NULL;
            }
        }
    }
    // Pauses the outputs or lets them go on, when it is not what they do already.
    void UpdatePaused() {
        s8 paused = 0;

        if (unk_0E) {
            paused = 1;
        }
        if (unk_55) {
            paused = 1;
        }
        if (unk_54 != paused) {
            for (u32 i = 0; i < channelCount; i++) {
                if (channels[i].output != NULL) {
                    FUN_005d62c4(channels[i].output, paused);
                }
            }
            unk_54 = paused;
        }
    }

    /* 0x050 */ u8 unk_50;
    /* 0x051 */ bool unk_51;
    /* 0x052 */ u8 unk_52;
    /* 0x053 */ u8 unk_53;
    /* 0x054 */ s8 unk_54; // whether the outputs are paused
    /* 0x055 */ u8 unk_55; // set while it waits for its data
    /* 0x056 */ u8 unk_56;
    /* 0x057 */ u8 unk_57;
    /* 0x058 */ u32 unk_58;
    /* 0x05C */ char unk_5C[0x4];
    /* 0x060 */ void* unk_60;
    /* 0x064 */ void* unk_64; // the pool its blocks come from
    /* 0x068 */ char unk_68[0xC];
    /* 0x074 */ s32 unk_74; // FUN_00146004 returns it
    /* 0x078 */ char unk_78[0x8];
    /* 0x080 */ u8 unk_80;
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88;
    /* 0x089 */ char unk_89[0x3];
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ char unk_90[0x8];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ char unk_9C[0x58];
    /* 0x0F4 */ f32 unk_F4;
    /* 0x0F8 */ u8 unk_F8;
    /* 0x0F9 */ u8 unk_F9;
    /* 0x0FA */ u8 unk_FA;
    /* 0x0FC */ u32 unk_FC;
    /* 0x100 */ char unk_100[0x10C];
    /* 0x20C */ u32 unk_20C;
    /* 0x210 */ u32 channelCount;
    /* 0x214 */ u32 trackCount;
    /* 0x218 */ Unk1B5CB4 channels[8];
    /* 0x1C18 */ Unk5D912C tracks[4];
}; // size = 0x1CA8 (at least)

// What FUN_001ccab4 takes by value when it hands a stream's voice a block to play.
struct Unk1CCAB4Params {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;    // where in the block it starts
    /* 0x08 */ void** unk_08; // one for each channel
    /* 0x0C */ s32 unk_0C;
};

extern "C" bool FUN_001ccab4(Unk63B5F4* self, s32 arg1, s32 arg2, u32 size, Unk1CCAB4Params params, s32 arg4, s32 arg5,
                             s32 arg6, s32 arg7); // 0x1CCAB4
extern "C" void FUN_001c316c(Unk63B5F4* self, s32 arg1, s32 arg2, u32 size, Unk1CCAB4Params params,
                             s32 arg4); // 0x1C316C

// What a sequence's voice keeps of a bank: where it is.
struct Unk5D5420 {
    Unk5D5420(); // 0x1C20A4

    /* 0x0 */ void* unk_0;
    /* 0x4 */ void* unk_4;
    /* 0x8 */ u8 active;
}; // size = 0xC

// What it keeps of a bank's waves.
struct Unk5D5E84 {
    Unk5D5E84(); // 0x1C20B8

    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u8 unk_C;
}; // size = 0x10

// Where a sequence starts.
struct Unk1B5E04Start {
    /* 0x0 */ u32 offset; // in its data
    /* 0x4 */ u8 unit;    // 0: position is in ticks, 1: in milliseconds
    /* 0x8 */ s32 position;
};

// The variables that a sequence's callback can use: the voice's, those of all voices and the track's.
// They are volatile because the game code reads a voice's while the sound code writes them. 0x60D484 (a sequence's
// variable commands) writes them, reached from the loop at 0x17D2B8 that steps the voices; 0x60D2EC reads a voice's
// with no lock, for the frog choir (0x383910, through 0x2B9AE4). 0x60D484 uses one pointer for all three sets, so all
// three are volatile, but only the voice's are known to be read from outside the sound code. Where the thread that runs
// 0x17D2B8 is started has not been found, so that the two are different threads is not shown.
struct Unk5D9E14Info {
    /* 0x0 */ volatile s16* voiceVariables;
    /* 0x4 */ volatile s16* globalVariables;
    /* 0x8 */ volatile s16* trackVariables;
    /* 0xC */ bool flag; // the track's
};

typedef void (*Unk5D9E14Callback)(u16 arg0, Unk5D9E14Info* info, void* arg);

// What its sequence's commands set for all of a voice's tracks.
struct Unk1B5E04Levels {
    Unk1B5E04Levels() : unk_4(127) {
    }

    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ Unk5D788CFade unk_4;
}; // size = 0xA

// A voice that plays a sequence, on up to 16 tracks.
struct Unk1B5E04 : Unk1B5D68, Unk63B58C, Unk1D0F1C {
    Unk1B5E04();                                 // 0x1B5E04
    virtual void vfunc_00();                     // [0] 0
    virtual void vfunc_08();                     // [2] 0x5D9B30
    virtual void vfunc_0C();                     // [3] 0x5DA2A0
    virtual void vfunc_10();                     // [4] 0x5D9EC4
    virtual void vfunc_14();                     // [5] 0x1CCCA4
    virtual void vfunc_18(bool flag);            // [6] 0x5D9E84
    virtual void Range_vfunc_08(u32 lo, u32 hi); // [2] of the second vtable: 0x618384
    // [8] 0x5D9E10: a voice left one of its tracks
    virtual void vfunc_20(Unk63B520Node* node);
    virtual void Entry_vfunc_08(); // [2] of the third vtable: 0x5D9F00
    virtual void Entry_vfunc_0C(); // [3] of the third vtable: 0x5D6304

    void FUN_001ccca8();                                        // 0x1CCCA8
    void FUN_005d9c0c();                                        // 0x5D9C0C: one step
    void FUN_005da384();                                        // 0x5DA384: steps it until it is where it starts
    inline bool Alloc();                                        // gets a task to load its files
    inline bool Load();                                         // whether the task has finished; queues it
    inline void SetFiles(const struct Unk5D9F08Loaded& loaded); // starts with what was loaded
    inline void SetFiles(const struct Unk63B640* loaded);
    void Skip(u8 unit, s32 position) {
        if (!unk_0C) {
            return;
        }
        switch (unit) {
            case 0:
                unk_6C += position;
                break;
            case 1:
                unk_70 += position;
                break;
        }
    }
    volatile s16* GetVariable(Unk63B520* track, s32 index);
    Unk63B520* GetTrack(s32 i) {
        if (i > 15) {
            return NULL;
        }
        return tracks[i];
    }

    // 0x5D9E14: hands the variables to the callback, when there is one, from one of the tracks
    void FUN_005d9e14(u16 arg1, Unk63B520* track);

    /* 0x05C */ char unk_5C[0x10];
    /* 0x06C */ u32 unk_6C; // how far it still has to go to where it starts, in ticks
    /* 0x070 */ f32 unk_70; // the same in milliseconds
    /* 0x074 */ Unk1B5E04Levels unk_74;
    /* 0x07E */ char unk_7E[0xA];
    /* 0x088 */ Unk5D9E14Callback callback;
    /* 0x08C */ void* callbackArg;
    /* 0x090 */ Unk63B520* tracks[16];
    /* 0x0D0 */ volatile s16 unk_D0[16]; // its variables (volatile: see Unk5D9E14Info)
    /* 0x0F0 */ u32 unk_F0;              // how far it has got, which FUN_00198b5c returns
    /* 0x0F4 */ Unk5D5E84 unk_F4[4];
    /* 0x134 */ Unk5D5420 unk_134[4];
    /* 0x164 */ u8 state; // as a wave's voice
    /* 0x165 */ u8 unk_165;
    /* 0x166 */ u8 unk_166; // set while the sound thread has it in its list
    /* 0x168 */ Unk1B5E04Start start;
    /* 0x174 */ struct Unk63B35C* pool;
    /* 0x178 */ struct Unk63B640* task; // what loads its files
    /* 0x17C */ Unk1B5E04Files files;
}; // size = 0x1B0

extern "C" {
extern volatile s16 D_007C4B24[16];      // the variables that all voices share (volatile: see Unk5D9E14Info)
void FUN_001c3e60(s32 index, s16 value); // 0x1C3E60: sets one of them

volatile s16* FUN_005d79f0(Unk63B520* self, s32 index); // 0x5D79F0: one of a track's 16 variables
volatile s16* FUN_005d9de4(Unk1B5E04* self,
                           s32 index);          // 0x5D9DE4: one of the voice's 16, then of those all voices share
void FUN_005d7a74(Unk63B520* self, s32 frames); // 0x5D7A74: stops its voices
void FUN_001d0f28(Unk63B520* self);             // 0x1D0F28: stops them and closes it
void FUN_001cc680(Unk63B520* track, const u8* data, u32 offset); // 0x1CC680: where it reads from
void FUN_001cc690(Unk63B520* track);                             // 0x1CC690: starts it
Unk63B520* FUN_001c3d70(Unk1B5E04* self, s32 index);             // 0x1C3D70: one of its tracks, NULL past the end
// 0x60E7A0: reads a command's argument, as its kind says.
s32 FUN_0060e7a0(void* self, const u8** position, Unk1B5E04* voice, Unk63B520* track, s32 kind);
}

inline volatile s16* Unk1B5E04::GetVariable(Unk63B520* track, s32 index) {
    if (index < 32) {
        return FUN_005d9de4(this, index);
    }
    if (index < 48) {
        return FUN_005d79f0(track, index - 32);
    }
    return NULL;
}

#endif

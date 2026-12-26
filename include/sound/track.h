// The sound library's sequence tracks: the class whose vtable address point is 0x63B520 (header at 0x63B518), and the
// voices each track keeps a list of. Written from the game's code; nothing names the types, so the names are
// placeholders.
#ifndef MM3D_SOUND_TRACK_H
#define MM3D_SOUND_TRACK_H

#include "grezzo/link_list.h"

// A value on its way from one level to another over a number of steps.
struct Unk5D77E0Fade {
    u8 Get() const {
        if (count >= limit) {
            return to;
        }
        return from + (to - from) * count / limit;
    }
    void Start(u8 value, u16 steps) {
        from = Get();
        to = value;
        limit = steps;
        count = 0;
    }

    /* 0x0 */ u8 from;
    /* 0x1 */ u8 to;
    /* 0x2 */ u16 limit;
    /* 0x4 */ u16 count;
};

// The same with signed counts, as a track keeps it.
struct Unk5D788CFade {
    Unk5D788CFade() : from(0), to(0), limit(0), count(0) {
    }
    void Set(u8 value) {
        from = value;
        to = value;
        limit = 0;
        count = 0;
    }
    void Step() {
        if (count < limit) {
            count++;
        }
    }

    /* 0x0 */ u8 from;
    /* 0x1 */ u8 to;
    /* 0x2 */ s16 limit;
    /* 0x4 */ s16 count;
};

// The record FUN_001c2074 sets up.
struct Unk1C2074 {
    Unk1C2074(); // 0x5D508C

    /* 0x0 */ f32 unk_0;
    /* 0x4 */ f32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ u8 unk_C;
    /* 0xD */ u8 unk_D;
    /* 0xE */ u8 unk_E;
};

// A channel's envelope.
struct Unk5D43B4 {
    void SetUnk18(u8 value); // the linker put its one instruction in place of the calls

    /* 0x00 */ u8 unk_00; // 0 at the start, 4 once released
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08; // the decay's rate
    /* 0x0C */ f32 unk_0C; // the release's rate
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ u8 unk_18;
}; // size = 0x1C

// One of a channel's four modulations.
struct Unk5DAE28 {
    /* 0x00 */ Unk1C2074 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
}; // size = 0x20

// A block of samples that an output plays.
struct Unk1C151C {
    Unk1C151C(); // 0x1C151C

    /* 0x00 */ u32 unk_00[6];
}; // size = 0x18

// What plays a channel: a hardware voice for each of up to two sides, and the settings they share.
struct Unk5D60F8 {
    /* 0x00 */ void* voices[2];
    /* 0x08 */ s32 count;
    /* 0x0C */ char unk_0C[0x9];
    /* 0x15 */ u8 unk_15; // set while it plays
    /* 0x16 */ char unk_16[0x1];
    /* 0x17 */ s8 unk_17; // whether it is paused
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u16 unk_20; // which settings have changed
    /* 0x22 */ char unk_22[0x1];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ char unk_24[0x8];
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
};

// What an output is started with.
struct Unk5D60F8Info {
    /* 0x00 */ u8 unk_00; // how the samples are encoded
    /* 0x04 */ s32 channelCount;
    /* 0x08 */ s32 rate;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ u32 frameCount;
    /* 0x14 */ char unk_14[0x60];
}; // size = 0x74

extern "C" {
void FUN_005d436c(Unk5D43B4* self, f32 value);                           // 0x5D436C: sets it up
void FUN_005d442c(Unk5D43B4* self, f32 value);                           // 0x5D442C: starts it
void FUN_005d4448(Unk5D43B4* self, s32 n);                               // 0x5D4448
void FUN_005d4468(Unk5D43B4* self, s32 n);                               // 0x5D4468
void FUN_005d44e0(Unk5D43B4* self, s32 index);                           // 0x5D44E0
void FUN_005dadfc(Unk5DAE28* self);                                      // 0x5DADFC: starts it
void FUN_005d60f8(Unk5D60F8* self, const Unk5D60F8Info* info, s32 arg2); // 0x5D60F8
void FUN_005d61cc(Unk5D60F8* self, u8 value);                            // 0x5D61CC
void FUN_005d61ec(Unk5D60F8* self, u8 value);                            // 0x5D61EC
void FUN_005d6260(Unk5D60F8* self, s32 mode);                            // 0x5D6260
void FUN_005d62c4(Unk5D60F8* self, s8 flag);                             // 0x5D62C4: pauses it or lets it go on
void FUN_005d62e4(Unk5D60F8* self);                                      // 0x5D62E4: starts it
void FUN_001cc504(Unk5D60F8* self, s8 value);                            // 0x1CC504
}

// A channel, or voice: what a track keeps a list of at +0x130, linked through +0x1AC.
struct Unk63B520Node;

// What a channel calls when it lets go of its output: why is 0 for a stop, 1 when the wave is over and 2 when another
// took it.
typedef void (*Unk63B520NodeCallback)(Unk63B520Node* node, s32 why, void* arg);

struct Unk63B520Node {
    bool IsPaused() {
        return unk_134;
    }
    void SetPaused(bool flag) {
        if (unk_135 && IsPaused() != flag) {
            unk_134 = flag;
            FUN_005d62c4(unk_1A8, flag);
        }
    }
    void FUN_005da6c0(const Unk5D60F8Info* info, s32 arg2);            // 0x5DA6C0
    void FUN_005da98c(const Unk5D60F8Info* info, s32 delay, s32 arg2); // 0x5DA98C: starts it
    void FUN_001d6f38();                                               // 0x1D6F38: stops it

    /* 0x000 */ char unk_000[0x94];
    /* 0x094 */ Unk5D43B4 unk_094;
    /* 0x0B0 */ Unk5DAE28 unk_0B0[4];
    /* 0x130 */ char unk_130[0x4];
    /* 0x134 */ u8 unk_134;
    /* 0x135 */ u8 unk_135;
    /* 0x136 */ u8 unk_136;
    /* 0x137 */ u8 unk_137; // set: FUN_005d7b44 leaves unk_168 alone
    /* 0x138 */ u8 unk_138; // set: FUN_001d6f38 leaves unk_1A8 alone
    /* 0x139 */ u8 unk_139; // set: FUN_005daa34 does nothing
    /* 0x13A */ char unk_13A[0x2E];
    /* 0x168 */ s32 unk_168; // counted up to unk_16C
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ char unk_170[0xC];
    /* 0x17C */ Unk5D77E0Fade unk_17C;
    /* 0x182 */ char unk_182[0xA];
    /* 0x18C */ s32 delay;
    /* 0x190 */ u8 unk_190;
    /* 0x191 */ u8 unk_191;
    /* 0x192 */ u8 unk_192;
    /* 0x193 */ u8 unk_193;
    /* 0x194 */ u8 unk_194;
    /* 0x195 */ u8 unk_195;
    /* 0x196 */ char unk_196[0xA];
    /* 0x1A0 */ Unk63B520NodeCallback callback; // cleared with its argument by FUN_001d6f20
    /* 0x1A4 */ void* callbackArg;
    /* 0x1A8 */ Unk5D60F8* unk_1A8;
    /* 0x1AC */ Unk63B520Node* next;
    /* 0x1B0 */ LinkNode link; // in the list of the pool it came from
};

// What tells the owner of a channel that it is over.

extern "C" {
Unk63B520Node* FUN_005da620(s32 count, s32 priority, Unk63B520NodeCallback callback, void* arg); // 0x5DA620: a channel
Unk63B520Node* FUN_005d8238(void* pool);                                                         // 0x5D8238
void FUN_005dabec(Unk63B520Node* self, Unk63B520NodeCallback callback, void* arg);               // 0x5DABEC
Unk5D60F8* FUN_001cc958(void* pool, s32 count, s32 priority, void (*callback)(void), void* arg); // 0x1CC958: an output
void FUN_001c2574(void);                                                                         // 0x1C2574
// Free functions, not methods: they test the node for NULL, which armcc drops from a method's `this`.
void FUN_001d6f20(Unk63B520Node* node);             // 0x1D6F20
void FUN_005da91c(Unk63B520Node* node);             // 0x5DA91C: lets go of its unk_1A8
void FUN_005daa34(Unk63B520Node* self);             // 0x5DAA34: starts its release
void FUN_005da600(Unk63B520Node* self, s32 amount); // 0x5DA600: adds to unk_168, up to unk_16C
}

struct Unk1B5E04;

// Where a track reads its commands.
struct Unk63B520Reader {
    /* 0x0 */ u32 data; // the sequence's
    /* 0x4 */ const u8* position;
    /* 0x8 */ bool flag; // what the commands that test something set
    /* 0x9 */ bool unk_9;
    /* 0xA */ bool unk_A;
    /* 0xB */ bool unk_B;
}; // size = 0xC

struct Unk63B520 {
    Unk63B520(); // 0x5D811C
    // [0] 0x5D81C0, [1] 0: calls 0x1D6AEC, then 0x1D6F38 on each node whose byte at +0x135 is set and 0x1D6F20 on
    // each node, and clears the list and the byte at +5
    virtual ~Unk63B520();
    virtual s32 vfunc_08(s32 arg) = 0; // [2]: reads one command; 1 at the end

    void FUN_001d6aec();                  // 0x1D6AEC: hands its settings to its voices
    void FUN_005d77e0(bool arg1, s32 ms); // 0x5D77E0: fades its voices out or in
    s32 FUN_005d788c(s32 arg);            // 0x5D788C: one step; -1 at the end
    void FUN_005d79bc();                  // 0x5D79BC: lets go of its voices
    void FUN_005d7a60(u8 arg1, f32 arg2); // 0x5D7A60
    void FUN_005d7ed0(s32 arg);           // 0x5D7ED0
    void FUN_005d7f9c();                  // 0x5D7F9C: back to its first settings

    void FreeNodes() {
        for (Unk63B520Node* node = nodes; node != NULL; node = node->next) {
            FUN_001d6f20(node);
        }
        nodes = NULL;
    }
    void StopNodes() {
        FUN_001d6aec();
        for (Unk63B520Node* node = nodes; node != NULL; node = node->next) {
            if (node->unk_135) {
                node->FUN_001d6f38();
            }
        }
        FreeNodes();
        unk_07A = 1;
    }
    void DropNodes() {
        for (Unk63B520Node* node = nodes; node != NULL; node = node->next) {
            FUN_001d6f20(node);
            FUN_005da91c(node);
        }
        nodes = NULL;
        unk_07A = 1;
    }

    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005; // set while it is open
    /* 0x006 */ char unk_006[0x2];
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ Unk63B520Reader reader;
    /* 0x028 */ char unk_028[0x50];
    /* 0x078 */ u8 unk_078;
    /* 0x079 */ char unk_079[0x1];
    /* 0x07A */ u8 unk_07A;
    /* 0x07B */ u8 unk_07B;
    /* 0x07C */ s32 wait;   // steps left before the next command
    /* 0x080 */ u8 unk_080; // set: it waits until its voices are gone
    /* 0x081 */ u8 unk_081;
    /* 0x082 */ u8 unk_082;
    /* 0x083 */ u8 unk_083;
    /* 0x084 */ u32 unk_084;
    /* 0x088 */ f32 unk_088;
    /* 0x08C */ Unk5D788CFade unk_08C[5];
    /* 0x0AA */ char unk_0AA[0x2];
    /* 0x0AC */ Unk1C2074 unk_0AC[4];
    /* 0x0EC */ u8 unk_0EC[4];
    /* 0x0F0 */ u8 unk_0F0;
    /* 0x0F1 */ u8 unk_0F1;
    /* 0x0F2 */ u8 unk_0F2;
    /* 0x0F3 */ char unk_0F3[0x1];
    /* 0x0F4 */ u8 unk_0F4;
    /* 0x0F5 */ u8 unk_0F5;
    /* 0x0F6 */ u8 unk_0F6;
    /* 0x0F7 */ u8 unk_0F7;
    /* 0x0F8 */ u8 unk_0F8;
    /* 0x0F9 */ u8 unk_0F9;
    /* 0x0FA */ u8 unk_0FA;
    /* 0x0FB */ u8 unk_0FB;
    /* 0x0FC */ u16 unk_0FC;
    /* 0x0FE */ u8 unk_0FE;
    /* 0x0FF */ u8 unk_0FF;
    /* 0x100 */ u8 unk_100;
    /* 0x101 */ u8 unk_101;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ s16 unk_10C[16];
    /* 0x12C */ Unk1B5E04* voice; // Unk63B6C0::Create sets it for the derived Unk63B5E0
    /* 0x130 */ Unk63B520Node* nodes;
};

#endif

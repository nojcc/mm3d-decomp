// The sound library's sequence tracks: the class whose vtable address point is 0x63B520 (header at 0x63B518), and the
// voices each track keeps a list of. Written from the game's code; nothing names the types, so the names are
// placeholders.
#ifndef MM3D_SOUND_TRACK_H
#define MM3D_SOUND_TRACK_H

#include "grezzo/link_list.h"
#include "sound/unk_1b5c30.h"

// A value on its way from one level to another over a number of steps.
struct Unk5D77E0Fade {
    Unk5D77E0Fade() : from(0), to(0), limit(0), count(0) {
    }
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

// The same with signed counts, as a track keeps it, for a value of either sign.
template <class T> struct Unk5D788CFadeOf {
    Unk5D788CFadeOf() : from(0), to(0), limit(0), count(0) {
    }
    Unk5D788CFadeOf(T value) {
        limit = 0;
        count = 0;
        from = value;
        to = value;
    }
    T Get() const {
        if (count >= limit) {
            return to;
        }
        return from + (to - from) * count / limit;
    }
    void Set(T value) {
        from = value;
        to = value;
        limit = 0;
        count = 0;
    }
    void Start(T value, s16 steps) {
        from = Get();
        to = value;
        limit = steps;
        count = 0;
    }
    void Step() {
        if (count < limit) {
            count++;
        }
    }

    /* 0x0 */ T from;
    /* 0x1 */ T to;
    /* 0x2 */ s16 limit;
    /* 0x4 */ s16 count;
};
typedef Unk5D788CFadeOf<u8> Unk5D788CFade;
typedef Unk5D788CFadeOf<s8> Unk5D788CFadeS8;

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
    Unk5D43B4();             // 0x5D44F4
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
    Unk5DAE28(); // 0x5DAE28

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

// What tells a channel that memory goes away (vtable address point 0x63B6D4).
struct Unk63B6D4 : Unk63B58C {
    Unk63B6D4(Unk63B520Node* node) : node(node) {
    }
    virtual void Range_vfunc_08(u32 lo, u32 hi); // [2] 0x5DAA84

    /* 0xC */ Unk63B520Node* node;
}; // size = 0x10

struct Unk63B520Node {
    Unk63B520Node(); // 0x5DAD28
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

    /* 0x000 */ Unk1C151C blocks[4];
    /* 0x060 */ char unk_060[0x24];
    /* 0x084 */ Unk63B6D4 unk_084;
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
    /* 0x1B0 */ SoundListNode link; // in the list of the pool it came from
};

// What tells the owner of a channel that it is over.

extern "C" {
extern const f32 D_006394D8; // 0x006394D8: where a channel's envelope starts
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
    /* 0x0 */ const u8* data; // the sequence's
    /* 0x4 */ const u8* position;
    /* 0x8 */ bool flag; // what the commands that test something set
    /* 0x9 */ bool unk_9;
    /* 0xA */ bool unk_A;
    /* 0xB */ bool unk_B;
}; // size = 0xC

// Where a track goes back to: from a call, or to the start of a loop.
struct Unk63B520Return {
    void Set(const u8* position, s32 count, bool isLoop) {
        this->position = position;
        this->count = count;
        this->isLoop = isLoop;
    }

    /* 0x0 */ u8 isLoop;
    /* 0x1 */ u8 count; // of a loop's turns left, 0 for no end
    /* 0x4 */ const u8* position;
};

// What a track is doing: where it reads, what it waits for, and its values that move by steps.
struct Unk63B520State {
    bool IsStackFull() const {
        return depth >= 10;
    }
    void PushLoop(bool isLoop, s32 count) {
        stack[depth].Set(reader.position, count, isLoop);
        depth++;
    }
    // Goes back to the start of the innermost loop, unless this was its last turn.
    void EndLoop() {
        if (depth == 0) {
            return;
        }
        Unk63B520Return* top = &stack[depth - 1];
        if (!top->isLoop) {
            return;
        }
        u8 count = top->count;
        if (count != 0) {
            count--;
            if (count == 0) {
                depth--;
                return;
            }
        }
        top->count = count;
        reader.position = top->position;
    }

    /* 0x00 */ Unk63B520Reader reader;
    /* 0x0C */ Unk63B520Return stack[10];
    /* 0x5C */ u8 depth; // how much of the stack is in use
    /* 0x5D */ bool unk_5D;
    /* 0x5E */ u8 unk_5E;
    /* 0x5F */ u8 unk_5F;
    /* 0x60 */ s32 wait;  // steps left before the next command
    /* 0x64 */ u8 unk_64; // set: it waits until its voices are gone
    /* 0x65 */ bool unk_65;
    /* 0x66 */ bool unk_66;
    /* 0x67 */ u8 unk_67;
    /* 0x68 */ u32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ Unk5D788CFade unk_70;
    /* 0x76 */ Unk5D788CFade unk_76;
    /* 0x7C */ Unk5D788CFadeS8 unk_7C;
    /* 0x82 */ Unk5D788CFadeS8 unk_82;
    /* 0x88 */ Unk5D788CFadeS8 unk_88;
    /* 0x90 */ Unk1C2074 unk_90[4];
    /* 0xD0 */ u8 unk_D0[4];
    /* 0xD4 */ u8 unk_D4;
    /* 0xD5 */ u8 unk_D5;
    /* 0xD6 */ s8 unk_D6;
    /* 0xD7 */ char unk_D7[0x1];
    /* 0xD8 */ s8 unk_D8;
    /* 0xD9 */ u8 unk_D9;
    /* 0xDA */ u8 unk_DA;
    /* 0xDB */ u8 unk_DB;
    /* 0xDC */ u8 unk_DC[4];
    /* 0xE0 */ u16 unk_E0;
    /* 0xE2 */ s8 unk_E2;
    /* 0xE3 */ u8 unk_E3;
    /* 0xE4 */ u8 unk_E4;
    /* 0xE5 */ u8 unk_E5;
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ f32 unk_EC;
}; // size = 0xF0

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
        state.unk_5E = 1;
    }
    void DropNodes() {
        for (Unk63B520Node* node = nodes; node != NULL; node = node->next) {
            FUN_001d6f20(node);
            FUN_005da91c(node);
        }
        nodes = NULL;
        state.unk_5E = 1;
    }

    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005; // set while it is open
    /* 0x006 */ char unk_006[0x2];
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ Unk63B520State state;
    /* 0x10C */ volatile s16 unk_10C[16]; // its variables (volatile: see Unk5D9E14Info in sound/voice.h)
    /* 0x12C */ Unk1B5E04* voice;         // Unk63B6C0::Create sets it for the derived Unk63B5E0
    /* 0x130 */ Unk63B520Node* nodes;
};

#endif

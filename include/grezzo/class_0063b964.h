// The class whose vtable address point is 0x63B964 (header at 0x63B95C): a factory, as Unk63B8FC. Slot 0 (0x5DF454)
// returns 28, the size of what it makes, and slot 2 (0x5DF45C) constructs a Unk63B890 in the memory it is given. No
// assert string names it.
#ifndef MM3D_CLASS_0063B964_H
#define MM3D_CLASS_0063B964_H

#include "global.h"
#include "copy_vec3f.h"

// The class whose vtable address point is 0x63B890 (header at 0x63B888), 28 bytes. Its constructor reads its fields
// from the data arg1 points to (offsets at +8 on, each from arg1), scaling a Vec3f by a constant, and passes arg4 to
// 0x5DFC54; it does not read arg2 or arg3.
//
// What slot 2 reads of the effect it is stepped with: the step, the time and length in the same unit, whose the effect
// is and where it is.
struct Unk63B890Effect {
    /* 0x00 */ f32 step;
    /* 0x04 */ f32 time;
    /* 0x08 */ f32 length;
    /* 0x0C */ char unk_0C[0xB4];
    /* 0xC0 */ void* unk_C0;
    /* 0xC4 */ char unk_C4[0x4];
    /* 0xC8 */ Vec3f pos;
};

struct Unk63B890Part {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ Vec3f unk_24;
    /* 0x30 */ char unk_30[0x86];
    /* 0xB6 */ u8 ended;
};

// What FUN_005dca4c starts an effect with.
struct Unk5DCA4CParams {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ u8 unk_18;
}; // size = 0x1C

extern "C" void FUN_005dca4c(void* self, u16 count, void* arg2, const Unk5DCA4CParams* params, s32 arg4,
                             f32 arg5); // 0x5DCA4C

// What the constructor reads: the offsets, from the data itself, of one block for each setting. Each block has
// eight bytes before its value.
struct Unk63B890Data {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u32 modeOffset;
    /* 0x0C */ u32 timesOffset;
    /* 0x10 */ u32 targetOffset;
    /* 0x14 */ u32 countOffset;
    /* 0x18 */ u32 unk_18;
};

struct Unk63B890ByteBlock {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 value;
};

struct Unk63B890CountBlock {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u16 value;
};

struct Unk63B890IndexBlock {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 value;
};

// next, last and interval, in percent.
struct Unk63B890TimesBlock {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 next;
    /* 0x0C */ f32 last;
    /* 0x10 */ f32 interval;
};

extern "C" void* FUN_005dfc54(void* self, s32 index); // 0x5DFC54

struct Unk63B890 {
    Unk63B890(void* arg1, s32 arg2, s32 arg3, void* arg4, s32 arg5);                 // 0x5DE96C
    virtual ~Unk63B890();                                                            // [0] 0x5DEA14, [1] 0
    virtual bool vfunc_08(const Unk63B890Effect* effect, const Unk63B890Part* part); // [2] 0x5DE738

    void Start(const Unk63B890Effect* effect, const Unk63B890Part* part) {
        Unk5DCA4CParams params;

        CopyVec3f(&params.pos, &effect->pos);
        params.unk_18 = unk_05;
        if (unk_05) {
            CopyVec3f(&params.unk_0C, &part->unk_24);
        } else {
            params.unk_0C.x = 0.0f;
            params.unk_0C.y = 0.0f;
            params.unk_0C.z = 0.0f;
        }
        FUN_005dca4c(target, count, effect->unk_C0, &params, 1, effect->step);
    }

    /* 0x04 */ u8 mode;   // 0 at the end, 1 once, 2 every interval from next to last
    /* 0x05 */ u8 unk_05; // whether to pass the part's unk_24 on
    /* 0x06 */ u16 count;
    /* 0x08 */ f32 next; // as a part of the length, as last and interval
    /* 0x0C */ f32 last;
    /* 0x10 */ f32 interval;
    /* 0x14 */ void* target;
    /* 0x18 */ u8 started;
}; // size = 0x1C

struct Unk63B964 {
    virtual u32 vfunc_00();                                                                  // [0] 0x5DF454: 28
    virtual void vfunc_04();                                                                 // [1] 0
    virtual void* vfunc_08(void* mem, void* arg1, s32 arg2, s32 arg3, void* arg4, s32 arg5); // [2] 0x5DF45C
};

#endif

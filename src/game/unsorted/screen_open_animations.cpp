/* armcc 5.04 b82 matched TU. */
/* FUN_005ffb94 (0x5FFB94): starts its second animation, resetting its six panes. FUN_005ffc10 (0x5FFC10): starts its
 * first animation, resetting its six panes. FUN_005ff830 (0x5FF830): opens its screen, with a sound when asked.
 * FUN_005ff8f0 (0x5FF8F0): leaves its screen. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h" // D_00656010

class Unk5FF8F0Part {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(s32 on);
};
struct Unk5FF8F0Bits {
    u32 on;
    u32 off;
};
struct Unk5FF8F0State {
    char unk_00[0x48];
    Unk5FF8F0Bits bits;
    void Hide() {
        if (bits.on & 1) {
            Unk5FF8F0Bits next;
            next.on = (bits.on & ~1) | 0x20000;
            next.off = bits.off & ~0x20000;
            bits = next;
        }
    }
};
struct Unk5FF8F0Widget {
    char unk_00[0x3C];
    Unk5FF8F0State state;
};
struct Unk5FF8F0 {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ u8 kind;
    /* 0x175 */ u8 state;
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ char unk_177[0x5];
    /* 0x17C */ Unk5FF8F0Part* parts[6];
    /* 0x194 */ UiAnimPlayer* player;
    /* 0x198 */ char unk_198[0x8];
    /* 0x1A0 */ UiAnim* anims[6];
    /* 0x1B8 */ char unk_1B8[0x44];
    /* 0x1FC */ Unk5FF8F0Widget* widget;
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ s32 unk_208;
    /* 0x20C */ char unk_20C[0xA];
    /* 0x216 */ u8 unk_216;
};
static inline void ResetParts(Unk5FF8F0* self) {
    s32 i;
    for (i = 0; i < 6; i++) {
        self->parts[i]->v10(0);
    }
}

static inline void Clear(Unk5FF8F0* self) {
    self->unk_204 = 0;
    self->unk_208 = 0;
    D_00656010 = NULL;
    for (s32 i = 0; i < 6; i++) {
        self->parts[i]->v10(0);
    }
}

extern "C" {

void FUN_005ffb94(Unk5FF8F0* self) {
    self->unk_176 = 0;
    self->unk_204 = 0;
    self->unk_208 = 0;
    D_00656010 = NULL;
    ResetParts(self);
    if (self->unk_216 == 0) {
        UiAnimPlayer_Play(self->player, self->anims[5], 0, 0.0f);
    }
    self->state = 3;
}

void FUN_005ffc10(Unk5FF8F0* self) {
    self->unk_176 = 0;
    self->unk_204 = 0;
    self->unk_208 = 0;
    D_00656010 = NULL;
    ResetParts(self);
    if (self->unk_216 == 1) {
        UiAnimPlayer_Play(self->player, self->anims[4], 0, 0.0f);
    }
    self->state = 2;
}

void FUN_005ff830(Unk5FF8F0* self, u8 arg1, s32 sound) {
    self->unk_176 = 0;
    if (sound != 0) {
        Audio_PlaySfx(self->kind == 11 ? 0x10007A7 : 0x100076C);
    }
    Clear(self);
    if (arg1 == 0) {
        UiAnimPlayer_Play(self->player, self->anims[0], 0, 0.0f);
    } else {
        UiAnimPlayer_Play(self->player, self->anims[1], 0, 0.0f);
    }
    self->unk_216 = arg1;
    self->state = 1;
}

void FUN_005ff8f0(Unk5FF8F0* self) {
    self->unk_204 = 0;
    self->unk_208 = 0;
    D_00656010 = NULL;
    s32 i = 0;
    while (i < 6) {
        self->parts[i]->v10(0);
        i++;
    }
    if (self->unk_216 == 0) {
        UiAnimPlayer_Play(self->player, self->anims[2], 0, 0.0f);
    } else {
        UiAnimPlayer_Play(self->player, self->anims[3], 0, 0.0f);
    }
    self->widget->state.Hide();
    self->state = 7;
}
}

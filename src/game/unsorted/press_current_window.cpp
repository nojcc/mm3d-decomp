/* armcc 5.04 b82 matched TU. */
/* FUN_00614c70 (0x614C70): makes a window current again when it is pressed while nothing moves. Written from the game's
 * code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

struct Unk614C70Window {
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
    virtual void v10(s32 a);
}; // size = 0x4

struct Unk614C70Part {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ char unk_34[4];
    /* 0x38 */ s32 unk_38;
}; // size = 0x3C

struct Unk614C70 {
    /* 0x000 */ char unk_000[0x176];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ char unk_177[0x89];
    /* 0x200 */ Unk614C70Part* unk_200;
    /* 0x204 */ char unk_204[0xC];
    /* 0x210 */ f32 unk_210;
}; // size = 0x214

static inline s32 IsIdle(Unk614C70Part* p) {
    if (p->unk_30 != 0) {
        return false;
    }
    return p->unk_38 == 0;
}

extern "C" {

s32 FUN_00614c70(void* base, Unk614C70Window* window, s32 pressed) {
    Unk614C70* self = (Unk614C70*)((char*)base - 0x170);
    if ((self->unk_210 > 0.0f) || !IsIdle(self->unk_200) || self->unk_176) {
        return false;
    }
    void* current = D_00656010;
    if (pressed && (current == window) && (self->unk_200 != NULL)) {
        window->v10(2);
        return true;
    }
    return false;
}
}

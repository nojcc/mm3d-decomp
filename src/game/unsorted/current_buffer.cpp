/* armcc 5.04 b82 matched TU. */
/* FUN_001361bc: the object's buffer pointer: of the two at +0x1C, the one bit 0 of +0x19 picks when the byte at +0x18
 * is 1, else the first; called from 0x109B5C, 0x14115C, 0x1F1A94 and 0x33BDF8. FUN_0013618c, just before it, returns
 * the attachment for a GL attachment point: +0x10 for 0x8CE0 (GL_COLOR_ATTACHMENT0), +0x14 for 0x100 or 0x821A (the
 * depth bit and GL_DEPTH_STENCIL_ATTACHMENT), else NULL. Written from the game's code; no assert string names the
 * file. */
#include "global.h"

struct Unk1361BC {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ void* colorAttachment;
    /* 0x14 */ void* depthAttachment;
    /* 0x18 */ u8 unk_18; // 1: two buffers, picked by bit 0 of unk_19
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ char unk_1A[0x2];
    /* 0x1C */ void* buffers[2];
};

extern "C" void* FUN_0013618c(Unk1361BC* self, u32 attachment) {
    if (attachment == 0x8CE0) {
        return self->colorAttachment;
    }
    if (attachment == 0x100 || attachment == 0x821A) {
        return self->depthAttachment;
    }
    return NULL;
}

extern "C" void* FUN_001361bc(Unk1361BC* self) {
    if (self->unk_18 == 1) {
        return self->buffers[self->unk_19 & 1];
    }
    return self->buffers[0];
}

/* armcc 5.04 b82 matched TU. */
/* FUN_006111c8: true when the object has no request at +0x170, or its request is not busy (u8 at +0x8) and its id
 * (+0xC) is one of the object's ids at +0x174 and +0x17C; called from 0x5A5B54 and 0x5A6CB0. Written from the
 * game's code; no assert string names the file. */
#include "global.h"

struct Unk6111C8Request {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 busy;
    /* 0x9 */ char unk_9[0x3];
    /* 0xC */ s32 id;
};

struct Unk6111C8 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ Unk6111C8Request* request;
    /* 0x174 */ s32 idA;
    /* 0x178 */ char unk_178[0x4];
    /* 0x17C */ s32 idB;
};

extern "C" s32 FUN_006111c8(Unk6111C8* self) {
    Unk6111C8Request* request = self->request;

    if (request != NULL) {
        if (request->busy) {
            return false;
        }
        if (request->id != self->idA && request->id != self->idB) {
            return false;
        }
    }
    return true;
}

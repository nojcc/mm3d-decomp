/* armcc 5.04 b82 matched TU. */
/* FUN_001391a8 (0x1391A8): clears the byte of D_006A0DCC when the object the field points to is the one it is
 * waiting for, and has got no further than it asks. FUN_001bfd84 (0x1BFD84): clears the byte of D_006A0DD8 when
 * the object the field points to is the one it is waiting for, and has got no further than it asks. Written from
 * the game's code. */
#include "global.h"
#include "unk_weak_ref.h"

struct Unk1391A8Wait {
    u8 active;
    char unk_01[3];
    s32 id;
    u32 position;
};
typedef struct Unk1391A8Object {
    /* 0x00 */ char unk_00[0xAC];
    /* 0xAC */ s32 id;
} Unk1391A8Object;

extern "C" {

extern struct Unk1391A8Wait D_006A0DCC;
extern struct Unk1391A8Wait D_006A0DD8;

void FUN_001391a8(Unk1391A8Object** field) {
    UnkWeakRef ref((void**)field);
    Unk1391A8Object* obj = *field;

    if ((obj != NULL ? obj->id : -1) == D_006A0DCC.id) {
        if ((ref.obj != NULL ? (u32)FUN_00198b5c((struct Unk198B5C*)ref.obj) : 0) <= D_006A0DCC.position) {
            D_006A0DCC.active = false;
        }
    }
}

void FUN_001bfd84(Unk1391A8Object** field) {
    UnkWeakRef ref((void**)field);
    Unk1391A8Object* obj = *field;

    if ((obj != NULL ? obj->id : -1) == D_006A0DD8.id) {
        if ((ref.obj != NULL ? (u32)FUN_00198b5c((struct Unk198B5C*)ref.obj) : 0) <= D_006A0DD8.position) {
            D_006A0DD8.active = false;
        }
    }
}
}

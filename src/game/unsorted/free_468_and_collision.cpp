/* armcc 5.04 b82 matched TU. */
/* FUN_00499540 (0x499540): frees the object at +0x468 through its slot 6, clears the byte at +0x4D5 and removes its
 * collision. Written from the game's code. */
#include "global.h"

struct Unk499540Obj {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
};

typedef struct Unk499540 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x25C];
    /* 0x468 */ Unk499540Obj unk_468;
    /* 0x46C */ char unk_46C[0x69];
    /* 0x4D5 */ u8 unk_4D5;
} Unk499540;

// The game calls slot 6 through the object's vtable, so it reaches the object through a pointer: armcc calls a member's
// function directly.
static inline void Unk499540Obj_Free(Unk499540Obj* obj) {
    obj->vfunc_18();
}

extern "C" {

void FUN_00499540(Unk499540* self, PlayState* play) {
    Unk499540Obj_Free(&self->unk_468);
    self->unk_4D5 = 0;
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
}
}

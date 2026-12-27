/* armcc 5.04 b82 matched TU. */
/* FUN_0032659c (0x32659C): frees an actor's skeleton and the object at +0x630 through its slot 6. Written from the
 * game's code. */
#include "global.h"

struct Unk326630 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
};

typedef struct Unk32659C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x3A8];
    /* 0x630 */ Unk326630 unk_630;
} Unk32659C;

// The game calls slot 6 through the object's vtable, so it reaches the object through a pointer: armcc calls a member's
// function directly.
static inline void Unk326630_Free(Unk326630* obj) {
    obj->vfunc_18();
}

extern "C" {

void FUN_0032659c(Unk32659C* self) {
    FUN_001fd148(&self->skelAnime);
    Unk326630_Free(&self->unk_630);
}
}

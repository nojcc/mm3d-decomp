/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d41a8 (0x5D41A8): calls slot 3 of the object at +0, when there is one, with the word at +0xC and its argument.
 * FUN_005d9ed0 (0x5D9ED0): calls slot 2 of the object at +0x80 with its arguments. Both are among the functions of the
 * sound player's classes. Written from the game's code. */
#include "global.h"

class Unk5D41A8Obj {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C(u32 arg0, void* arg1);
};

typedef struct Unk5D41A8 {
    /* 0x0 */ Unk5D41A8Obj* unk_0;
    /* 0x4 */ char unk_4[0x8];
    /* 0xC */ u32 unk_C;
} Unk5D41A8;

struct Unk5D9ED0;

class Unk5D9ED0Obj {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(Unk5D9ED0* self, void* arg1, void* arg2);
};

typedef struct Unk5D9ED0 {
    /* 0x00 */ char unk_00[0x80];
    /* 0x80 */ Unk5D9ED0Obj* unk_80;
} Unk5D9ED0;

extern "C" {

void FUN_005d41a8(Unk5D41A8* self, void* arg) {
    if (self->unk_0 != NULL) {
        self->unk_0->vfunc_0C(self->unk_C, arg);
    }
}

void FUN_005d9ed0(Unk5D9ED0* self, void* arg1, void* arg2) {
    self->unk_80->vfunc_08(self, arg1, arg2);
}
}

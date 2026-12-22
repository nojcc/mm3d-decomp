/* armcc 5.04 b82 matched TU. */
/* FUN_005fbe68 (0x5FBE68): calls slot 6 of the object FUN_001b87fc gives for the word at +0x43C. Written from the
 * game's code. */
#include "global.h"

class Unk5FBE68Obj {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
};

typedef struct Unk5FBE68 {
    /* 0x0 */ char unk_0[0x43C];
    /* 0x43C */ void* unk_43C;
} Unk5FBE68;

extern "C" {

Unk5FBE68Obj* FUN_001b87fc(void* arg); // 0x1B87FC

void FUN_005fbe68(Unk5FBE68* self) {
    FUN_001b87fc(self->unk_43C)->vfunc_18();
}
}

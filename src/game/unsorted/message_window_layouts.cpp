/* armcc 5.04 b82 matched TU. */
/* FUN_00135790 (0x135790): takes a layout project's message window and telop, letting go of the ones it had. Written
 * from the game's code. */
#include "global.h"

struct Unk135790Layout {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
}; // size = 0x4

typedef struct Unk135790Mgr {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ LayoutProject project;
} Unk135790Mgr; // size = 0x28

typedef struct Unk135790 {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ Unk135790Layout* window;
    /* 0x30 */ Unk135790Layout* telop;
    /* 0x34 */ Unk135790Mgr* mgr;
} Unk135790; // size = 0x38

extern "C" {

s32 FUN_00135790(Unk135790* self, Unk135790Mgr* mgr) {
    if (self->window != NULL && self->mgr != NULL) {
        self->window->vfunc_0C();
        FUN_001694d8(self->mgr, self->window);
        if (self->telop != NULL) {
            self->telop->vfunc_0C();
            FUN_001694d8(self->mgr, self->telop);
        }
    }
    self->mgr = mgr;
    self->window = FUN_001694d0(mgr, mgr->project.FindId("Joker.Main.MessageWindow"), 0x30000);
    self->telop = FUN_001694d0(mgr, mgr->project.FindId("Joker.Main.Telop"), 0x30000);
    return 1;
}
}

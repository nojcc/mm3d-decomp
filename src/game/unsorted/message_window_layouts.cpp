/* armcc 5.04 b82 matched TU. */
/* FUN_00135790 (0x135790): takes a layout project's message window and telop, letting go of the ones it had. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/class_0063d0f4.h"
#include "z3Dlayout.h"
#include "z3Dmessage.h"

extern "C" {

s32 FUN_00135790(MessageMgr* self, LayoutManager* mgr) {
    if (self->window != NULL && self->layoutManager != NULL) {
        self->window->vfunc_0C();
        self->layoutManager->Destroy(self->window);
        if (self->layout != NULL) {
            self->layout->vfunc_0C();
            self->layoutManager->Destroy(self->layout);
        }
    }
    self->layoutManager = mgr;
    self->window = (MessageWindow*)mgr->Create(mgr->project.FindId("Joker.Main.MessageWindow"), 0x30000);
    self->layout = mgr->Create(mgr->project.FindId("Joker.Main.Telop"), 0x30000);
    return 1;
}
}

/* armcc 5.04 b82 matched TU. */
/* FUN_00159808 (0x159808): closes the file unless its state is already final. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c7e4.h"
#include "grezzo/movie_player.h"

extern "C" {

void FUN_00159808(Unk63C7D4* self) {
    void* p = FUN_00158ae0();

    if (self->state == 2 || self->state == 3) {
        return;
    }
    if (self->state == 6 || self->state == 7 || self->state == 1) {
        return;
    }
    self->unk_10->vfunc_04();
    FUN_00159408(p);
    self->state = 6;
    self->unk_08 = -1;
}
}

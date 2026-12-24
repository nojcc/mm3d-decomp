/* armcc 5.04 b82 matched TU. */
/* FUN_0017e3c4 (0x17E3C4): makes this model's animation player, and gives it the animation. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/anim_player_factories.h"
#include <new>

struct Unk17E3C4 {
    void* model;
    Unk17DE10* target;
    AnimPlayer* player;
};

extern "C" {

void FUN_0017e3c4(Unk17E3C4* self, void* model, CmabResource* anim) {
    self->model = model;
    Unk17DE10* target = (Unk17DE10*)FUN_001df978(D_0072F7F0, sizeof(Unk17DE10), D_0063E238);
    self->target = target != NULL ? FUN_0017de10(target) : target;
    FUN_0021a278(self->target, self->model);
    self->player = new (FUN_001df978(D_0072F7F0, sizeof(AnimPlayer), D_0063E294)) AnimPlayer();
    self->player->SetModel(self->target);
    self->player->SetAnim(anim);
}
}

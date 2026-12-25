/* armcc 5.04 b82. */
/* FUN_0052d1c4 (0x52D1C4): makes its model, removes the actor when its switch is set, else takes its attention
 * range from the parameters. The code mm's EnFr_Init has at its start. Written from the game's code. */
#include "global.h"

typedef struct Unk52D1C4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ struct Model* model;
} Unk52D1C4;

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after its next instruction.
void FUN_0052d1c4(Actor* thisx, PlayState* play) {
    Unk52D1C4* self = (Unk52D1C4*)thisx;

    self->model = (struct Model*)func_003B9C2C(&self->actor, play, 0x70, 1);
    if (Flags_GetSwitch(play, self->actor.params & 0x7F)) {
        Actor_Kill(&self->actor);
        return;
    }
    self->actor.attentionRangeType = (self->actor.params >> 7) & 0xF;
}
#endif
}

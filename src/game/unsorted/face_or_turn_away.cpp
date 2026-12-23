/* armcc 5.04 b82 matched TU. */
/* FUN_004d43b4 (0x4D43B4): faces the player or turns away in two of its kinds, then acts. Written from the game's code.
 */
#include "global.h"

struct Unk4D43B4 { /* 0x000 */
    Actor actor;
    char unk_1F8[0x14];
    void (*actionFunc)(Unk4D43B4*, PlayState*);
    char unk_210[0x28];
    Vec3f unk_238;
};

extern "C" {

void FUN_004d43b4(Actor* thisx, PlayState* play) {
    Unk4D43B4* self = (Unk4D43B4*)thisx;
    Player* player = GET_PLAYER(play);

    if ((thisx->params & 0xF) == 0 || (thisx->params & 0xF) == 2) {
        s32 yaw = thisx->home.rot.y;
        s16 diff = thisx->yawTowardsPlayer - yaw;

        if (diff < -0x4000 || diff > 0x4000) {
            yaw += 0x8000;
        }
        thisx->shape.rot.y = yaw;
    }
    self->actionFunc(self, play);
    Math_Vec3f_Copy(&self->unk_238, FUN_0022323c(player, 0));
}
}

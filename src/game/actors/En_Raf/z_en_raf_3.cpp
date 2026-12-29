/* armcc 5.04 b82 matched TU. */
/* FUN_00521eb8 (0x521EB8): waits, then sets its leaves back and starts to grow. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Raf/z_en_raf.h"

extern "C" {

void FUN_00521eb8(EnRaf* self, PlayState* play) {
    Vec3f scale;
    s32 i;

    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    if (self->timer == 0) {
        self->action = 7;
    }
    if (self->unk_91E >= 0) {
        if (DECR(self->unk_91E) == 0) {
            EnRaf_ChangeAnim(self, CARNIVOROUS_LILY_ANIM_SPIT);
            for (i = 0; i < 3; i++) {
                Math_Vec3f_Copy(&self->unk_838[D_0062501C[i]], &scale);
            }
            self->petalScaleType = CARNIVOROUS_LILY_PETAL_SCALE_TYPE_IDLE_OR_THROW;
            self->action = 0;
            self->unk_91E = (s32)(((self->actor.params >> 7) & 0x1F) * 3.0f * 0.5f + 0.5f) + 45;
            self->actionFunc = FUN_0056bbd4;
        }
    }
}
}

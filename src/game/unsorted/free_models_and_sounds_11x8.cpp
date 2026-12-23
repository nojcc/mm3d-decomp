/* armcc 5.04 b82 matched TU. */
/* FUN_004dd4bc (0x4DD4BC): frees its colliders and models and stops the sound of each of its walls. Written from the
 * game's code. */
#include "global.h"

struct Unk4DD4BC { /* 0x000 */
    Actor actor;
    char p[4];
    void* models[11][8];
    ColliderCylinder collider;
    ColliderCylinder collider2;
};
struct Unk4DD4BCPlay {
    char p[0xD3F4];
    Vec3f pos[11][8];
};

extern "C" {

void FUN_004dd4bc(Unk4DD4BC* self, PlayState* play) {
    s32 i;
    s32 j;

    Collider_DestroyCylinder(play, &self->collider);
    Collider_DestroyCylinder(play, &self->collider2);
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 8; j++) {
            FUN_004d196c(&self->actor, &self->models[i][j], NULL);
            AudioSfx_StopByPos(&((Unk4DD4BCPlay*)play)->pos[i][j]);
        }
    }
}
}

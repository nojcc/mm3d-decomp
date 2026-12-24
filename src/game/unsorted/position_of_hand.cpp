/* armcc 5.04 b82 matched TU. */
/* FUN_0059c3f0 (0x59C3F0): where the actor's hand is. Written from the game's code. */
#include "global.h"
#include "copy_vec3f.h"

struct Unk59C3F0O {
    Vec3f pos;
    char x[24];
};
typedef struct Unk59C3F0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x170];
    /* 0x368 */ Model* skel;
} Unk59C3F0;

extern "C" {

void FUN_0059c3f0(Unk59C3F0* self, Vec3f* pos) {
    Unk59C3F0O out;

    if (self->actor.scale.y >= 0.0f) {
        FUN_0020d8ec(self, FUN_00239320(self->skel, 17), &out);
        CopyVec3f(pos, &out.pos);
    } else {
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
}
}

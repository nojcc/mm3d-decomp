/* armcc 5.04 b82 matched TU. */
/* FUN_0032d014 (0x32D014): has the horse rear, with its neigh. Written from the game's code. */
#include "z_en_horse.h"

extern "C" {

void FUN_0032d014(EnHorse* self, PlayState* play) {
    self->animIndex = 3;
    self->cutsceneAction = 3;
    self->cutsceneFlags &= ~4;
    u32 flags = self->stateFlags;
    self->stateFlags = flags & ~0x800;
    if (self->stateFlags & 0x8000000) {
        Vec3f* pos = &self->unk_21C;
        CopyF32(&pos->x, &self->unk_228.x);
        CopyF32(&pos->y, &self->unk_228.y);
        CopyF32(&pos->z, &self->unk_228.z);
        Audio_PlaySfx_AtPos(pos, self->type == 2 ? 0x100029A : 0x100025B);
    }
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), 2, -3.0f);
}
}

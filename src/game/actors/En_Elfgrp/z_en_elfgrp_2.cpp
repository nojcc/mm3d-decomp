/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.c.
 * EnElfgrp_SpawnStrayFairies in its own unit: z_en_elfgrp.cpp calls it. Actor_Spawn's last argument is 1.
 * mm's STRAY_FAIRY_PARAMS flag argument is 0, so the params are the type's low 3 bits at bit 6, with the
 * fairy kind in the low bits.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Elfgrp/z_en_elfgrp.h"

#define STRAY_FAIRY_PARAMS(flag, nonDungeonArea, type) \
    ((((flag) & 0x7F) << 9) | (((nonDungeonArea) & 7) << 6) | ((type) & 0xF))

extern "C" {

#ifdef NON_MATCHING
// 24 off, three short. The type's mask and the y + 20 are hoisted out of both branches; the game computes
// each inside its branch, so the flag add uses r4 and the player pointer's registers follow.
void EnElfgrp_SpawnStrayFairies(EnElfgrp* self, PlayState* play, s32 count, s32 fairyType) {
    s32 i;
    Actor* strayFairy;
    s32 strayFairyParams;
    Vec3f spawnCenterPos;
    Player* player = GET_PLAYER(play);

    if (fairyType == 0) {
        self->stateFlags |= ELFGRP_STATE_3;
    }

    if (fairyType == 0) {
        spawnCenterPos = self->actor.world.pos;
        spawnCenterPos.y += 20.0f;
        strayFairyParams = STRAY_FAIRY_PARAMS(0, self->type, STRAY_FAIRY_TYPE_FAIRY_FOUNTAIN);
    } else {
        spawnCenterPos = player->actor.world.pos;
        spawnCenterPos.y += 20.0f;
        strayFairyParams = STRAY_FAIRY_PARAMS(0, self->type, STRAY_FAIRY_TYPE_RETURNING_TO_FOUNTAIN);
    }

    for (i = 0; i < count; i++) {
        strayFairy =
            Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ELFORG, Rand_CenteredFloat(20.0f) + spawnCenterPos.x,
                        spawnCenterPos.y, Rand_CenteredFloat(20.0f) + spawnCenterPos.z, 0, 0, 0, strayFairyParams, 1);

        if (strayFairy == NULL) {
            continue;
        }
        CopyF32(&strayFairy->home.pos.x, &self->actor.home.pos.x);
        strayFairy->home.pos.y = self->actor.home.pos.y + 20.0f;
        CopyF32(&strayFairy->home.pos.z, &self->actor.home.pos.z);
    }
}
#endif
}

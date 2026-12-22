/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kibako2/z_obj_kibako2.c.
 * ObjKibako2_Update. `this` is `self`. The quiet gap is 12 frames (mm's 8) and the roll delay is
 * FUN_001f7488(40, 40), mm's Rand_S16Offset(40, 80).
 * ObjKibako2_Kill inlines the contents spawn. Actor_Spawn's last argument is MM3D's extra 1.
 */
#include "game/actors/Obj_Kibako2/z_obj_kibako2.h"

#define NA_SE_EN_STALGOLD_ROLL 0x1000642

extern "C" {

#ifdef NON_MATCHING
// 26 words off, two short. The game keeps the crate in a second register, compares the drop id with 0, and takes the
// skulltula flag from the low byte of the spawn param. Those are the same tests as mm's, so they stay as mm wrote them.
static bool ObjKibako2_ContainsSkulltula(ObjKibako2* self, PlayState* play) {
    s32 actorSpawnParam = KIBAKO2_SKULLTULA_SPAWN_PARAM(&self->dyna.actor);
    s32 flag = -1;

    if ((u16)actorSpawnParam & 3) {
        flag = ((actorSpawnParam & 0x3FC) >> 2) & 0xFF;
    }
    return !((flag >= 0) && Flags_GetTreasure(play, flag));
}

static void ObjKibako2_SpawnCollectible(ObjKibako2* self, PlayState* play) {
    s32 dropItem00Id = func_800A8150(KIBAKO2_COLLECTIBLE_ID(&self->dyna.actor));

    if (dropItem00Id > ITEM00_NO_DROP) {
        Item_DropCollectible(play, &self->dyna.actor.world.pos,
                             dropItem00Id | (KIBAKO2_COLLECTIBLE_FLAG(&self->dyna.actor) << 8));
    }
}

static void ObjKibako2_SpawnSkulltula(ObjKibako2* self, PlayState* play) {
    s16 yRotation;
    s32 actorSpawnParam;
    Actor* skulltula;

    if (ObjKibako2_ContainsSkulltula(self, play)) {
        actorSpawnParam = KIBAKO2_SKULLTULA_SPAWN_PARAM(&self->dyna.actor);
        yRotation = (Rand_Next() >> 0x11) + self->dyna.actor.yawTowardsPlayer + 0xC000;
        skulltula =
            Actor_Spawn(&play->actorCtx, play, ACTOR_EN_SW, self->dyna.actor.world.pos.x, self->dyna.actor.world.pos.y,
                        self->dyna.actor.world.pos.z, 0, yRotation, 0, actorSpawnParam, 1);
        if (skulltula != NULL) {
            skulltula->parent = &self->dyna.actor;
            skulltula->velocity.y = 13.0f;
            skulltula->speed = 0.0f;
        }
    }
}

void ObjKibako2_Kill(ObjKibako2* self, PlayState* play) {
    if (KIBAKO2_CONTENTS(&self->dyna.actor) == OBJKIBAKO2_CONTENTS_COLLECTIBLE) {
        ObjKibako2_SpawnCollectible(self, play);
    } else {
        ObjKibako2_SpawnSkulltula(self, play);
    }
    Actor_Kill(&self->dyna.actor);
}

#endif

#ifdef NON_MATCHING
// 21 words off, one long. The timer is loaded through a pool offset into r0; the game adds 0x200 and loads it into
// r1, and that register choice runs through the flag byte and the sfx. The quiet gap is 12 and the roll delay is
// FUN_001f7488(40, 40).
void ObjKibako2_Update(Actor* thisx, PlayState* play) {
    ObjKibako2* self = (ObjKibako2*)thisx;

    if (self->unk_1AC != 0) {
        play->actorCtx.flags |= ACTORCTX_FLAG_3;
    }

    if (self->skulltulaNoiseTimer >= 0) {
        if (self->skulltulaNoiseTimer == 0) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EN_STALGOLD_ROLL);
            if (Rand_ZeroOne() < 0.1f) {
                self->skulltulaNoiseTimer = FUN_001f7488(40, 40);
            } else {
                self->skulltulaNoiseTimer = 12;
            }
        } else {
            self->skulltulaNoiseTimer--;
        }
    }
    self->actionFunc(self, play);
}
#endif

// 0x4884C0: the draw slot of the profile that holds ObjKibako2_Update (0x68B408): draws the model at +0x26C with a
// copy of the actor's matrix.
void FUN_004884c0(Actor* thisx, PlayState* play) {
    ObjKibako2* self = (ObjKibako2*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->unk_26C != NULL) {
        FUN_001fe898(self->unk_26C, &mtx);
        FUN_0020a898(self->unk_26C, 0);
    }
}
}

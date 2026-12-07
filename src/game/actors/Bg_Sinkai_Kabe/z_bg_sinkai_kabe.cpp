/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Sinkai_Kabe/z_bg_sinkai_kabe.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d (BgSinkaiKabe_WaitForPlayer
 * has no other change), and MM3D's in BgSinkaiKabe_Init: the collision
 * header comes from the actor's object by index (FUN_00334434), where mm names gPinnacleRockPythonDenCol, and mm's
 * file-level sCurrentPythonIndex is PlayState's unk_CD70 in MM3D. Actor_SpawnAsChildAndCutscene takes MM3D's
 * extra last argument (1). mm's pads, for IDO's stack, are left out. */
#include "game/actors/Bg_Sinkai_Kabe/z_bg_sinkai_kabe.h"

extern "C" {

#ifdef NON_MATCHING
// 47 words off: armcc computes &play->actorCtx once, in r9, for both spawns, where the game computes it at each call;
// the registers after it differ.
void BgSinkaiKabe_Init(Actor* thisx, PlayState* play) {
    BgSinkaiKabe* self = (BgSinkaiKabe*)thisx;
    CollisionHeader* colHeader = NULL;
    Vec3f pos;
    s32 shouldSpawnSeahorse;
    s32 csId;
    s32 i;

    DynaPolyActor_Init(&self->dyna, 0);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 0), &colHeader);
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    Math_Vec3f_Copy(&pos, &self->dyna.actor.world.pos);
    pos.x += Math_SinS(self->dyna.actor.world.rot.y + 0x8000) * 3000.0f;
    pos.z += Math_CosS(self->dyna.actor.world.rot.y + 0x8000) * 3000.0f;
    csId = self->dyna.actor.csId;
    i = 0;

    // clang-format off
    while (csId != CS_ID_NONE) { self->csIdList[i] = csId; csId = CutsceneManager_GetAdditionalCsId(csId); i++; }
    // clang-format on

    self->dyna.actor.scale.x = 0.1f;
    self->dyna.actor.scale.y = 0.1f;
    self->dyna.actor.scale.z = 0.1f;
    self->pythonIndex = play->unk_CD70;
    play->unk_CD70++;

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_13_01)) {
        self->deepPython = Actor_SpawnAsChild(&play->actorCtx, &self->dyna.actor, play, ACTOR_EN_DRAGON, pos.x, pos.y,
                                              pos.z, 0, self->dyna.actor.world.rot.y, 1, self->dyna.actor.params);

        if (self->deepPython != NULL) {
            EnDragon* dragon = (EnDragon*)self->deepPython;

            dragon->grabCsId = self->csIdList[0];
            dragon->deathCsId = self->csIdList[1];
            dragon->actor.csId = self->dyna.actor.csId;
            Math_Vec3f_Copy(&dragon->burrowEntrancePos, &self->dyna.actor.world.pos);
            dragon->pythonIndex = self->pythonIndex;
        }
    } else {
        shouldSpawnSeahorse = false;
        if (((self->dyna.actor.params == 0) && CHECK_WEEKEVENTREG(WEEKEVENTREG_83_10)) ||
            ((self->dyna.actor.params == 1) && CHECK_WEEKEVENTREG(WEEKEVENTREG_83_20)) ||
            ((self->dyna.actor.params == 2) && CHECK_WEEKEVENTREG(WEEKEVENTREG_83_40)) ||
            ((self->dyna.actor.params == 3) && CHECK_WEEKEVENTREG(WEEKEVENTREG_83_80)) ||
            ((self->dyna.actor.params == 4) && CHECK_WEEKEVENTREG(WEEKEVENTREG_84_01)) ||
            ((self->dyna.actor.params == 5) && CHECK_WEEKEVENTREG(WEEKEVENTREG_84_02)) ||
            ((self->dyna.actor.params == 6) && CHECK_WEEKEVENTREG(WEEKEVENTREG_84_04)) ||
            ((self->dyna.actor.params == 7) && CHECK_WEEKEVENTREG(WEEKEVENTREG_84_08))) {
            shouldSpawnSeahorse = true;
        }

        Math_Vec3f_Copy(&pos, &self->dyna.actor.home.pos);
        pos.x += (Math_SinS(self->dyna.actor.world.rot.y + 0x8000) * 500.0f);
        pos.y += -100.0f;
        pos.z += (Math_CosS(self->dyna.actor.world.rot.y + 0x8000) * 500.0f);
        if (shouldSpawnSeahorse) {
            Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_EN_OT, pos.x, pos.y, pos.z, 0,
                                          self->dyna.actor.shape.rot.y, 0, SEAHORSE_PARAMS(SEAHORSE_TYPE_1, 0, 0),
                                          self->dyna.actor.csId, self->dyna.actor.halfDaysBits, NULL, 1);
        }

        Actor_Kill(&self->dyna.actor);
    }

    self->actionFunc = BgSinkaiKabe_WaitForPlayer;
}
#endif

void BgSinkaiKabe_WaitForPlayer(BgSinkaiKabe* self, PlayState* play) {
    if (self->deepPython != NULL) {
        if (self->deepPython->update != NULL) {
            EnDragon* dragon = (EnDragon*)self->deepPython;

            if (dragon->action == DEEP_PYTHON_ACTION_IDLE) {
                Player* player = GET_PLAYER(play);

                if ((self->dyna.actor.xzDistToPlayer < 500.0f) ||
                    ((ABS_ALT(BINANG_SUB(self->dyna.actor.yawTowardsPlayer, self->dyna.actor.world.rot.y)) < 0x2000) &&
                     (self->dyna.actor.xzDistToPlayer < 700.0f))) {
                    if (fabsf(self->dyna.actor.world.pos.y - player->actor.world.pos.y) < 400.0f) {
                        dragon->action = DEEP_PYTHON_ACTION_EXTEND;
                    }
                }
            }
        } else {
            self->deepPython = NULL;
        }
    }

    if (self->deepPython == NULL) {
        Actor_Kill(&self->dyna.actor);
    }
}
}

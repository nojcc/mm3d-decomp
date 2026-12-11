/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kendo_Kanban/z_obj_kendo_kanban.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the cylinder's position,
 * which is float in MM3D (Cylinderf), so ObjKendoKanban_UpdateCollision moves it without mm's TRUNCF_BINANG.
 * ObjKendoKanban_UpdateCollision is static: MM3D inlines it. */
#include "game/actors/Obj_Kendo_Kanban/z_obj_kendo_kanban.h"

extern "C" {

static void ObjKendoKanban_UpdateCollision(ObjKendoKanban* self, PlayState* play) {
    if ((self->actionFunc != ObjKendoKanban_Tumble) && (self->actionFunc != ObjKendoKanban_Settled)) {
        if (self->colliderTris.base.acFlags & AC_HIT) {
            self->colliderTris.base.acFlags &= ~AC_HIT;
            ObjKendoKanban_SetupTumble(self, play);
        }

        Collider_UpdateCylinder(&self->actor, &self->colliderCylinder);
        self->colliderCylinder.dim.pos.z -= 20.0f * Math_CosS(self->actor.shape.rot.y);
        self->colliderCylinder.dim.pos.x -= 20.0f * Math_SinS(self->actor.shape.rot.y);

        if (self->actionFunc == ObjKendoKanban_DoNothing) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->colliderTris.base);
        }
        FUN_002130a4(play, &play->colChkCtx, &self->colliderCylinder.base);
    }
}

#ifdef NON_MATCHING
// ObjKendoKanban_Settled, with ObjKendoKanban_IsPlayerOnTop inlined: 16 words off, register allocation only (the game
// keeps 3 * i in r5 and saves r4 and r5). MM3D tests the cross product against 0 (mm compares its two products).
static s32 ObjKendoKanban_IsPlayerOnTop(ObjKendoKanban* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 i;
    s32 j;
    Vec2f playerToCornerA;
    Vec2f playerToCornerB;
    s32 priorDir = OBJKENDOKANBAN_DIR_UNDETERMINED;

    for (i = 0; i < ARRAY_COUNT(self->cornerPos); i++) {
        j = (i != 3) ? (i + 1) : 0;

        playerToCornerA.z = self->cornerPos[i].z - player->actor.world.pos.z;
        playerToCornerA.x = self->cornerPos[i].x - player->actor.world.pos.x;
        playerToCornerB.z = self->cornerPos[j].z - player->actor.world.pos.z;
        playerToCornerB.x = self->cornerPos[j].x - player->actor.world.pos.x;
        if (((playerToCornerA.z * playerToCornerB.x) - (playerToCornerA.x * playerToCornerB.z)) > 0.0f) {
            if (priorDir == OBJKENDOKANBAN_DIR_UNDETERMINED) {
                priorDir = OBJKENDOKANBAN_DIR_UP;
            } else if (priorDir != OBJKENDOKANBAN_DIR_UP) {
                return false;
            }
        } else {
            if (priorDir == OBJKENDOKANBAN_DIR_UNDETERMINED) {
                priorDir = OBJKENDOKANBAN_DIR_DOWN;
            } else if (priorDir != OBJKENDOKANBAN_DIR_DOWN) {
                return false;
            }
        }
    }
    return true;
}

void ObjKendoKanban_Settled(ObjKendoKanban* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (ObjKendoKanban_IsPlayerOnTop(self, play) == true) {
        player->unk_AC0 = 700.0f;
    }
}
#endif

void ObjKendoKanban_Update(Actor* thisx, PlayState* play) {
    ObjKendoKanban* self = (ObjKendoKanban*)thisx;

    self->actionFunc(self, play);
    ObjKendoKanban_UpdateCollision(self, play);
}
}

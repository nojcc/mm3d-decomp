/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Col_Man/z_en_col_man.c.
 * `this` is `self` in C++ as in zeldaret/oot3d.
 * MM3D's: func_80AFDE00 turns the heart piece by 0x29B a frame (mm's 0x3E8, at 30 fps), also once the fish heart
 * piece is received when params is 10 (an MM3D params value), and then offers get-item 0xBA (an MM3D id past mm's
 * GI_MAX) for params 10, where mm offers GI_RECOVERY_HEART.
 * EnColMan_Update calls CollisionCheck_SetOC as FUN_002130a4.
 */
#include "game/actors/En_Col_Man/z_en_col_man.h"
#include "game/actors/En_Bom/z_en_bom.h"

extern "C" {

void func_80AFE25C(EnColMan* self, PlayState* play) {
    self->scale = BREG(55) * 0.01f + 0.05f;

    if (BREG(60) || (self->actor.world.rot.z != 0)) {
        if (self->actor.params == EN_COL_MAN_CUTSCENE_BOMB) {
            Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, self->actor.parent->world.pos.x,
                        self->actor.parent->world.pos.y, self->actor.parent->world.pos.z, 0, 0, 0,
                        CLEAR_TAG_PARAMS(CLEAR_TAG_SMALL_EXPLOSION), 1);
        } else {
            EnBom* bomb = (EnBom*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOM, self->actor.world.pos.x,
                                              self->actor.world.pos.y, self->actor.world.pos.z,
                                              BOMB_EXPLOSIVE_TYPE_BOMB, 0, 0, BOMB_TYPE_BODY, 1);

            if (bomb != NULL) {
                bomb->timer = 0;
            }
        }

        Actor_PlaySfx(&self->actor, NA_SE_IT_BOMB_EXPLOSION);
        Actor_Kill(&self->actor);
    }
}

void func_80AFDE00(EnColMan* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->actor.params == EN_COL_MAN_HEART_PIECE) {
            self->actor.params = EN_COL_MAN_RECOVERY_HEART;
            self->actor.speed = 2.0f;
            self->actor.velocity.y = 8.0f;
        } else {
            self->actor.speed = 0.0f;
        }
    }
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MARINE_RESEARCH_LAB_FISH_HEART_PIECE) || (self->actor.params == 10)) {
        self->actor.shape.rot.y += 0x29B;
    }
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actor.draw = NULL;
        self->actionFunc = EnColMan_SetHeartPieceCollectedAndKill;
    } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MARINE_RESEARCH_LAB_FISH_HEART_PIECE)) {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 40.0f, 40.0f);
    } else if (self->actor.params == 10) {
        Actor_OfferGetItem(&self->actor, play, 0xBA, 40.0f, 40.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_RECOVERY_HEART, 40.0f, 40.0f);
    }
}

void EnColMan_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnColMan* self = (EnColMan*)thisx;

    Actor_SetScale(&self->actor, self->scale);
    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 30.0f, 30.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4 |
                                UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
}

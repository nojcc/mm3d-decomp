/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gg/z_en_gg.c.
 * func_80B35250, func_80B35B44 and EnGg_Init, with func_80B35B24 and func_80B364D4 inlined. `this` is `self`. MM3D's:
 * - func_80B35250's timer is 30, and the animation is 16 until bit 0x10 of week event 91 is set (0x322220). It is
 * changed by Actor_ChangeAnimationByInfo2 and the skeleton's unk_89 is cleared both times, which EnGg_ChangeAnim does.
 * - func_80B35B44's limits are 53 and 38 (0x47D80C, 0x47D860).
 * - EnGg_Init sets unk_A94 (0x2DE7A4), unk_344.unk_4C and unk_344.unk_54 (0x2DE868), and copies the home's height
 * through a core register, so that copy is CopyF32 (CONTRIBUTING section 6). */
#include "game/actors/En_Gg/z_en_gg.h"

extern "C" {

#ifdef NON_MATCHING
static void func_80B35B24(EnGgStruct* ptr, PlayState* play) {
    ptr->unk_34 = NULL;
    ptr->unk_38 = NULL;
    ptr->unk_3C = 0;
    ptr->unk_40 = 0;
    ptr->unk_44 = 0;
}

// MM3D's: the animation by index in the table, with the skeleton's unk_89 cleared.
static void EnGg_ChangeAnim(SkelAnime* skelAnime, s32 animIndex) {
    Actor_ChangeAnimationByInfo2(skelAnime, D_00676884, animIndex);
    SkelAnime_SetUnk89(skelAnime, 0);
}

// About 19 words off: the game loads the 0 for unk_89 again after each call (0x322234, 0x322254).
void func_80B35250(EnGg* self) {
    self->unk_2E4 = 30;
    self->unk_2E2 = 0;
    self->animIndex = ENGG_ANIM_0;
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_91_10)) {
        EnGg_ChangeAnim(&self->skelAnime, ENGG_ANIM_0);
    } else {
        EnGg_ChangeAnim(&self->skelAnime, ENGG_ANIM_16);
    }
    self->actionFunc = FUN_0024383c;
}
#endif

#ifdef NON_MATCHING
// About 42 words off: two registers are the other way round, and the blocks are laid out in another order (0x47D7D8).
static void func_80B364D4(EnGgStruct* ptr, PlayState* play) {
    ptr->unk_34 = NULL;
    ptr->unk_38 = NULL;
    func_80B35B24(ptr, play);
}

void func_80B35B44(EnGgStruct* ptr, PlayState* play) {
    if (ptr->animIndex == ENGG_ANIM_14) {
        ptr->unk_40++;
        if (ptr->unk_40 > 53) {
            ptr->unk_48 = 1;
            ptr->unk_40 = 0;
        }

        if (ptr->unk_40 != 53) {
            if (ptr->unk_48 != 0) {
                ptr->unk_44 = 38;
            } else {
                ptr->unk_44 = ptr->unk_40 - 15;
                if (ptr->unk_44 < 0) {
                    ptr->unk_44 = 0;
                }
            }
        } else {
            ptr->unk_44++;
            if (ptr->unk_44 > 38) {
                ptr->unk_44 = 38;
            }
        }
    } else if ((ptr->animIndex == ENGG_ANIM_11) || (ptr->animIndex == ENGG_ANIM_12)) {
        ptr->unk_40++;
        if (ptr->unk_40 > 53) {
            ptr->unk_48 = 1;
            ptr->unk_40 = 0;
        }
    } else if (ptr->animIndex == ENGG_ANIM_13) {
        ptr->unk_48 = 0;
        ptr->unk_40++;
        if (ptr->unk_40 > 53) {
            ptr->unk_40 = 53;
        }

        if (ptr->unk_40 != 53) {
            ptr->unk_44 = ptr->unk_40 - 15;
            if (ptr->unk_44 < 0) {
                ptr->unk_44 = 0;
            }
        } else {
            ptr->unk_44++;
            if (ptr->unk_44 > 38) {
                func_80B364D4(ptr, play);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// 72 words off: the game keeps the skeleton's address in r5 (0x2DE6BC), and the stores of the flags are in another
// order.
void EnGg_Init(Actor* thisx, PlayState* play) {
    EnGg* self = (EnGg*)thisx;

    if (func_001F3D5C(ITEM_MASK_GORON) == ITEM_MASK_GORON) {
        Actor_Kill(&self->actor);
        return;
    }

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 30.0f);
    self->actor.bgCheckFlags |= 0x400;
    ZARInfo* zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)ENGG_SKEL_ANIM_IDLE, self->jointTable, self->morphTable, OBJECT_GG_LIMB_MAX);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->actor.unk_020[0] |= 8;
    self->unk_A94 = FUN_0020b054(FUN_001f1398(), play, 0x6A, 4, self->actor.id, 1);

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &D_00676840);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &D_0079A6D8, &D_00676878);

    CLEAR_WEEKEVENTREG(WEEKEVENTREG_20_04);
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_20_08);
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_20_10);
    self->actor.flags &= ~ACTOR_FLAG_REACT_TO_LENS;
    self->unk_308 = 0;
    self->unk_309 = 0;
    self->unk_304 = 0;
    self->unk_30A = 0;
    CopyF32(&self->unk_310, &self->actor.home.pos.y);
    self->csId = self->actor.csId;
    self->actor.flags |= ACTOR_FLAG_UPDATE_DURING_OCARINA;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    func_80B35B24(&self->unk_344, play);
    self->unk_344.unk_4C = &self->actor;
    self->unk_344.unk_54 = -1.0f;
    func_80B35250(self);
}
#endif
}

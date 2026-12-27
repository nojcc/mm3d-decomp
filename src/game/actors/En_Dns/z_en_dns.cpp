/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dns/z_en_dns.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_8092CCEC
 * sets unk_2D0 to 60 (mm's 40, 30 frames a second) and copies the player's and the guard's positions with CopyF32.
 * func_8092CC68 is static: MM3D inlines it. MM3D inlines func_8092CCEC into func_8092D1B8 too, and keeps an
 * out-of-line copy (0x26E0EC, the msgScriptCallback) that does not match yet: it is NON_MATCHING context here,
 * which func_8092D1B8's match needs.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnDns_Init builds the skeleton from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and
 * FUN_0046bf14, with no animation) where mm calls SkelAnime_Init, then sets up the face animations at 0x6FC,
 * makes the object's model 2 at 0x8EC (FUN_001f4fec) and sets bit 3 of the actor's unk_020[0]; it sets
 * attentionRangeType and gravity. func_8092D068 is static: MM3D inlines it.
 */
#include "game/actors/En_Dns/z_en_dns.h"

extern "C" {

static s32 func_8092CC68(PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 pad[2];
    s32 ret = false;
    s16 bgId;

    if (!Play_InCsMode(play) && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        (player->transformation != PLAYER_FORM_DEKU)) {
        bgId = player->actor.floorBgId;
        if (SurfaceType_GetSceneExitIndex(&play->colCtx, player->actor.floorPoly, bgId) != 4) {
            ret = true;
        }
    }

    return ret;
}

#ifdef NON_MATCHING
// func_8092CCEC, out of line: 12 words off. MM3D reads the player through the pool literal 0x20DC where this adds
// 0x2000 to play and loads from 0xDC. func_8092D1B8 inlines it, and matches only with it in context.
s32 func_8092CCEC(Actor* thisx, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnDns* self = (EnDns*)thisx;
    Vec3f sp3C;
    Vec3f sp30;
    s16 sp2E;

    CopyF32(&sp3C.x, &player->actor.world.pos.x);
    CopyF32(&sp3C.y, &player->actor.world.pos.y);
    CopyF32(&sp3C.z, &player->actor.world.pos.z);
    CopyF32(&sp30.x, &self->actor.world.pos.x);
    CopyF32(&sp30.y, &self->actor.world.pos.y);
    CopyF32(&sp30.z, &self->actor.world.pos.z);
    Math_Vec3f_Copy(&sp30, &self->actor.world.pos);
    Math_Vec3f_Copy(&sp3C, &player->actor.world.pos);
    self->unk_2D6 = Math_Vec3f_Yaw(&gZeroVec3f, &sp3C);
    self->unk_2D4 = Math_Vec3f_Yaw(&gZeroVec3f, &sp30);
    self->unk_2EC = Math_Vec3f_DistXZ(&sp30, &gZeroVec3f);
    sp2E = Math_Vec3f_Yaw(&gZeroVec3f, &sp3C);
    sp2E -= Math_Vec3f_Yaw(&gZeroVec3f, &sp30);
    self->unk_2D8 = (Rand_ZeroOne() * 182.0f) + 182.0f;
    self->unk_2D8 = (sp2E > 0) ? self->unk_2D8 : -self->unk_2D8;
    self->unk_2D0 = 60;
    self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
    return 1;
}
#endif

static s32 func_8092D068(EnDns* self) {
    s32 ret = false;

    if (ENDNS_GET_8000(&self->actor)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_23_20)) {
            ret = true;
        }
    } else if (ENDNS_GET_4000(&self->actor)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_09_80) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_23_20)) {
            ret = true;
        }
    } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_09_80) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_23_20)) {
        ret = true;
    }

    return ret;
}

#ifdef NON_MATCHING
// 17 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnDns_Init(Actor* thisx, PlayState* play) {
    EnDns* self = (EnDns*)thisx;
    ZARInfo* zarInfo;

    if (!func_8092D068(self)) {
        Actor_Kill(thisx);
        return;
    }

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 18.0f);
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, KINGS_CHAMBER_DEKU_GUARD_LIMB_MAX);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    FUN_001f4fec(thisx, play, &self->model, 2, 0);
    self->actor.unk_020[0] |= 8;
    self->animIndex = EN_DNS_ANIM_NONE;
    EnDns_ChangeAnim(self, EN_DNS_ANIM_WALK);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnDnsCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &sEnDnsColChkInfoInit);
    Actor_SetScale(thisx, 0.01f);
    self->actor.attentionRangeType = ATTENTION_RANGE_0;
    self->actor.gravity = -0.8f;
    self->unk_2D2 = 0;
    self->unk_2C6 = 0;
    SubS_SetOfferMode(&self->unk_2C6, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
    self->unk_2C6 |= (0x40 | 0x10);
    self->unk_2C6 |= 0x200;
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_09_80)) {
        self->unk_2FC = 1;
    } else {
        self->unk_2FC = 0;
    }
    self->actionFunc = func_8092D1B8;
    CLEAR_EVENTINF(EVENTINF_15);
    CLEAR_EVENTINF(EVENTINF_16);
}
#endif

void func_8092D1B8(EnDns* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 sp22 = self->actor.world.rot.y;

    if (ENDNS_GET_4000(&self->actor)) {
        func_8092CE38(self);
    }

    if (!ENDNS_GET_4000(&self->actor) || (self->unk_2D2 != 0)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_23_20) && !CHECK_EVENTINF(EVENTINF_15) && func_8092CC68(play)) {
            player->stateFlags1 |= PLAYER_STATE1_20;
            self->unk_2C6 |= 0x100;
            SubS_SetOfferMode(&self->unk_2C6, SUBS_OFFER_MODE_AUTO, SUBS_OFFER_MODE_MASK);
            Audio_PlaySfx(NA_SE_SY_FOUND);
            SET_EVENTINF(EVENTINF_15);
            self->msgScriptCallback = func_8092CCEC;
            EnDns_ChangeAnim(self, EN_DNS_ANIM_WALK);
            self->actionFunc = EnDns_DoNothing;
        } else if (CHECK_EVENTINF(EVENTINF_16)) {
            func_8092CCEC(&self->actor, play);
            EnDns_ChangeAnim(self, EN_DNS_ANIM_WALK);
            self->actionFunc = func_8092D330;
        }
        Math_ApproachS(&self->actor.shape.rot.y, sp22, 3, 0x2AA8);
    }
}
}

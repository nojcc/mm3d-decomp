/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * EnZos_Init. `this` is `self`; calls that take the whole actor take thisx. MM3D's: the skeleton comes from the
 * object's archive, with face animations and a model of its own (0x32BF58 to 0x32C02C); FUN_00512ba4 plays animation 8
 * where mm calls Animation_PlayLoop (0x32BFE0); bit 3 of actor.unk_020[0] and a culling distance of 3000 are set
 * (0x32C030 to 0x32C048); terminalVelocity and gravity are set before unk_2B6 (0x32C06C to 0x32C088); EnZos_ChangeAnim
 * takes two more arguments; and unk_2BC starts at 0, mm's at -1 (0x32C144). */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

void EnZos_Init(Actor* thisx, PlayState* play) {
    EnZos* self = (EnZos*)thisx;

    Actor_SetScale(thisx, 0.0115f);
    self->actionFunc = func_80BBBDE0;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 30.0f);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, EVAN_LIMB_MAX);
    FUN_00512ba4(&self->skelAnime, 8);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->model = FUN_001fd6f4(FUN_001f19e8(), ZARInfo_GetCMBByIndex(self->zarInfo, 1, 1), self->actor.unk_17C);
    self->actor.unk_020[0] |= 8;
    self->actor.cullingVolumeDistance = 3000.0f;
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnZosCylinderInit);
    self->actor.terminalVelocity = -4.0f;
    self->actor.gravity = -4.0f;
    self->unk_2B6 = 0;
    EnZos_ChangeAnim(self, EN_ZOS_ANIM_LEAN_ON_KEYBOARD, ANIMMODE_ONCE, false, -5.0f);

    switch (ENZOS_GET_F(&self->actor)) {
        case ENZOS_F_1:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
                Actor_Kill(thisx);
            }

            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_78_01)) {
                self->actionFunc = FUN_0051986c;
            } else {
                self->actionFunc = func_80BBC14C;
            }
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_LEAN_ON_KEYBOARD, ANIMMODE_ONCE, true, -5.0f);
            break;

        case ENZOS_F_2:
            self->actionFunc = func_80BBC37C;
            EnZos_ChangeAnim(self, EN_ZOS_ANIM_PLAY_RIGHT, ANIMMODE_ONCE, true, -5.0f);
            self->unk_2BC = 0;
            self->unk_2B6 |= 0x40;
            break;

        default:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
                Actor_Kill(thisx);
            }
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            break;
    }
}
}

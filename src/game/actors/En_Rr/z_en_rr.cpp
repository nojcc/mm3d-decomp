/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rr/z_en_rr.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * - func_808FA238 is static: MM3D inlines it into func_808FB680;
 * - func_808FA4F4 sets actionVar2 to 151 (mm's 100) and unk_1F0 to 165 (mm's 110, 30 frames a second), clears
 *   unk_210 first (mm's clears it after unk_1F6), scales both throw distances by 2/3 (30 frames a second), calls
 *   Inventory_DeleteEquipment with the shield value 1 as mm does, and clears ACTOR_FLAG_UPDATE_CULLING_DISABLED after
 *   the throw sound (mm's does not). */
#include "game/actors/En_Rr/z_en_rr.h"

extern "C" {

static void func_808FA238(EnRr* self, f32 arg1) {
    self->actor.speed = arg1;
    Actor_PlaySfx(&self->actor, NA_SE_EN_LIKE_WALK);
}

void func_808FA4F4(EnRr* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    u32 sp38;
    s32 sp34;
    f32 sp30;
    f32 sp2C;

    if (player->stateFlags2 & PLAYER_STATE2_80) {
        player->actor.parent = NULL;
        player->av2.actionVar2 = 151;
        self->unk_210 = 0.0f;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->unk_1F0 = 165;
        self->unk_1F6 = 2500;
        self->unk_20C = 0x800;

        if (((self->unk_1E2 == 0) && (GET_PLAYER_FORM == PLAYER_FORM_HUMAN)) &&
            (GET_CUR_EQUIP_VALUE(EQUIP_TYPE_SHIELD) == EQUIP_VALUE_SHIELD_HERO)) {
            sp34 = true;
            self->unk_1E2 = Inventory_DeleteEquipment(play, EQUIP_VALUE_SHIELD_HERO);
        } else {
            sp34 = false;
        }

        if (sp34 && (Message_GetState(&play->msgCtx) == TEXT_STATE_NONE)) {
            Message_StartTextbox(play, 0xF6, NULL);
        }

        if (self->actor.params == LIKE_LIKE_PARAM_0) {
            sp38 = 8;
        } else {
            sp38 = 16;
        }

        sp30 = self->actor.scale.x * 210.52632f * 2.0f / 3.0f;
        sp2C = self->actor.scale.x * 631.579f * 2.0f / 3.0f;

        player->actor.world.pos.x += sp30 * Math_SinS(self->actor.shape.rot.y);
        player->actor.world.pos.y += sp2C;
        player->actor.world.pos.z += sp30 * Math_CosS(self->actor.shape.rot.y);

        func_800B8D50(play, &self->actor, sp30, self->actor.shape.rot.y, sp2C, sp38);
        Actor_PlaySfx(&self->actor, NA_SE_EN_SUISEN_THROW);
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    }
}

void func_808FB680(EnRr* self, PlayState* play) {
    if (self->unk_1E6 == 0) {
        self->actionFunc = func_808FAF94;
    } else {
        Math_SmoothStepToS(&self->actor.shape.rot.y, BINANG_ROT180(self->actor.yawTowardsPlayer), 10, 0x3E8, 0);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (self->actor.speed == 0.0f) {
            func_808FA238(self, 2.0f);
        }
    }
}
}

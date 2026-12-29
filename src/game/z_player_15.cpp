/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * func_8083FCF0, with `this` renamed `self`; func_8082FA5C is static, and MM3D inlines it. The three calls (0x1E23C8,
 * 0x3E08C0 and FUN_001fc4cc's) are mm's three. MM3D's:
 * - the frame tests go through FUN_0022dd30 (0x21FBF4, 0x21FC14, 0x21FC2C), arg2's before arg4's; func_8082DC38 also
 * runs before the first frame (0x21FC08, 0x21FD0C), and PLAYER_STATE3_2000000 is not set;
 * - the sound ids are words, and the giant's mask has a sound of its own (0x21FC5C to 0x21FC64);
 * - NA_SE_IT_SWORD_SWING_HARD is set in the arm that plays it (0x21FC9C), where mm sets it before the test of unk_ADD;
 * - Player_OverrideBlureColors gets 6, mm's 4 (0x21FCE8). */
#include "global.h"

extern "C" {

static void func_8082FA5C(PlayState* play, Player* self, s32 meleeWeaponState) {
    u32 voiceSfxId;
    u32 itemSfxId;

    if (self->meleeWeaponState == PLAYER_MELEE_WEAPON_STATE_0) {
        voiceSfxId = NA_SE_VO_LI_SWORD_N;
        if (self->currentMask == PLAYER_MASK_GIANT) {
            itemSfxId = 0x10001DF; // MM3D only; the sound is not identified
        } else if (self->transformation == PLAYER_FORM_GORON) {
            itemSfxId = NA_SE_IT_GORON_PUNCH_SWING;
        } else {
            itemSfxId = NA_SE_NONE;
            if (self->meleeWeaponAnimation >= PLAYER_MWA_SPIN_ATTACK_1H) {
                voiceSfxId = NA_SE_VO_LI_SWORD_L;
            } else if (self->meleeWeaponAnimation == PLAYER_MWA_ZORA_PUNCH_KICK) {
                itemSfxId = NA_SE_IT_GORON_PUNCH_SWING;
            } else if (self->unk_ADD >= 3) {
                itemSfxId = NA_SE_IT_SWORD_SWING_HARD;
                voiceSfxId = NA_SE_VO_LI_SWORD_L;
            } else {
                itemSfxId =
                    (self->heldItemAction == PLAYER_IA_SWORD_TWO_HANDED) ? NA_SE_IT_HAMMER_SWING : NA_SE_IT_SWORD_SWING;
            }
        }

        if (itemSfxId != NA_SE_NONE) {
            func_8082E1F0(self, itemSfxId);
        }

        if (!((self->meleeWeaponAnimation >= PLAYER_MWA_FLIPSLASH_START) &&
              (self->meleeWeaponAnimation <= PLAYER_MWA_ZORA_JUMPKICK_FINISH))) {
            Player_AnimSfx_PlayVoice(self, voiceSfxId);
        }

        Player_OverrideBlureColors(play, self, 0, 6);
    }

    self->meleeWeaponState = meleeWeaponState;
}

s32 func_8083FCF0(PlayState* play, Player* self, f32 arg2, f32 arg3, f32 arg4) {
    if ((FUN_0022dd30(&self->skelAnime, arg2) >= 0.0f) && (FUN_0022dd30(&self->skelAnime, arg4) <= 0.0f)) {
        func_8082FA5C(play, self,
                      (FUN_0022dd30(&self->skelAnime, arg3) >= 0.0f) ? PLAYER_MELEE_WEAPON_STATE_1
                                                                     : PLAYER_MELEE_WEAPON_STATE_MINUS_1);
        return true;
    }
    func_8082DC38(self);
    return false;
}
}

/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_00235484 is mm's func_808400CC, with func_80840094 and what it calls inlined, and FUN_00219ba0 is like its
 * Player_PlayAnimSfx. `this` is `self`. MM3D's, in FUN_00235484: the animations play at 2/3 speed (0x235540), there is
 * no rumble, the stick breaks at body part 14 (0x235584) and sets a bit of lookFlags (0x2355C8), and the sword doesn't
 * wear with the giant's mask (0x2355F0). FUN_00219ba0 goes through four entries that hold the animation and the frame,
 * and clears each one it has played (0x219BA0).
 * FUN_00235484 also clears skelAnime.unk_89 (0x235558). */
#include "z3Dplayer.h"
#include "global.h"
#include "z_player_lib.h"

extern "C" {

#ifdef NON_MATCHING
// About 28 words off: how skelAnime.unk_3C.unk_22 is saved and put back (0x2354BC to 0x2354E0).
// 0x68E9A0: mm's D_8085D294
static s32 D_0068E9A0[] = { 0xAC, 0xAE, 0xAD, 0xAF };

static inline void func_8083FEF4(PlayState* play, Player* self) {
    Inventory_ChangeAmmo(ITEM_DEKU_STICK, -1);
    FUN_001dd0e0(play, self, ITEM_NONE);
    self->lookFlags |= 0x800;
}

static inline s32 func_8083FF30(PlayState* play, Player* self) {
    if ((self->heldItemAction == PLAYER_IA_DEKU_STICK) && (self->unk_B0C > 0.5f)) {
        if (Inventory_GetAmmo(ITEM_DEKU_STICK) != 0) {
            FUN_0023af14(play, &self->bodyPartsPos[14], BINANG_ADD(self->actor.shape.rot.y, 0x8000));
            self->unk_B0C = 0.5f;
            func_8083FEF4(play, self);
            Player_PlaySfx(self, 0x1000204);
        }
        return true;
    }

    return false;
}

static inline s32 func_8083FFEC(PlayState* play, Player* self) {
    if ((self->heldItemAction == PLAYER_IA_SWORD_RAZOR) && (self->currentMask != PLAYER_MASK_GIANT)) {
        if (gCommonData.save.swordHealth > 0) {
            gCommonData.save.swordHealth--;
            if (gCommonData.save.swordHealth <= 0) {
                Item_Give(play, ITEM_SWORD_KOKIRI);
                FUN_001dd0e0(play, self, ITEM_SWORD_KOKIRI);
                Player_PlaySfx(self, 0x1000233);
                if (Message_GetState(&play->msgCtx) == TEXT_STATE_NONE) {
                    Message_StartTextbox(play, 0xF9, NULL);
                }
            }
        }
        return true;
    }
    return false;
}

static inline void func_80840094(PlayState* play, Player* self) {
    func_8083FF30(play, self);
    func_8083FFEC(play, self);
}

void FUN_00235484(PlayState* play, Player* self) {
    if (self->actionFunc != FUN_0021ba40) {
        FUN_0020bea8(play, self);
        if ((self->transformation != PLAYER_FORM_HUMAN) && (self->transformation != PLAYER_FORM_FIERCE_DEITY)) {
            u8 savedMovementFlags = self->skelAnime.unk_3C.unk_22;

            self->skelAnime.unk_3C.unk_22 = 0;
            FUN_001d2ec8(play, self, (void*)FUN_0023ac3c, 0);
            self->skelAnime.unk_3C.unk_22 = savedMovementFlags;
        } else {
            s32 var_v1;

            FUN_001d2ec8(play, self, (void*)FUN_0023ac3c, 0);
            if (FUN_0022af58(self)) {
                var_v1 = 2;
            } else {
                var_v1 = 0;
            }
            FUN_00228fcc(&self->skelAnime, play, D_0068E9A0[Player_IsHoldingTwoHandedWeapon(self) + var_v1],
                         2.0f / 3.0f);
            self->skelAnime.unk_89 = 0;
        }
    }

    self->speedXZ = -18.0f;
    func_80840094(play, self);
}
#endif

#ifdef NON_MATCHING
// 12 words off: two registers (0x219BA4), and those of type 2's sum (0x219CA8).
typedef struct Unk219BA0 {
    /* 0x0 */ u32 sfxId;
    /* 0x4 */ struct AnimationHeader* animation;
    /* 0x8 */ f32 frame;
    /* 0xC */ s32 type;
} Unk219BA0; // size = 0x10

static void Player_AnimSfx_PlayFloor(Player* self, u32 sfxId) {
    Player_PlaySfx(self, sfxId + self->unk_11EDC);
}

static u32 Player_GetFloorSfxByAge(Player* self, u32 sfxId) {
    return sfxId + self->unk_11EDC + self->ageProperties->surfaceSfxIdOffset;
}

static void Player_AnimSfx_PlayFloorByAge(Player* self, u32 sfxId) {
    Player_PlaySfx(self, Player_GetFloorSfxByAge(self, sfxId));
}

static void Player_AnimSfx_PlayFloorJump(Player* self) {
    u32 sfxId = 0x100001E;

    if (self->currentBoots != PLAYER_BOOTS_ZORA_UNDERWATER) {
        sfxId = Player_GetFloorSfxByAge(self, 0x1000011);
        if ((self->currentMask != PLAYER_MASK_GIANT) && FUN_0020ba34(self)) {
            Player_PlaySfx(self, 0x10001CC);
        }
    }
    Player_PlaySfx(self, sfxId);
}

void FUN_00219ba0(Unk219BA0* entry, Player* player, PlayState* play) {
    s32 i;

    for (i = 0; i < 4; i++, entry++) {
        if (entry->sfxId != 0) {
            if (player->skelAnime.unk_3C.animation == entry->animation) {
                if (!FUN_0022dc64(&player->skelAnime, entry->frame, 1.0f)) {
                    continue;
                }
                switch (entry->type) {
                    case 0:
                        Player_PlaySfx(player, entry->sfxId);
                        break;
                    case 1:
                        Player_AnimSfx_PlayFloor(player, entry->sfxId);
                        if ((entry->sfxId == 0x1000051) && (player->currentMask != PLAYER_MASK_GIANT) &&
                            FUN_0020ba34(player)) {
                            Player_PlaySfx(player, 0x10001CE);
                        }
                        break;
                    case 2:
                        Player_AnimSfx_PlayFloorByAge(player, entry->sfxId);
                        break;
                    case 3:
                        Player_AnimSfx_PlayVoice(player, entry->sfxId);
                        break;
                    case 4:
                        FUN_0021fad8(player, play);
                        break;
                    case 5:
                        FUN_00235048(player, 6.0f, play);
                        break;
                    case 6:
                        Player_AnimSfx_PlayFloorJump(player);
                        break;
                    case 7:
                        FUN_00235048(player, 0.0f, play);
                        break;
                    case 8:
                        FUN_0020347c(&player->actor.world.pos, player->ageProperties->surfaceSfxIdOffset + 0x100000B,
                                     FUN_0020ba34(player), 0.0f);
                        break;
                    case 9:
                        Player_PlaySfx(player, entry->sfxId + player->ageProperties->surfaceSfxIdOffset);
                        break;
                }
            }
            entry->sfxId = 0;
        }
    }
}
#endif
}

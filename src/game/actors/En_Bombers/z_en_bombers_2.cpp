/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers/z_en_bombers.c.
 * EnBombers_SetupSitting, FUN_0030bdb8 (mm's EnBombers_SetupNpcBehavior) and EnBombers_Init, which inlines both.
 * MM3D's: the sit animation is EnBombers_ChangeAnim of index 6 at 1. The X target is cleared and
 * the mass is MASS_IMMOVABLE.
 * FUN_0030bdb8 has the cylinder's size in floats and also sets npcState to 4. EnBombers_Init reads the archive's data
 * file 0 (0x3F6D44) and, unless the save has the Bomber's bit, picks one of its entries (0x3F6E24 to 0x3F6EB4). */
#include "game/actors/En_Bombers/z_en_bombers.h"
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

void EnBombers_SetupSitting(EnBombers* self) {
    if (self->animIndex != ENBOMBERS_ANIM_SIT) {
        EnBombers_ChangeAnim(self, ENBOMBERS_ANIM_SIT, 1.0f);
    }
    self->actor.textId = 0x72D;
    self->headRotTargetZ = 0x1F40;
    self->headRotTargetX = 0;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->action = 2;
    self->actionFunc = EnBombers_Sitting;
}

void FUN_0030bdb8(EnBombers* self) {
    self->collider.dim.radius = 10.0f;
    self->collider.dim.height = 30.0f;
    self->npcState = 4;
    self->action = 0;
    self->actionFunc = FUN_0056de74;
}

#ifdef NON_MATCHING
// About 48 words off: the registers of the actor and of the archive's data (0x3F6D44), and of the free entry's loop
// (0x3F6E78).
extern ColliderCylinderInit D_0067180C;

void EnBombers_Init(Actor* thisx, PlayState* play) {
    EnBombers* self = (EnBombers*)thisx;

    self->actor.colChkInfo.mass = 150;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 19.0f);
    self->actor.gravity = -1.0f;
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)ENBOMBERS_SKEL_ANIM_IDLE, self->jointTable, self->morphTable,
                 OBJECT_CS_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, 1, -1);

    EnBombersData* data = (EnBombersData*)FUN_0060a720(self->zarInfo, 0);
    self->unk_B7C = data->count;
    self->unk_970 = data->entries;

    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &D_0067180C);
    self->actor.attentionRangeType = ATTENTION_RANGE_0;
    Actor_SetScale(&self->actor, 0.01f);

    self->type = ENBOMBERS_GET_TYPE(&self->actor);
    self->number = ENBOMBERS_GET_NUMBER(&self->actor);

    if (self->type == ENBOMBERS_TYPE_NPC) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_73_10) || CHECK_WEEKEVENTREG(WEEKEVENTREG_85_02)) {
            Actor_Kill(&self->actor);
            return;
        }

        self->number++;
        FUN_0030bdb8(self);

        EnBombersUnk970* entry = NULL;

        s16 shift = (self->number - 1) * 2;

        if (!(gCommonData.save.unk_138C[0] & (2 << shift))) {
            EnBombersUnk970* entries[16];
            u8 num = FUN_004f950c(self, play, entries, ARRAY_COUNT(entries));

            if (num != 0) {
                s32 i;

                entry = entries[Rand_S16Offset(0, num - 1)];
                u8 id = entry->unk_0;

                for (i = 0; i < ARRAY_COUNT(play->unk_10FEF); i++) {
                    if (play->unk_10FEF[i] == 0xFF) {
                        play->unk_10FEF[i] = id;
                        break;
                    }
                }
            }
        }
        self->unk_974 = entry;
    } else if ((CHECK_WEEKEVENTREG(WEEKEVENTREG_73_10) || CHECK_WEEKEVENTREG(WEEKEVENTREG_85_02)) &&
               (((self->number == ENBOMBERS_NO_1) && CHECK_WEEKEVENTREG(WEEKEVENTREG_76_01)) ||
                ((self->number == ENBOMBERS_NO_2) && CHECK_WEEKEVENTREG(WEEKEVENTREG_76_02)) ||
                ((self->number == ENBOMBERS_NO_3) && CHECK_WEEKEVENTREG(WEEKEVENTREG_76_04)) ||
                ((self->number == ENBOMBERS_NO_4) && CHECK_WEEKEVENTREG(WEEKEVENTREG_76_08)) ||
                ((self->number == ENBOMBERS_NO_5) && CHECK_WEEKEVENTREG(WEEKEVENTREG_76_10)))) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_75_40)) {
            if (self->number == ENBOMBERS_NO_1) {
                EnBomBowlMan* bomBowlMan = (EnBomBowlMan*)Actor_Spawn(
                    &play->actorCtx, play, ACTOR_EN_BOM_BOWL_MAN, self->actor.world.pos.x, self->actor.world.pos.y,
                    self->actor.world.pos.z, 0, self->actor.world.rot.y, 0, 0, 1);

                if (bomBowlMan != NULL) {
                    s32 csId = self->actor.csId;
                    s32 i = 0;

                    // clang-format off
                    while (csId != CS_ID_NONE) { bomBowlMan->csIdList[i] = csId; csId = CutsceneManager_GetAdditionalCsId(csId); i++; }
                    // clang-format on

                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_01);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_02);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_04);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_08);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_10);
                }
            }
            Actor_Kill(&self->actor);
            return;
        }

        EnBombers_SetupSitting(self);
    } else {
        Actor_Kill(&self->actor);
    }
}
#endif
}

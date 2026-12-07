/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * `this` is `self` in C++ as in zeldaret/oot3d; MM3D's CutsceneManager_Queue takes a second argument. func_80BAD130
 * closes the message window with FUN_001d17fc and sets unk3F6 to 30 (mm's 20). In func_80BADA9C and its inlined
 * func_80BAA9B4, mm's curFrame == endFrame tests are FUN_0022dc60(skel, endFrame, 2/3) with endFrame an s32 from
 * FUN_00240c08, and the animation changes call the second copy of Actor_ChangeAnimationByInfo. EnSuttari_Init clears
 * the attention flag through its Actor parameter (thisx->flags; mm's this->actor.flags) and sets gravity before
 * actionFunc (mm sets actionFunc first); EnSuttari_GetPaths is static (MM3D inlines it), and the three statics are
 * placed at their addresses (symbols/data.csv), sColChkInfoInit2 before sDamageTable as in mm. */
#include "game/actors/En_Suttari/z_en_suttari.h"
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

#ifdef NON_MATCHING
// 47 words off, from the second switch's layout: MM3D folds case 0x1450's store and case 0x145A into conditional
// instructions and shares case 0x1451's first branch with case 0x145A; without the default cases it is the same.
void func_80BAAB78(EnSuttari* self, PlayState* play) {
    if (self->flags1 & 4) {
        switch (self->textId) {
            case 0:
                self->flags1 |= 0x20;
                self->csIdIndex = 0;
                self->textId = 0x29E5;
                break;

            case 0x29E5:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 1;
                self->textId = 0x29E6;
                break;

            case 0x29E6:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 0;
                self->textId = 0x29E7;
                break;

            case 0x29E7:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 1;
                self->textId = 0x29E8;
                break;

            case 0x29E8:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 0;
                self->textId = 0x29E9;
                break;

            case 0x29E9:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 1;
                self->textId = 0x29EA;
                break;

            case 0x29EA:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 0;
                self->textId = 0x29EB;
                break;

            case 0x29EB:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 1;
                self->textId = 0x29EC;
                break;

            case 0x29EC:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->csIdIndex = 0;
                self->textId = 0x29ED;
                break;

            case 0x29ED:
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                self->flags1 |= 0x400;
                self->csIdIndex = 1;
                self->textId = 0x29EE;
                break;

            default:
                break;
        }
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        self->actionFunc = func_80BADD0C;
    } else if (self->flags1 & 1) {
        switch (self->textId) {
            case 0:
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_81_01)) {
                    self->textId = 0x1455;
                    ((EnElf*)GET_PLAYER(play)->tatlActor)->unk_264 |= 8;
                    self->flags2 |= 1;
                } else {
                    self->textId = 0x1450;
                }
                break;

            case 0x1450:
                self->textId = 0x1451;
                break;

            case 0x1451:
                if (self->flags1 & 0x800) {
                    self->flags1 &= ~0x800;
                    self->textId = 0x1453;
                } else {
                    self->flags1 |= 0x400;
                    self->textId = 0x1452;
                    SET_WEEKEVENTREG(WEEKEVENTREG_81_01);
                }
                break;

            case 0x1453:
                self->flags1 |= 0x400;
                SET_WEEKEVENTREG(WEEKEVENTREG_81_01);
                ((EnElf*)GET_PLAYER(play)->tatlActor)->unk_264 |= 8;
                self->flags2 |= 1;
                self->textId = 0x1454;
                break;

            case 0x1455:
                self->textId = 0x1456;
                break;

            case 0x1456:
                self->textId = 0x1457;
                break;

            case 0x1457:
                self->textId = 0x1458;
                break;

            case 0x1458:
                self->textId = 0x1459;
                break;

            case 0x1459:
                self->textId = 0x145A;
                break;

            case 0x145A:
                self->flags1 |= 0x400;
                self->textId = 0x145B;
                break;

            default:
                break;
        }
    }
    Message_StartTextbox(play, self->textId, &self->actor);
}
#endif
#ifdef NON_MATCHING
// 23 words off: the game copies unk_B24 into world.pos a float at a time through core registers (ldr/str),
// which this compiler does not do (CONTRIBUTING, the core-copy gap).
void func_80BACD2C(EnSuttari* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->unk3F2 = self->headRot.y;
    if ((player->transformation == PLAYER_FORM_HUMAN) || (player->transformation == PLAYER_FORM_DEKU)) {
        self->actionFunc = func_80BACA14;
    }
    if ((self->actor.playerHeightRel < 60.0f) && (self->actor.xzDistToPlayer < 500.0f)) {
        self->actionFunc = func_80BACBB0;
        Math_ApproachF(&self->actor.speed, 5.0f * 2 / 3, 0.2f, 0.1f);
    } else {
        Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 4, 0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
    }
    self->unk_B30 = true;
    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->actor.world.pos = self->unk_B24;
        self->actionFunc = func_80BACE4C;
    }
}
#endif

void func_80BAD130(EnSuttari* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_EVENT) || (talkState == TEXT_STATE_DONE)) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        if (self->flags1 & 8) {
            self->actionFunc = func_80BAD004;
        } else if (self->flags1 & 4) {
            self->actionFunc = func_80BAD7F8;
        } else if (self->flags1 & 2) {
            self->actionFunc = func_80BAD5F8;
        } else if (self->flags1 & 1) {
            self->unk3F6 = 30;
            self->actionFunc = func_80BADF3C;
        }
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
}

static void func_80BAA9B4(EnSuttari* self) {
    s32 endFrame = FUN_00240c08(&self->skelAnime, sEnSuttariAnimationInfo[self->animIndex].animation);

    switch (self->textId) {
        case 0x1454:
        case 0x1455:
        case 0x1456:
        case 0x1457:
        case 0x1458:
        case 0x1459:
        case 0x145A:
        case 0x145B:
            if ((self->animIndex != SUTTARI_ANIM_8) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
                self->animIndex = SUTTARI_ANIM_8;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSuttariAnimationInfo, self->animIndex);
            }
            break;

        default:
            if ((self->animIndex != SUTTARI_ANIM_1) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
                self->animIndex = SUTTARI_ANIM_1;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSuttariAnimationInfo, self->animIndex);
            }
            break;
    }
}

void func_80BADA9C(EnSuttari* self, PlayState* play) {
    u8 talkstate = Message_GetState(&play->msgCtx);
    s32 endFrame = FUN_00240c08(&self->skelAnime, sEnSuttariAnimationInfo[self->animIndex].animation);

    if (self->flags1 & 1) {
        self->unk3F2 = self->headRot.y;
        func_80BAA9B4(self);
    } else if ((self->animIndex == SUTTARI_ANIM_7) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        self->animIndex = SUTTARI_ANIM_1;
        Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSuttariAnimationInfo, self->animIndex);
    }
    if (talkstate == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            if (self->flags1 & 0x400) {
                if (self->textId == 0x29EE) {
                    CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
                }
                self->flags1 &= ~0x400;
                if (self->flags2 & 1) {
                    ((EnElf*)GET_PLAYER(play)->tatlActor)->unk_264 |= 0x10;
                    self->flags2 &= ~1;
                }
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->textId = 0;
                if (self->flags1 & 1) {
                    self->actionFunc = func_80BACA14;
                } else {
                    self->actionFunc = func_80BAD7F8;
                }
                return;
            }
            func_80BAAB78(self, play);
        }
    } else if ((talkstate == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        switch (Message_GetChoiceIndex()) {
            case 0:
                Audio_PlaySfx_MessageDecide();
                self->flags1 |= 0x800;
                func_80BAAB78(self, play);
                break;

            case 1:
                Audio_PlaySfx_MessageCancel();
                func_80BAAB78(self, play);
                break;

            default:
                break;
        }
    }
    if (!(self->flags1 & 4)) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
}

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK1,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 18, 64, 0, { 0, 0, 0 } },
};

static CollisionCheckInfoInit2 sColChkInfoInit2 = {
    0, 18, 64, 0, MASS_IMMOVABLE,
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(1, 0x0),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(1, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0xE),
    /* Zora boomerang */ DMG_ENTRY(1, 0xE),
    /* Normal arrow   */ DMG_ENTRY(1, 0xE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(1, 0x0),
    /* Hookshot       */ DMG_ENTRY(1, 0xE),
    /* Goron punch    */ DMG_ENTRY(1, 0xF),
    /* Sword          */ DMG_ENTRY(1, 0xF),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(1, 0xE),
    /* Ice arrow      */ DMG_ENTRY(1, 0xE),
    /* Light arrow    */ DMG_ENTRY(1, 0xE),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(1, 0x0),
    /* Zora barrier   */ DMG_ENTRY(1, 0x0),
    /* Normal shield  */ DMG_ENTRY(1, 0x0),
    /* Light ray      */ DMG_ENTRY(1, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0x0),
    /* Zora punch     */ DMG_ENTRY(1, 0xF),
    /* Spin attack    */ DMG_ENTRY(1, 0xF),
    /* Sword beam     */ DMG_ENTRY(1, 0xE),
    /* Normal Roll    */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(1, 0x0),
    /* Unblockable    */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(1, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0xE),
};

static void EnSuttari_GetPaths(EnSuttari* self, PlayState* play) {
    self->paths[0] = FUN_00333eb4(play, ENSUTTARI_GET_PATH_INDEX(&self->actor), ENSUTTARI_PATH_INDEX_NONE);
    //! @bug: the additional path shouldn't use `ENSUTTARI_PATH_INDEX_NONE`, but `ADDITIONAL_PATH_INDEX_NONE`
    self->paths[1] = FUN_00333eb4(play, self->paths[0]->additionalPathIndex, ENSUTTARI_PATH_INDEX_NONE);
}

void EnSuttari_Init(Actor* thisx, PlayState* play) {
    EnSuttari* self = (EnSuttari*)thisx;
    s32 pad;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_SAKON_DEAD)) {
        Actor_Kill(&self->actor);
        return;
    }
    Collider_InitCylinder(play, &self->collider);
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit2);
    thisx->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    EnSuttari_GetPaths(self, play);
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.gravity = -4.0f;
    self->actionFunc = func_80BAC6E8;
}
}

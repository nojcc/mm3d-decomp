/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * `this` is `self` in C++ as in zeldaret/oot3d; MM3D's CutsceneManager_Queue takes a second argument. func_80BAD130
 * closes the message window with FUN_001d17fc and sets unk3F6 to 30 (mm's 20). */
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
}

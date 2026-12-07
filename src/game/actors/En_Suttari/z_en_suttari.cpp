/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * `this` is `self` in C++ as in zeldaret/oot3d; MM3D's CutsceneManager_Queue takes a second argument. */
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
}

/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Osn/z_en_osn.c.
 * `this` is `self`.
 * FUN_002679d4 (0x2679D4) is mm's EnOsn_Talk, with EnOsn_HandleConversation and EnOsn_GetMaskText inlined. MM3D's: the
 * message is closed by FUN_001d17fc on the message window (0x267A34), where mm sets msgCtx.msgMode and
 * msgCtx.stateTimer. */
#include "global.h"
#include "game/actors/En_Osn/z_en_osn.h"

extern "C" {

static s32 EnOsn_GetMaskText(PlayState* play) {
    switch (Player_GetMask(play)) {
        case PLAYER_MASK_GREAT_FAIRY:
            return 0x1FD6;

        case PLAYER_MASK_GIBDO:
            return 0x1FD8;

        case PLAYER_MASK_TRUTH:
            return 0x1FDA;

        case PLAYER_MASK_GIANT:
            return 0x1FDC;

        case PLAYER_MASK_KAFEIS_MASK:
            return 0x1FDE;

        case PLAYER_MASK_DON_GERO:
            return 0x1FE0;

        case PLAYER_MASK_BLAST:
            return 0x1FE2;

        case PLAYER_MASK_COUPLE:
            return 0x1FE4;

        case PLAYER_MASK_SCENTS:
            return 0x1FE6;

        case PLAYER_MASK_KAMARO:
            return 0x1FE8;

        case PLAYER_MASK_STONE:
            return 0x1FEA;

        case PLAYER_MASK_POSTMAN:
            return 0x1FEC;

        case PLAYER_MASK_BUNNY:
            return 0x1FEE;

        case PLAYER_MASK_CAPTAIN:
            return 0x1FF0;

        case PLAYER_MASK_BREMEN:
            return 0x1FF2;

        case PLAYER_MASK_CIRCUS_LEADER:
            return 0x1FF4;

        case PLAYER_MASK_KEATON:
            return 0x1FF6;

        case PLAYER_MASK_GARO:
            return 0x1FF8;

        case PLAYER_MASK_ALL_NIGHT:
            return 0x1FFA;

        case PLAYER_MASK_ROMANI:
            return 0x1FFC;

        default:
            return 0;
    }
}

static void EnOsn_HandleConversation(EnOsn* self, PlayState* play) {
    switch (self->textId) {
        case 0x1FC8:
            self->textId = 0x1FC9;
            break;

        case 0x1FC9:
            self->textId = 0x1FCA;
            break;

        case 0x1FCA:
            if ((gCommonData.save.day == 3) && (CURRENT_TIME >= CLOCK_TIME(5, 0)) &&
                (CURRENT_TIME < CLOCK_TIME(6, 0))) {
                self->textId = 0x2007;
            } else {
                self->textId = 0x1FCB;
            }
            break;

        case 0x1FCB:
        case 0x2007:
            self->textId = 0x1FCC;
            self->stateFlags |= OSN_STATE_END_CONVERSATION;
            break;

        case 0x1FCE:
        case 0x1FD0:
            self->textId = 0x1FCF;
            break;

        case 0x1FCF:
            self->textId = 0x1FCA;
            break;

        case 0x1FD1:
        case 0x1FD2:
            self->textId = EnOsn_GetMaskText(play);
            break;

        case 0x1FD6:
            self->textId = 0x1FD7;
            break;

        case 0x1FD8:
            self->textId = 0x1FD9;
            break;

        case 0x1FDA:
            self->textId = 0x1FDB;
            break;

        case 0x1FDC:
            self->textId = 0x1FDD;
            break;

        case 0x1FDE:
            self->textId = 0x1FDF;
            break;

        case 0x1FE0:
            self->textId = 0x1FE1;
            break;

        case 0x1FE2:
            self->textId = 0x1FE3;
            break;

        case 0x1FE4:
            self->textId = 0x1FE5;
            break;

        case 0x1FE6:
            self->textId = 0x1FE7;
            break;

        case 0x1FE8:
            self->textId = 0x1FE9;
            break;

        case 0x1FEA:
            self->textId = 0x1FEB;
            break;

        case 0x1FEC:
            self->textId = 0x1FED;
            break;

        case 0x1FEE:
            self->textId = 0x1FEF;
            break;

        case 0x1FF0:
            self->textId = 0x1FF1;
            break;

        case 0x1FF2:
            self->textId = 0x1FF3;
            break;

        case 0x1FF4:
            self->textId = 0x1FF5;
            break;

        case 0x1FF6:
            self->textId = 0x1FF7;
            break;

        case 0x1FF8:
            self->textId = 0x1FF9;
            break;

        case 0x1FFA:
            self->textId = 0x1FFB;
            break;

        case 0x1FFC:
            self->textId = 0x1FFD;
            break;

        case 0x1FD7:
        case 0x1FDB:
        case 0x1FDD:
        case 0x1FDF:
        case 0x1FE1:
        case 0x1FE7:
        case 0x1FF1:
        case 0x1FF3:
        case 0x1FF7:
        case 0x1FF9:
        case 0x1FFB:
            self->textId = 0x1FD3;
            break;

        case 0x1FD9:
        case 0x1FE3:
        case 0x1FE9:
        case 0x1FEB:
        case 0x1FED:
        case 0x1FEF:
        case 0x1FF5:
        case 0x1FFD:
            self->textId = 0x1FD4;
            break;

        case 0x1FE5:
            self->textId = 0x1FFE;
            break;

        case 0x1FD3:
        case 0x1FD4:
        case 0x1FFE:
            self->textId = 0x1FD5;
            self->stateFlags |= OSN_STATE_END_CONVERSATION;
            break;
    }

    Message_StartTextbox(play, self->textId, &self->actor);
}

// 0x2679D4
void FUN_002679d4(EnOsn* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_DONE) || (talkState == TEXT_STATE_EVENT)) && Message_ShouldAdvance(play)) {
        if (self->stateFlags & OSN_STATE_END_CONVERSATION) {
            self->stateFlags &= ~OSN_STATE_END_CONVERSATION;
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->actionFunc = FUN_00267e88;
        } else {
            EnOsn_HandleConversation(self, play);
        }
    }
}
}

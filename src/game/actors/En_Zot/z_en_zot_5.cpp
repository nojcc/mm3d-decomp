/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * func_80B97A44 in its own unit: z_en_zot.cpp has statics, and defining it there can outline one.
 * MM3D's: mm's play->msgCtx.currentTextId is Message_GetCurrentTextId() (include/z3Dmessage.h);
 * mm's unk_2F2 is unk_D84. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

void func_80B97A44(EnZot* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x1279:
            case 0x127C:
            case 0x127F:
            case 0x1282:
            case 0x1285:
            case 0x1288:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            case 0x127D:
            case 0x127E:
            case 0x1283:
            case 0x1284:
            case 0x1289:
            case 0x128A:
                Message_CloseTextbox(play);
                if (!(self->unk_D84 & 2)) {
                    self->unk_D84 |= 2;
                    self->actionFunc = func_80B979DC;
                    EnZot_ChangeAnim(self, ENZOT_ANIM_1, ANIMMODE_LOOP);
                } else {
                    self->actionFunc = func_80B97B5C;
                }
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B97B5C;
                break;
        }
    }
}
}

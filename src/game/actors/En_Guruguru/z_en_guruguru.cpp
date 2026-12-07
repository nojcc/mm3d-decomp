/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Guruguru/z_en_guruguru.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: after setting
 * actor.textId, func_80BC7440 keeps the text index and id in two fields of MM3D's own (unk_AAE and unk_AAC). textIDs is
 * placed at its address (symbols/data.csv). */
#include "game/actors/En_Guruguru/z_en_guruguru.h"

extern "C" {

static u16 textIDs[] = { 0x292A, 0x292B, 0x292C, 0x292D, 0x292E, 0x292F, 0x2930, 0x2931,
                         0x2932, 0x2933, 0x2934, 0x2935, 0x2936, 0x294D, 0x294E };

void func_80BC7440(EnGuruguru* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->textIdIndex++;
        self->actor.textId = textIDs[self->textIdIndex];
        self->unk_AAE = self->textIdIndex;
        self->unk_AAC = self->actor.textId;
        Audio_MuteSeqPlayerBgmSub(true);
        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);
        self->unk268 = 0;
        SET_WEEKEVENTREG(WEEKEVENTREG_38_40);
        self->actionFunc = func_80BC7520;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_BREMEN, 300.0f, 300.0f);
    }
}
}

/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Clear_Tag/z_en_clear_tag.c: EnClearTag_Destroy, named by the destroy slot of the
 * actor's profile (0x672134). `this` is `self`. mm's is empty; MM3D's frees the six entries of +0x2F68, +0x2F38 and
 * +0x2F50 (two removed calls, 0x455CAC and 0x455CB8), then the model at +0x2F80. */
#include "game/actors/En_Clear_Tag/z_en_clear_tag.h"

extern "C" {

void EnClearTag_Destroy(Actor* thisx, PlayState* play) {
    EnClearTag* self = (EnClearTag*)thisx;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (self->unk_2F68[i] != NULL) {
            FUN_001b6574(FUN_001df8b8(), self->unk_2F68[i]);
            self->unk_2F68[i] = NULL;
        }
        if (self->unk_2F38[i] != NULL) {
            FUN_001c449c(self->unk_2F38[i]);
            FUN_001c4514(self->unk_2F38[i]);
            FUN_001dace8(D_0072F7F0, self->unk_2F38[i]);
            self->unk_2F38[i] = NULL;
        }
        if (self->unk_2F50[i] != NULL) {
            RemovedCall(self->unk_2F50[i]);
            RemovedCall(self->unk_2F50[i]);
            FUN_001dace8(D_0072F7F0, self->unk_2F50[i]);
            self->unk_2F50[i] = NULL;
        }
    }
    FUN_001ee4b4(FUN_001f19e8(), self->unk_2F80);
    self->unk_2F80 = NULL;
}
}

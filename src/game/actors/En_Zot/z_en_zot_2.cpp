/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * func_80B96D4C in its own unit: z_en_zot.cpp calls it, and defining it there would inline it. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

void func_80B96D4C(EnZot* self) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->unk_2D8); i++) {
        if ((self->unk_2D8[i] != NULL) && (self->unk_2D8[i]->update == NULL)) {
            self->unk_2D8[i] = NULL;
        }
    }
}
}

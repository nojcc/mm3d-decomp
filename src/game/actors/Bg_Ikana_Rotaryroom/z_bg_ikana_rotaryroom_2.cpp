/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.c.
 * func_80B818B4, mm's body, in its own unit: func_80B81DC8 calls it. */
#include "game/actors/Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.h"

extern "C" {

void func_80B818B4(BgIkanaRotaryroom* self) {
    self->unk_200 = func_80B818C8;
}
}

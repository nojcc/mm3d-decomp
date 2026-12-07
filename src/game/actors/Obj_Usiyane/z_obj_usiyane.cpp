/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Usiyane/z_obj_usiyane.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame count:
 * func_80C081C8 lets the pieces fall for 105 frames (mm's 70). */
#include "game/actors/Obj_Usiyane/z_obj_usiyane.h"

extern "C" {

void func_80C081C8(ObjUsiyane* self, PlayState* play) {
    s32 i;
    s32 j;

    self->unk_744 |= 1;

    if (self->unk_740 <= 105) {
        for (i = 0; i < ARRAY_COUNT(self->unk_168[0]); i++) {
            for (j = 0; j < ARRAY_COUNT(self->unk_168); j++) {
                self->unk_168[j][i].unk_0C.y += -0.8f;

                self->unk_168[j][i].unk_00.x += self->unk_168[j][i].unk_0C.x;
                self->unk_168[j][i].unk_00.y += self->unk_168[j][i].unk_0C.y;
                self->unk_168[j][i].unk_00.z += self->unk_168[j][i].unk_0C.z;

                self->unk_168[j][i].unk_18.x += self->unk_168[j][i].unk_1E.x;
                self->unk_168[j][i].unk_18.y += self->unk_168[j][i].unk_1E.y;
                self->unk_168[j][i].unk_18.z += self->unk_168[j][i].unk_1E.z;
            }
        }

    } else if (self->unk_740 >= 105) {
        Actor_Kill(&self->dyna.actor);
    }
    self->unk_740++;
}
}

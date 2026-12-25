/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_player_actor/z_player.c: Player_CanSpinAttack, apart from its callers, which armcc would
 * inline it into. MM3D's differences: six angles are kept, and they are read oldest first, from the one after
 * controlStickDataIndex. */
#include "global.h"

extern "C" {

s32 Player_CanSpinAttack(Player* self) {
    s8 sp3C[ARRAY_COUNT(self->controlStickSpinAngles)];
    s8* iter;
    s8 temp1;
    s8 temp2;
    s32 i;

    if (self->heldItemAction == PLAYER_IA_DEKU_STICK) {
        return false;
    }

    iter = &sp3C[0];
    for (i = 0; i < ARRAY_COUNT(self->controlStickSpinAngles); i++, iter++) {
        if ((*iter = self->controlStickSpinAngles[(self->controlStickDataIndex + i + 1u) %
                                                  ARRAY_COUNT(self->controlStickSpinAngles)]) < 0) {
            return false;
        }
        *iter *= 2;
    }

    temp1 = sp3C[0] - sp3C[1];
    if (ABS_ALT(temp1) < 10) {
        return false;
    }

    iter = &sp3C[1];
    for (i = 1; i < (ARRAY_COUNT(self->controlStickSpinAngles) - 1); i++, iter++) {
        temp2 = *iter - *(iter + 1);
        if ((ABS_ALT(temp2) < 10) || (temp2 * temp1 < 0)) {
            return false;
        }
    }

    return true;
}
}

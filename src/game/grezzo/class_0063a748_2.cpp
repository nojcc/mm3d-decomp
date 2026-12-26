/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A748 (include/grezzo/class_0063a748.h): its slot 11, in a unit of its own because armcc
 * inlines FUN_005be7ec into it where the game calls it. No zeldaret counterpart. */
#include "grezzo/class_0063a748.h"

int Unk63A748::vfunc_2C(UiScreenContext* context) {
    FUN_005be7ec(context, 1.0f / 30.0f);
    return !unk_30->playing;
}

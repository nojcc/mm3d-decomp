/* armcc 5.04 b82 matched TU. */
/* Slot 8 of the class at vtable 0x63A748 (include/grezzo/class_0063a748.h), in a file of its own: the game calls
 * FUN_005be7ec (0x5BE7EC) at its end, which armcc inlines where it can see it. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a748.h"

#ifdef NON_MATCHING
// 9 words off. It matches with the icon read through a getter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void Unk63A748::Update(UiScreenContext* context) {
    if (!unk_10C) {
        if (!unk_116 && !unk_30->playing) {
            PlayState* play = context->owner->gameState;

            if (play != NULL && play->unk_13D == 4 && FUN_001758a4(&play->objectCtx)) {
                FUN_006069f4(MessageMgr_Get()->window, 0);
                unk_116++;
            }
        }
    } else {
        if (--countTimer == 0) {
            countTimer = countPeriod;
            for (u32 i = 0; i < 20; i++) {
                ItemIcon* icon = buttons[i]->icon;

                if (FUN_006122f8(icon)) {
                    s32 count = ItemIcon_GetCount(icon);

                    if (count > 0) {
                        count--;
                    }
                    ItemIcon_SetCount(icon, count);

                    s32 color = FUN_0014fb38(count, 0x7FFFFFFF);

                    if (FUN_006122e0(icon) != color) {
                        ItemIcon_SetCountColor(icon, (u8)color);
                    }
                }
            }
        }
        if (--valueTimer == 0) {
            valueTimer = valuePeriod;

            s16 newValue = value - valueStep;

            if (newValue < 0) {
                newValue = 0;
            }
            FUN_005be884(newValue);
        }
    }
    FUN_005be7ec(context, 1.0f / 30.0f);
}
#endif

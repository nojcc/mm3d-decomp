/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_001bd918 (0x1BD918): whether a hint's condition holds: a week event, an item, one of the hint movies' flags, the
 * magic, the double defense, a quest item or a scene's flag. FUN_00169074 and Inventory_HasItemInBottle are inlined
 * (static here, as both are placed). The movies' flags are indexed by a second read of the index (0x1BDA60). Written
 * from the game's code. */
#include <new>
#include "global.h"
#include "grezzo/class_0063c7e4.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 61 words off.
// FUN_00169074, inlined here.
static inline Unk63C7E4* Unk63C7E4_Get(void) {
    if (D_00656764 == NULL) {
        D_00656764 = new (FUN_001df978(D_0072F7F0, sizeof(Unk63C7E4), LOC_HintMovieManager_cpp_55)) Unk63C7E4();
    }
    return D_00656764;
}

// Inventory_HasItemInBottle (0x1E7858, src/game/z_parameter.cpp), inlined here.
static inline s32 HasItemInBottle(u8 item) {
    s32 slot;

    for (slot = BOTTLE_SLOTS_FIRST; slot < INVENTORY_SLOTS; slot++) {
        if (Inventory_GetSlotItem(slot) == item) {
            return true;
        }
    }
    return false;
}

// An entry's condition: type picks what is tested, index and bit where.
typedef struct Unk1BD918Cond {
    /* 0x0 */ u16 type;
    /* 0x2 */ u8 index;
    /* 0x3 */ u8 bit;
} Unk1BD918Cond; // size = 0x4

bool FUN_001bd918(const Unk1BD918Cond* cond) {
    u8 index = cond->index;
    u16 flag = PACK_WEEKEVENTREG_FLAG(index, 1 << cond->bit);

    switch (cond->type) {
        case 1000:
            return CHECK_WEEKEVENTREG(flag);

        case 1001:
            if (gItemSlots[index] == BOTTLE_SLOTS_FIRST) {
                return HasItemInBottle(index);
            }
            return func_001F3D5C(index) == index;

        case 1002:
            return (Unk63C7E4_Get()->flags[cond->index] & (1 << cond->bit)) != 0;

        case 1003:
            return gCommonData.save.magicAcquired;

        case 1004:
            return gCommonData.save.doubleMagicAcquired;

        case 1005:
            return gCommonData.save.doubleDefense;

        case 1006:
            return CHECK_QUEST_ITEM(index);

        default:
            return ((u32*)&gCommonData.save.permanentSceneFlags[cond->type])[index] & (1 << cond->bit);
    }
}
#endif
}

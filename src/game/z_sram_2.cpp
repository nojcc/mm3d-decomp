/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_sram_NES.c: Sram_ActivateOwl (0x348238), unchanged. Its own unit: Sram_IncrementDay (z_sram.cpp) is far
 * from it in the game. owlWarpId and owlActivationFlags are SaveData's (mm's saveInfo.playerData). */
#include "global.h"

#define OWL_WARP_NONE 0xFF
#define SET_OWL_STATUE_ACTIVATED(owlWarpId) (gCommonData.save.owlActivationFlags |= (u16)gBitFlags[owlWarpId])

extern "C" void Sram_ActivateOwl(u8 owlWarpId) {
    SET_OWL_STATUE_ACTIVATED(owlWarpId);

    if (gCommonData.save.owlWarpId == OWL_WARP_NONE) {
        gCommonData.save.owlWarpId = owlWarpId;
    }
}

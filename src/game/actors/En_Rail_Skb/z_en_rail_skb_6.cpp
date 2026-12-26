/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c.
 * The on-frame half of func_80B713A4. Its own unit: func_80B71354 is static in z_en_rail_skb.cpp.
 * Listed as En_Skb's func_80995DC4; the skeleton is EnRailSkb's at 0x2BC. `this` is `self`.
 * On the end frame, a player past 65 or wearing the Captain's Hat goes to FUN_0045d368 (mm's func_80B70FA0);
 * otherwise it calls the out-of-line func_80B71354. The on-frame test is FUN_0022dc60 with 2.0f / 3. */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

void func_80B71354(EnRailSkb* self); // 0x4A3630

void FUN_004a3690(EnRailSkb* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        if ((self->actor.xzDistToPlayer > 65.0f) || (Player_GetMask(play) == PLAYER_MASK_CAPTAIN)) {
            FUN_0045d368(self);
        } else {
            func_80B71354(self);
        }
    }
}
}

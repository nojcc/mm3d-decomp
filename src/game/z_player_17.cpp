/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * Player_ItemIsInUse is unchanged, with mm's Player_ItemToItemAction, static here: the game inlines it. FUN_001e821c is
 * mm's func_80839E74, with FUN_001fc924 as the action. `this` is `self`. MM3D's differences in it:
 * - before the animation, the action of the item on each of the four item buttons (Y, X, I, II) is compared with
 *   itemAction by Player_ItemIsInUse, inlined (0x1E8244 to 0x1E83C0); mm's function looks at no button;
 * - with the item on none of them the animation is 0x107 (0x1E83C4), else Player_GetIdleAnim's, as mm's (0x1E83E4). */
#include "global.h"
#include "z3Ditem.h"
#include "z3Dplayer.h"
#include "z3Dsave.h"
#include "z3Dui.h"

static s32 Player_ItemToItemAction(Player* self, s32 item) {
    if (item >= ITEM_FD) {
        return PLAYER_IA_NONE;
    } else if (item == ITEM_FC) {
        return PLAYER_IA_LAST_USED;
    } else if (item == ITEM_FISHING_ROD) {
        return PLAYER_IA_FISHING_ROD;
    } else if ((item == ITEM_SWORD_KOKIRI) && (self->transformation == PLAYER_FORM_ZORA)) {
        return PLAYER_IA_ZORA_BOOMERANG;
    } else {
        return D_0068F800[item];
    }
}

extern "C" {

bool Player_ItemIsInUse(Player* self, s32 item) {
    if ((item < ITEM_FD) && (Player_ItemToItemAction(self, item) == self->itemAction)) {
        return true;
    } else {
        return false;
    }
}

void FUN_001e821c(Player* self, PlayState* play) {
    FUN_001d2ec8(play, self, (void*)FUN_001fc924, 1);
    if (!(Player_ItemIsInUse(self, C_BTN_ITEM(EQUIP_BUTTON_Y)) ||
          Player_ItemIsInUse(self, C_BTN_ITEM(EQUIP_BUTTON_X)) ||
          Player_ItemIsInUse(self, C_BTN_ITEM(EQUIP_BUTTON_I)) ||
          Player_ItemIsInUse(self, C_BTN_ITEM(EQUIP_BUTTON_II)))) {
        FUN_0022c284(play, self, 0x107);
    } else {
        FUN_0022c284(play, self, Player_GetIdleAnim(self));
    }
    self->yaw = self->actor.shape.rot.y;
}
}

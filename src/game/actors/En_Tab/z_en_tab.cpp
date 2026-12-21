/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tab/z_en_tab.c.
 * FUN_003335f0, mm's func_80BE0D38 (named FUN_: the game has 64 NOPs like it), the message script callback the code at
 * 0x52FB4C stores at +0xA94 (mm's msgScriptCallback), only calls Inventory_HasEmptyBottle, the function after it;
 * armlink's --branchnop made that tail call a NOP. */
#include "game/actors/En_Tab/z_en_tab.h"

extern "C" {

s32 FUN_003335f0(Actor* thisx, PlayState* play) {
    return Inventory_HasEmptyBottle();
}
}

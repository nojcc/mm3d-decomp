/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_PositionSelectedItem. `this` is `self`. The selected item's place is a static with a constructor. */
#include "global.h"
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

#ifdef NON_MATCHING
// About 28 words off: the order in which the two positions are loaded.
void EnTrt_PositionSelectedItem(EnTrt* self) {
    static Vec3fCtor sSelectedItemPosition(6.0f, 35.0f, -12.0f);
    u8 i = self->cursorIndex;
    EnGirlA* item;
    EnTrtShopItem* shopItem = &D_006865A8[i];
    Vec3f worldPos;

    item = self->items[i];

    VEC3F_LERPIMPDST(&worldPos, &shopItem->spawnPos, &sSelectedItemPosition, self->shopItemSelectedTween);

    item->actor.world.pos.x = worldPos.x;
    item->actor.world.pos.y = worldPos.y;
    item->actor.world.pos.z = worldPos.z;
}
#endif
}

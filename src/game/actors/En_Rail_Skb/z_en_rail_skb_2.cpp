/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c: the out-of-line func_80B70FA0, which z_en_rail_skb.cpp's
 * func_80B710E4 inlines and its func_80B715AC calls. */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

// mm's func_80B70FA0.
void FUN_0045d368(EnRailSkb* self) {
    self->unk_3F2 = 0;
    if (self->actionFunc != func_80B716A8) {
        Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_0);
    }
    self->actionFunc = func_80B70FF8;
}
}

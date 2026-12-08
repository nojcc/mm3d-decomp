/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dns/z_en_dns.c: EnDns_ChangeAnim, which
 * func_8092D1B8 (z_en_dns.cpp) calls out of line, where armcc would inline it in one unit. Body as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d; its table is mm's sAnimationInfo, game data
 * (sEnDnsAnimationInfo). */
#include "game/actors/En_Dns/z_en_dns.h"

extern "C" {

s32 EnDns_ChangeAnim(EnDns* self, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    switch (animIndex) {
        case EN_DNS_ANIM_IDLE:
        case EN_DNS_ANIM_IDLE_MORPH:
            if ((self->animIndex != EN_DNS_ANIM_IDLE) && (self->animIndex != EN_DNS_ANIM_IDLE_MORPH)) {
                changeAnim = true;
            }
            break;

        case EN_DNS_ANIM_WALK:
        case EN_DNS_ANIM_WALK_MORPH:
            if ((self->animIndex != EN_DNS_ANIM_WALK) && (self->animIndex != EN_DNS_ANIM_WALK_MORPH)) {
                changeAnim = true;
            }
            break;

        default:
            if (self->animIndex != animIndex) {
                changeAnim = true;
            }
            break;
    }

    if (changeAnim) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnDnsAnimationInfo, animIndex);
    }

    return didAnimChange;
}
}

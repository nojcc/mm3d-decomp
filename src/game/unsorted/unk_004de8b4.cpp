/* armcc 5.04 b82 matched TU. */
/* FUN_004de8b4 (0x4DE8B4): makes four models of the actor, loops a material animation on each at double speed, and
 * gets two resources of the same archive. EnOssan_InitShop calls it (0x2469F8), as do the code at 0x3203A0 and
 * 0x32A2BC. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_004de8b4(Actor* actor, PlayState* play, Model** models, struct Unk63BADC** arg3, struct Unk63BADC** arg4) {
    ZARInfo* zarInfo = FUN_001e8010(1, play);
    CmabResource* anim = FUN_001f269c(zarInfo, 51);
    s32 i;

    for (i = 0; i < 4; i++) {
        models[i] = (Model*)FUN_00203a30(actor, play, 1, 147, 1);
        models[i]->materialAnim->SetAnim(anim);
        models[i]->materialAnim->SetLoop(1);
        models[i]->materialAnim->SetSpeed(2.0f);
    }

    *arg3 = FUN_001fe7d8(zarInfo, 82);
    *arg4 = FUN_001fe7d8(zarInfo, 83);
    return true;
}
}

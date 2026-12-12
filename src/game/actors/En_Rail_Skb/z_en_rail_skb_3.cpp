/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c.
 * func_80B72430, in its own unit: z_en_rail_skb.cpp calls it. `this` is `self`. The sine and cosine are Math_SinU
 * and Math_CosU, and Rand_Centered is FUN_001e8770. The fragment's model index is -1 (mm passes NULL).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

#ifdef NON_MATCHING
// 42 words off, same length, with the vectors assigned one component at a time. The brace form is 33 off and four
// short: it copies them with ldm/stm where the game uses vstmia, and that copy is unnamed .constdata.
void func_80B72430(EnRailSkb* self, PlayState* play, s32 arg2) {
    Vec3f sp5C;
    u16 angle;

    CopyF32(&sp5C.x, &self->actor.world.pos.x);
    CopyF32(&sp5C.y, &self->actor.world.pos.y);
    CopyF32(&sp5C.z, &self->actor.world.pos.z);

    // Assigned rather than brace-initialised: the brace form is a .constdata copy (ldm/stm, 33 off where the
    // game uses vstmia) and that unnamed constant has no address for the build to place.
    Vec3f sp50;
    Vec3f sp44;

    sp50.x = 0.0f;
    sp50.y = 8.0f;
    sp50.z = 0.0f;
    sp44.x = 0.0f;
    sp44.y = -1.5f;
    sp44.z = 0.0f;

    if ((play->gameplayFrames & arg2) == 0) {
        angle = Rand_Next();

        sp5C.x += 15.0f * Math_SinU(angle);
        CopyF32(&sp5C.y, &self->actor.floorHeight);
        sp5C.z += 15.0f * Math_CosU(angle);

        sp44.x = FUN_001e8770();
        sp44.z = FUN_001e8770();

        sp50.y += FUN_001e8770() * 4.0f;

        EffectSsHahen_Spawn(play, &sp5C, &sp50, &sp44, 0, (Rand_Next() & 7) + 10, HAHEN_OBJECT_DEFAULT, 10, -1);
        func_800BBFB0(play, &sp5C, 10.0f, 1, 150, 0, 1);
    }
}
#endif
}

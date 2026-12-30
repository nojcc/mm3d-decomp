/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zog/z_en_zog.c.
 * func_80B93DE8. Its static vectors are built on first use, so they are Vec3fCtor (0x405B78, 0x405BB4).
 * EnZog_PostLimbDraw is NON_MATCHING: it follows func_80B93DE8 here because its statics follow in the game's data
 * (0x68791C to 0x687930). `this` is `self`. MM3D's: it takes the limb's matrix and sets both points at limb 0
 * (0x24782C), where mm uses limbs 9 and 1; the first goes to unk_C88, where mm writes actor.focus.pos; it has two
 * static vectors, where mm sets the y of one; it draws no display list. */
#include "game/actors/En_Zog/z_en_zog.h"

extern "C" {

void func_80B93DE8(Vec3f* arg0, PlayState* play, s32 arg2) {
    static Vec3fCtor D_80B9598C(0.0f, -0.05f, 0.0f);
    static Vec3fCtor D_80B95998(0.0f, -0.025f, 0.0f);
    static Color_RGBA8 D_80B959A4 = { 220, 220, 255, 255 };
    static Color_RGBA8 D_80B959A8 = { 80, 80, 220, 255 };
    Vec3f sp2C;

    sp2C.x = Rand_CenteredFloat(30.0f) + arg0->x;
    sp2C.y = arg0->y + 3.0f;
    sp2C.z = Rand_CenteredFloat(30.0f) + arg0->z;
    EffectSsKirakira_SpawnDispersed(play, &sp2C, &D_80B9598C, &D_80B95998, &D_80B959A4, &D_80B959A8, 1000, arg2);
}

#ifdef NON_MATCHING
// 15 words off: the registers that keep mtx, thisx and the address of the statics (0x247830 to 0x247840).
void EnZog_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnZog* self = (EnZog*)thisx;

    if (limbIndex == 0) {
        static Vec3fCtor D_80B959C4(0.0f, 0.0f, 0.0f);

        FUN_00224540(&self->unk_C88, mtx, &D_80B959C4);

        static Vec3fCtor sOffset(0.0f, 1000.0f, 0.0f);

        FUN_00224540(&self->unk_2F0, mtx, &sOffset);
    }
}
#endif
}

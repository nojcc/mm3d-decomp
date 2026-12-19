/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers/z_en_bombers.c.
 * Its own unit: EnBombers_SetupSitting calls this, and defining it beside that caller would inline it.
 * MM3D's: the animations are indices, the last frame is FUN_00240c08, and the change is FUN_0046bf8c
 * (Animation_Change). playSpeed > 1 sets skelAnime.unk_89. The animation table's last byte is 0x16, which no index
 * reads. `this` is `self`. */
#include "game/actors/En_Bombers/z_en_bombers.h"

extern "C" {

#define ENBOMBERS_ANIM_MAX 0x11

static const u8 sEnBombersAnimations[] = {
    0x12, 0x0E, 0x14, 0x06, 0x0B, 0x0D, 0x0C, 0x01, 0x08, 0x0A, 0x09, 0x11, 0x00, 0x10, 0x03, 0x07, 0x05, 0x16,
};

static const u8 sEnBombersAnimationModes[ENBOMBERS_ANIM_MAX] = {
    ANIMMODE_LOOP, ANIMMODE_LOOP, ANIMMODE_LOOP, ANIMMODE_ONCE, ANIMMODE_ONCE, ANIMMODE_LOOP,
    ANIMMODE_LOOP, ANIMMODE_LOOP, ANIMMODE_ONCE, ANIMMODE_LOOP, ANIMMODE_LOOP, ANIMMODE_LOOP,
    ANIMMODE_ONCE, ANIMMODE_LOOP, ANIMMODE_ONCE, ANIMMODE_LOOP, ANIMMODE_LOOP,
};

#ifdef NON_MATCHING
// 27 off, two short. The end frame is converted into s2 and skelAnime.unk_89 is one strb; the game converts in s0,
// reloads that store into s2, and writes skelAnime.unk_89 with strbgt/strble. An if/else compiles to the same strb.
void EnBombers_ChangeAnim(EnBombers* self, s32 animIndex, f32 playSpeed) {
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sEnBombersAnimations[animIndex]);
    self->skelAnime.unk_89 = playSpeed > 1.0f;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)sEnBombersAnimations[self->animIndex], playSpeed, 0.0f,
                 self->animEndFrame, sEnBombersAnimationModes[self->animIndex], -10.0f);
}
#endif
}

/* armcc 5.04 b82 DmChar08_OverrideLimbDraw is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char08/z_dm_char08.c.
 * DmChar08_OverrideLimbDraw (0x31A4A8) is the limb callback of the draw at 0x41E6A4, which is in the actor's profile
 * (0x669D30); its test is mm's. MM3D's turns the limb's matrix, where mm sets rot->z (0x31A4FC to 0x31A52C), by -0x4E20
 * where mm has -0x5E24 (0x31A540). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off, all loads of the three constants: the angle comes first in the game's literal pool (0x31A540), and last
// in armcc's. It matches with mm's Matrix_RotateZF and two locals for 0 and 1, which neither mm's nor FUN_0022ae28 has.
s32 DmChar08_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if ((play->csCtx.state == CS_STATE_IDLE) && (play->sceneNum == SCENE_31MISAKI) && (limbIndex == 15)) {
        Mtx_RotateZS(mtx, -0x4E20, MTXMODE_NEW);
    }
    return false;
}
#endif
}

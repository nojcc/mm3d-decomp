/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_07/z_boss_07.c.
 * Boss07_Top_SetupMove. `this` is `self`. sMajorasWrath is reached from the start of the file's statics, D_0066009C, as
 * the game does (0x4144D8). FUN_002ff938 is mm's Boss07_Top_Move. MM3D's differences:
 * - the four timers are scaled by 3/2 for 30 frames a second, rounded (0x414504 to 0x4145B8);
 * - velocity.y has 2, 5.7 and -12 added (0x4145CC to 0x4145D4), and speed starts from 7, not -3 (0x4145E8);
 * - world.rot.y is yawTowardsPlayer alone (0x4145F0 to 0x4145F8), where mm has
 *   (sREG(45) * 0x1000) + sMajorasWrath->actor.shape.rot.y. */
#include "game/actors/Boss_07/z_boss_07.h"

extern "C" {

void Boss07_Top_SetupMove(Boss07* self, PlayState* play) {
    self->actionFunc = FUN_002ff938;
    self->actor.gravity = -2.0f;

    if (D_0066009C.majorasWrath->damagedTimer != 0) {
        self->timers[0] = (sREG(47) + 80) * 3.0f / 2.0f + 0.5f;
        self->timers[1] = (sREG(77) + 150) * 3.0f / 2.0f + 0.5f;
    } else {
        self->timers[0] = (sREG(47) + 300) * 3.0f / 2.0f + 0.5f;
        self->timers[1] = (sREG(77) + 370) * 3.0f / 2.0f + 0.5f;
        self->actor.velocity.y = (sREG(43) * 0.1f) + 15.0f + 2.0f + 5.7f - 12.0f;
        self->actor.speed = (sREG(44) * 0.1f) + 7.0f;
    }

    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actor.shape.rot.z = Rand_ZeroFloat((f32)(sREG(29) + 10) * 0x100);
}
}

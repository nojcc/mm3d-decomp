/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_collision_check.c. CollisionCheck_ApplyDamageJntSph. The element stride is 0x50, ColliderJntSphElement,
 * which is what distinguishes it from ApplyDamageTris. The per-element call is 0x508E18.
 * The collider passed on is the argument `col`: `&jntSph->base` is that same pointer, and armcc then
 * keeps only one copy of it.
 * CollisionCheck_ApplyDamageSphere (0x508E10) is slot 4 of sApplyDamageFuncs (0x668830). */
#include "global.h"

extern "C" {

void FUN_00508e18(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col, ColliderElement* elem);

void CollisionCheck_ApplyDamageJntSph(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    ColliderJntSph* jntSph = (ColliderJntSph*)col;
    s32 i;

    if ((jntSph->count > 0) && (jntSph->elements != NULL)) {
        for (i = 0; i < jntSph->count; i++) {
            FUN_00508e18(play, colChkCtx, col, &jntSph->elements[i].base);
        }
    }
}

void CollisionCheck_ApplyDamageSphere(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    ColliderSphere* sph = (ColliderSphere*)col;

    FUN_00508e18(play, colChkCtx, &sph->base, &sph->elem);
}
}

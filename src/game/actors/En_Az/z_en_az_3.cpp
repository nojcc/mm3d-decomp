/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Az/z_en_az.c.
 * func_80A982E0, in its own unit so the one-caller statics in z_en_az.cpp stay inlined. */
#include "game/actors/En_Az/z_en_az.h"

extern "C" {

void func_80A982E0(PlayState* play, ActorPathing* actorPathing) {
    EnAz* self = (EnAz*)actorPathing->actor;
    Vec3f sp28;

    actorPathing->curPoint.x = actorPathing->points[actorPathing->curPointIndex].x;
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        actorPathing->curPoint.y = actorPathing->points[actorPathing->curPointIndex].y;
    } else {
        actorPathing->curPoint.y = actorPathing->points[actorPathing->curPointIndex].y - self->unk_3A4;
    }
    actorPathing->curPoint.z = actorPathing->points[actorPathing->curPointIndex].z;
    sp28.x = actorPathing->curPoint.x - actorPathing->worldPos->x;
    sp28.y = actorPathing->curPoint.y - actorPathing->worldPos->y;
    sp28.z = actorPathing->curPoint.z - actorPathing->worldPos->z;
    actorPathing->distSqToCurPointXZ = Math3D_Dist1DSq(sp28.x, sp28.z);
    actorPathing->distSqToCurPoint = Math3D_Vec3fMagnitudeSq(&sp28);
    actorPathing->rotToCurPoint.y = Math_Atan2S_XY(sp28.z, sp28.x);
    actorPathing->rotToCurPoint.x = Math_Atan2S_XY(sqrtf(actorPathing->distSqToCurPointXZ), -sp28.y);
    actorPathing->rotToCurPoint.z = 0;
}
}

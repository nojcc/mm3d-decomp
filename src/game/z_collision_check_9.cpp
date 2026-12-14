/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_collision_check.c. CollisionCheck_LineOC_JntSph.
 * MM3D builds the tested segment on the stack. mm stores it in the file static D_801EDEB0.
 * Its own unit so the line does not reschedule the functions already matched in z_collision_check.cpp. */
#include "global.h"

extern "C" {

s32 Math3D_LineVsSph(Spheref* sphere, Linef* line);

s32 CollisionCheck_LineOC_JntSph(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col, Vec3f* a, Vec3f* b) {
    ColliderJntSph* jntSph = (ColliderJntSph*)col;
    s32 i;

    for (i = 0; i < jntSph->count; i++) {
        ColliderJntSphElement* jntSphElem = &jntSph->elements[i];

        if (!(jntSphElem->base.ocElemFlags & OCELEM_ON)) {
            continue;
        }

        Linef line;

        line.a = *a;
        line.b = *b;
        if (Math3D_LineVsSph(&jntSphElem->dim.worldSphere, &line)) {
            return true;
        }
    }
    return false;
}
}

/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0), commit 3a4fc4f9f99711d7935be6e21956f01e4fb8566b,
 * src/game/z_collision_check.cpp. Function bodies unchanged: CollisionCheck_SetInfo, CollisionCheck_SetInfo2. The rest
 * from zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_collision_check.c, bodies unchanged: the colliders are in include/z3Dcollision.h. The static ones are
 * inlined into their callers in MM3D, which has no copy of them of its own. MM3D's cylinders and spheres hold a Vec3f
 * position (Cylinderf, Spheref), so the OC functions copy it with Math_Vec3f_Copy where mm converts a Vec3s.
 * The reset functions are named by the collider they walk: a JntSph element is 0x50 bytes, a Tris element 0x5C.
 * A cylinder's and a sphere's resets compile to the same code (both a base and one element at +0x18), so those
 * copies are FUN_<address>, with mm's Collider_ResetCylinderAT and Collider_ResetCylinderOC as candidates.
 * The reset helpers' statements follow the stores of the game's own AC resets (0x20F690): MM3D's
 * helpers clear the flags before the pointers, where mm clears the pointers first, and Collider_ResetACElement
 * clears hitPos last (0x20F6BC), where mm clears it first. CollisionCheck_SetATvsAC sets the
 * AT element's flag, atHitElem and atHit in that order (mm's: atHit, the flag, atHitElem) and the AC element's
 * flag before acHit and acHitElem (mm's: last); CollisionCheck_GetDamageAndEffectOnElementAC declares its flags
 * and index in the damage table branch, and sDamageMultipliers is placed at its address (symbols/data.csv).
 * Collider_SetQuadMidpoints (static, inlined into Collider_SetQuadVertices) adds each pair with the lower vertex first
 * (mm: quad[3] + quad[2], quad[1] + quad[0]).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * FUN_0014e4ec is called where mm calls the empty CollisionCheck_DestroyContext (0x14C870), and clears unk_29C.
 * FUN_001743c0 has the body of mm's CollisionCheck_InitContext. CollisionCheck_ClearContext also clears MM3D's 16 pairs
 * of actors (0x174460 to 0x1744DC) and their count (0x1743F8).
 * CollisionCheck_RedBloodUnused's call of CollisionCheck_SpawnRedBlood (FUN_004745cc, the next
 * function) is the nop the linker leaves for a branch to the next function (0x4745C8).
 * FUN_004f0404 (0x4F0404) has the body of mm's CollisionCheck_RedBlood and calls FUN_004745cc the same way. */
#include "global.h"

extern "C" {

void CollisionCheck_SetInfo(CollisionCheckInfo* info, DamageTable* damageTable, CollisionCheckInfoInit* init) {
    info->health = init->health;
    info->damageTable = damageTable;
    info->cylRadius = init->cylRadius;
    info->cylHeight = init->cylHeight;
    info->mass = init->mass;
}

void CollisionCheck_SetInfo2(CollisionCheckInfo* info, DamageTable* damageTable, CollisionCheckInfoInit2* init) {
    info->health = init->health;
    info->damageTable = damageTable;
    info->cylRadius = init->cylRadius;
    info->cylHeight = init->cylHeight;
    info->cylYShift = init->cylYShift;
    info->mass = init->mass;
}

static s32 Collider_DestroyElementDamageInfoAT(PlayState* play, ColliderElementDamageInfoAT* atDmgInfo) {
    return 1;
}

static s32 Collider_DestroyElementDamageInfoAC(PlayState* play, ColliderElementDamageInfoAC* acDmgInfo) {
    return 1;
}

static s32 Collider_DestroyElement(PlayState* play, ColliderElement* elem) {
    Collider_DestroyElementDamageInfoAT(play, &elem->atDmgInfo);
    Collider_DestroyElementDamageInfoAC(play, &elem->acDmgInfo);
    return 1;
}

static s32 Collider_DestroyTrisElementDim(PlayState* play, TriNorm* dim) {
    return 1;
}

static s32 Collider_DestroyBase(PlayState* play, Collider* col) {
    return 1;
}

static s32 Collider_DestroyTrisElement(PlayState* play, ColliderTrisElement* trisElem) {
    Collider_DestroyElement(play, &trisElem->base);
    Collider_DestroyTrisElementDim(play, &trisElem->dim);
    return 1;
}

static s32 Collider_DestroyJntSphElementDim(PlayState* play, ColliderJntSphElementDim* dim) {
    return 1;
}

static s32 Collider_DestroyJntSphElement(PlayState* play, ColliderJntSphElement* jntSphElem) {
    Collider_DestroyElement(play, &jntSphElem->base);
    Collider_DestroyJntSphElementDim(play, &jntSphElem->dim);
    return 1;
}

s32 Collider_DestroyJntSph(PlayState* play, ColliderJntSph* jntSph) {
    ColliderJntSphElement* jntSphElem;

    Collider_DestroyBase(play, &jntSph->base);

    for (jntSphElem = jntSph->elements; jntSphElem < &jntSph->elements[jntSph->count]; jntSphElem++) {
        Collider_DestroyJntSphElement(play, jntSphElem);
    }
    jntSph->count = 0;
    jntSph->elements = NULL;
    return 1;
}

static s32 Collider_DestroyCylinderDim(PlayState* play, Cylinderf* dim) {
    return 1;
}

s32 Collider_DestroyCylinder(PlayState* play, ColliderCylinder* cyl) {
    Collider_DestroyBase(play, &cyl->base);
    Collider_DestroyElement(play, &cyl->elem);
    Collider_DestroyCylinderDim(play, &cyl->dim);
    return 1;
}

static s32 Collider_DestroyQuadDim(PlayState* play, ColliderQuadDim* dim) {
    return 1;
}

s32 Collider_DestroyQuad(PlayState* play, ColliderQuad* quad) {
    Collider_DestroyBase(play, &quad->base);
    Collider_DestroyElement(play, &quad->elem);
    Collider_DestroyQuadDim(play, &quad->dim);
    return 1;
}

s32 Collider_DestroySphere(PlayState* play, ColliderSphere* sph) {
    Collider_DestroyBase(play, &sph->base);
    Collider_DestroyElement(play, &sph->elem);
    Collider_DestroyJntSphElementDim(play, &sph->dim);
    return 1;
}

s32 Collider_DestroyTris(PlayState* play, ColliderTris* tris) {
    ColliderTrisElement* trisElem;

    Collider_DestroyBase(play, &tris->base);

    for (trisElem = tris->elements; trisElem < &tris->elements[tris->count]; trisElem++) {
        Collider_DestroyTrisElement(play, trisElem);
    }
    tris->count = 0;
    tris->elements = NULL;
    return 1;
}

void CollisionCheck_SetTrisHitFX(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    ColliderTris* tris = (ColliderTris*)col;
    ColliderTrisElement* trisElem;

    for (trisElem = tris->elements; trisElem < &tris->elements[tris->count]; trisElem++) {
        if ((trisElem->base.acElemFlags & ACELEM_DRAW_HITMARK) && (trisElem->base.acHitElem != NULL) &&
            !(trisElem->base.acHitElem->atElemFlags & ATELEM_DREW_HITMARK)) {
            Vec3f hitPos;

            Math_Vec3s_ToVec3f(&hitPos, &trisElem->base.acDmgInfo.hitPos);
            CollisionCheck_HitEffects(play, trisElem->base.acHit, trisElem->base.acHitElem, &tris->base,
                                      &trisElem->base, &hitPos);
            trisElem->base.acHitElem->atElemFlags |= ATELEM_DREW_HITMARK;
            return;
        }
    }
}

void CollisionCheck_SetJntSphHitFX(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    ColliderJntSph* jntSph = (ColliderJntSph*)col;
    ColliderJntSphElement* jntSphElem;

    for (jntSphElem = jntSph->elements; jntSphElem < &jntSph->elements[jntSph->count]; jntSphElem++) {
        if ((jntSphElem->base.acElemFlags & ACELEM_DRAW_HITMARK) && (jntSphElem->base.acHitElem != NULL) &&
            !(jntSphElem->base.acHitElem->atElemFlags & ATELEM_DREW_HITMARK)) {
            Vec3f hitPos;

            Math_Vec3s_ToVec3f(&hitPos, &jntSphElem->base.acDmgInfo.hitPos);
            CollisionCheck_HitEffects(play, jntSphElem->base.acHit, jntSphElem->base.acHitElem, &jntSph->base,
                                      &jntSphElem->base, &hitPos);
            jntSphElem->base.acHitElem->atElemFlags |= ATELEM_DREW_HITMARK;
            return;
        }
    }
}

void FUN_005089d8(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    ColliderCylinder* cyl = (ColliderCylinder*)col;

    if ((cyl->elem.acElemFlags & ACELEM_DRAW_HITMARK) && (cyl->elem.acHitElem != NULL) &&
        !(cyl->elem.acHitElem->atElemFlags & ATELEM_DREW_HITMARK)) {
        Vec3f hitPos;

        Math_Vec3s_ToVec3f(&hitPos, &cyl->elem.acDmgInfo.hitPos);
        CollisionCheck_HitEffects(play, cyl->elem.acHit, cyl->elem.acHitElem, &cyl->base, &cyl->elem, &hitPos);
        cyl->elem.acHitElem->atElemFlags |= ATELEM_DREW_HITMARK;
    }
}

void FUN_00508a4c(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    ColliderQuad* quad = (ColliderQuad*)col;

    if ((quad->elem.acElemFlags & ACELEM_DRAW_HITMARK) && (quad->elem.acHitElem != NULL) &&
        !(quad->elem.acHitElem->atElemFlags & ATELEM_DREW_HITMARK)) {
        Vec3f hitPos;

        Math_Vec3s_ToVec3f(&hitPos, &quad->elem.acDmgInfo.hitPos);
        CollisionCheck_HitEffects(play, quad->elem.acHit, quad->elem.acHitElem, &quad->base, &quad->elem, &hitPos);
        quad->elem.acHitElem->atElemFlags |= ATELEM_DREW_HITMARK;
    }
}

void FUN_00503c6c(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    ColliderSphere* sph = (ColliderSphere*)col;

    if ((sph->elem.acElemFlags & ACELEM_DRAW_HITMARK) && (sph->elem.acHitElem != NULL) &&
        !(sph->elem.acHitElem->atElemFlags & ATELEM_DREW_HITMARK)) {
        Vec3f hitPos;

        Math_Vec3s_ToVec3f(&hitPos, &sph->elem.acDmgInfo.hitPos);
        CollisionCheck_HitEffects(play, sph->elem.acHit, sph->elem.acHitElem, &sph->base, &sph->elem, &hitPos);
        sph->elem.acHitElem->atElemFlags |= ATELEM_DREW_HITMARK;
    }
}

void CollisionCheck_OC_CylVsCyl(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol,
                                Collider* rightCol) {
    ColliderCylinder* leftCyl = (ColliderCylinder*)leftCol;
    ColliderCylinder* rightCyl = (ColliderCylinder*)rightCol;
    f32 overlapSize;

    if ((leftCyl->base.ocFlags1 & OCELEM_ON) && (rightCyl->base.ocFlags1 & OCELEM_ON) &&
        (leftCyl->elem.ocElemFlags & OCELEM_ON) && (rightCyl->elem.ocElemFlags & OCELEM_ON)) {
        if (Math3D_CylVsCylOverlap(&leftCyl->dim, &rightCyl->dim, &overlapSize)) {
            Vec3f leftPos;
            Vec3f rightPos;

            Math_Vec3f_Copy(&leftPos, &leftCyl->dim.pos);
            Math_Vec3f_Copy(&rightPos, &rightCyl->dim.pos);
            CollisionCheck_SetOCvsOC(play, &leftCyl->base, &leftCyl->elem, &leftPos, &rightCyl->base, &rightCyl->elem,
                                     &rightPos, overlapSize);
        }
    }
}

void FUN_00504b30(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol, Collider* rightCol) {
    ColliderJntSph* leftJntSph = (ColliderJntSph*)leftCol;
    ColliderCylinder* rightCyl = (ColliderCylinder*)rightCol;
    ColliderJntSphElement* leftJntSphElem;
    f32 overlapSize;

    if ((leftJntSph->count > 0) && (leftJntSph->elements != NULL) && (leftJntSph->base.ocFlags1 & OCELEM_ON) &&
        (rightCyl->base.ocFlags1 & OCELEM_ON) && (rightCyl->elem.ocElemFlags & OCELEM_ON)) {
        for (leftJntSphElem = leftJntSph->elements; leftJntSphElem < &leftJntSph->elements[leftJntSph->count];
             leftJntSphElem++) {
            if (!(leftJntSphElem->base.ocElemFlags & OCELEM_ON)) {
                continue;
            }
            if (Math3D_SphVsCylOverlap(&leftJntSphElem->dim.worldSphere, &rightCyl->dim, &overlapSize)) {
                Vec3f leftPos;
                Vec3f rightPos;

                Math_Vec3f_Copy(&leftPos, &leftJntSphElem->dim.worldSphere.center);
                Math_Vec3f_Copy(&rightPos, &rightCyl->dim.pos);
                CollisionCheck_SetOCvsOC(play, &leftJntSph->base, &leftJntSphElem->base, &leftPos, &rightCyl->base,
                                         &rightCyl->elem, &rightPos, overlapSize);
            }
        }
    }
}

void FUN_00504c0c(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol, Collider* rightCol) {
    FUN_00504b30(play, colChkCtx, rightCol, leftCol);
}

void CollisionCheck_OC_CylVsSphere(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol,
                                   Collider* rightCol) {
    ColliderCylinder* leftCyl = (ColliderCylinder*)leftCol;
    ColliderSphere* rightSph = (ColliderSphere*)rightCol;
    f32 overlapSize;

    if ((leftCyl->base.ocFlags1 & OCELEM_ON) && (leftCyl->elem.ocElemFlags & OCELEM_ON) &&
        (rightSph->base.ocFlags1 & OCELEM_ON) && (rightSph->elem.ocElemFlags & OCELEM_ON)) {
        if (Math3D_SphVsCylOverlap(&rightSph->dim.worldSphere, &leftCyl->dim, &overlapSize)) {
            Vec3f leftPos;
            Vec3f rightPos;

            Math_Vec3f_Copy(&leftPos, &leftCyl->dim.pos);
            Math_Vec3f_Copy(&rightPos, &rightSph->dim.worldSphere.center);
            CollisionCheck_SetOCvsOC(play, &leftCyl->base, &leftCyl->elem, &leftPos, &rightSph->base, &rightSph->elem,
                                     &rightPos, overlapSize);
        }
    }
}

void CollisionCheck_OC_SphereVsCyl(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol,
                                   Collider* rightCol) {
    CollisionCheck_OC_CylVsSphere(play, colChkCtx, rightCol, leftCol);
}

static void CollisionCheck_OC_JntSphVsSphere(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol,
                                             Collider* rightCol) {
    ColliderJntSph* leftJntSph = (ColliderJntSph*)leftCol;
    ColliderSphere* rightSph = (ColliderSphere*)rightCol;
    ColliderJntSphElement* leftJntSphElem;
    f32 overlapSize;

    if ((leftJntSph->count > 0) && (leftJntSph->elements != NULL) && (leftJntSph->base.ocFlags1 & OCELEM_ON) &&
        (rightSph->base.ocFlags1 & OCELEM_ON) && (rightSph->elem.ocElemFlags & OCELEM_ON)) {

        for (leftJntSphElem = leftJntSph->elements; leftJntSphElem < &leftJntSph->elements[leftJntSph->count];
             leftJntSphElem++) {
            if (!(leftJntSphElem->base.ocElemFlags & OCELEM_ON)) {
                continue;
            }
            if (Math3D_SphVsSphOverlap(&leftJntSphElem->dim.worldSphere, &rightSph->dim.worldSphere, &overlapSize)) {
                Vec3f leftPos;
                Vec3f rightPos;

                Math_Vec3f_Copy(&leftPos, &leftJntSphElem->dim.worldSphere.center);
                Math_Vec3f_Copy(&rightPos, &rightSph->dim.worldSphere.center);
                CollisionCheck_SetOCvsOC(play, &leftJntSph->base, &leftJntSphElem->base, &leftPos, &rightSph->base,
                                         &rightSph->elem, &rightPos, overlapSize);
            }
        }
    }
}

void FUN_00500bb0(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol, Collider* rightCol) {
    CollisionCheck_OC_JntSphVsSphere(play, colChkCtx, rightCol, leftCol);
}

static s32 CollisionCheck_SkipOC(Collider* col) {
    if (!(col->ocFlags1 & OCELEM_ON)) {
        return 1;
    }
    return 0;
}

static s32 CollisionCheck_Incompatible(Collider* leftCol, Collider* rightCol) {
    if (!(leftCol->ocFlags1 & rightCol->ocFlags2 & OC1_TYPE_ALL) ||
        !(leftCol->ocFlags2 & rightCol->ocFlags1 & OC1_TYPE_ALL) ||
        ((leftCol->ocFlags2 & OC2_UNK1) && (rightCol->ocFlags2 & OC2_UNK2)) ||
        ((rightCol->ocFlags2 & OC2_UNK1) && (leftCol->ocFlags2 & OC2_UNK2))) {
        return 1;
    }
    if (leftCol->actor == rightCol->actor) {
        return 1;
    }
    return 0;
}

void CollisionCheck_OC(PlayState* play, CollisionCheckContext* colChkCtx) {
    Collider** leftColP;
    Collider** rightColP;
    ColChkVsFunc vsFunc;

    for (leftColP = colChkCtx->colOC; leftColP < colChkCtx->colOC + colChkCtx->colOCCount; leftColP++) {
        if ((*leftColP == NULL) || CollisionCheck_SkipOC(*leftColP)) {
            continue;
        }
        for (rightColP = leftColP + 1; rightColP < colChkCtx->colOC + colChkCtx->colOCCount; rightColP++) {
            if ((*rightColP == NULL) || CollisionCheck_SkipOC(*rightColP) ||
                CollisionCheck_Incompatible(*leftColP, *rightColP)) {
                continue;
            }
            vsFunc = sOCVsFuncs[(*leftColP)->shape][(*rightColP)->shape];
            if (vsFunc == NULL) {
                continue;
            }
            vsFunc(play, colChkCtx, *leftColP, *rightColP);
        }
    }
}

void CollisionCheck_Damage(PlayState* play, CollisionCheckContext* colChkCtx) {
    s32 i;

    for (i = 0; i < colChkCtx->colACCount; i++) {
        Collider* col = colChkCtx->colAC[i];

        if (col == NULL) {
            continue;
        }
        if (col->acFlags & AC_NO_DAMAGE) {
            continue;
        }
        sApplyDamageFuncs[col->shape](play, colChkCtx, col);
    }
}

static s32 CollisionCheck_LineOC(PlayState* play, CollisionCheckContext* colChkCtx, Vec3f* a, Vec3f* b,
                                 Actor** exclusions, s32 numExclusions) {
    ColChkLineFunc lineCheck;
    Collider** colP;
    s32 i;
    s32 exclude;
    s32 result = false;

    for (colP = colChkCtx->colOC; colP < &colChkCtx->colOC[colChkCtx->colOCCount]; colP++) {
        if (CollisionCheck_SkipOC(*colP)) {
            continue;
        }

        exclude = false;
        for (i = 0; i < numExclusions; i++) {
            if ((*colP)->actor == exclusions[i]) {
                exclude = 1;
                break;
            }
        }
        if (exclude) {
            continue;
        }

        lineCheck = sOCLineCheckFuncs[(*colP)->shape];
        if (lineCheck == NULL) {
            continue;
        }

        result = lineCheck(play, colChkCtx, *colP, a, b);
        if (result) {
            break;
        }
    }
    return result;
}

s32 CollisionCheck_LineOCCheck(PlayState* play, CollisionCheckContext* colChkCtx, Vec3f* a, Vec3f* b,
                               Actor** exclusions, s32 numExclusions) {
    return CollisionCheck_LineOC(play, colChkCtx, a, b, exclusions, numExclusions);
}

static s32 Collider_SetBase(PlayState* play, Collider* col, Actor* actor, ColliderInit* src) {
    col->actor = actor;
    col->colMaterial = src->colMaterial;
    col->atFlags = src->atFlags;
    col->acFlags = src->acFlags;
    col->ocFlags1 = src->ocFlags1;
    col->ocFlags2 = src->ocFlags2;
    col->shape = src->shape;
    return 1;
}

static s32 Collider_SetBaseType1(PlayState* play, Collider* col, Actor* actor, ColliderInitType1* src) {
    col->actor = actor;
    col->colMaterial = src->colMaterial;
    col->atFlags = src->atFlags;
    col->acFlags = src->acFlags;
    col->ocFlags1 = src->ocFlags1;
    col->ocFlags2 = OC2_TYPE_1;
    col->shape = src->shape;
    return 1;
}

static s32 Collider_SetElementDamageInfoAT(PlayState* play, ColliderElementDamageInfoAT* dest,
                                           ColliderElementDamageInfoATInit* src) {
    dest->dmgFlags = src->dmgFlags;
    dest->effect = src->effect;
    dest->damage = src->damage;
    return 1;
}

static s32 Collider_SetElementDamageInfoAC(PlayState* play, ColliderElementDamageInfoAC* dest,
                                           ColliderElementDamageInfoACInit* src) {
    dest->dmgFlags = src->dmgFlags;
    dest->effect = src->effect;
    dest->defense = src->defense;
    return 1;
}

static s32 Collider_SetElement(PlayState* play, ColliderElement* elem, ColliderElementInit* src) {
    elem->elemMaterial = src->elemMaterial;
    Collider_SetElementDamageInfoAT(play, &elem->atDmgInfo, &src->atDmgInfo);
    Collider_SetElementDamageInfoAC(play, &elem->acDmgInfo, &src->acDmgInfo);
    elem->atElemFlags = src->atElemFlags;
    elem->acElemFlags = src->acElemFlags;
    elem->ocElemFlags = src->ocElemFlags;
    return 1;
}

static s32 Collider_SetCylinderDim(PlayState* play, Cylinderf* dest, Cylinderf* src) {
    *dest = *src;
    return 1;
}

static s32 Collider_SetJntSphElementDim(PlayState* play, ColliderJntSphElementDim* dest,
                                        ColliderJntSphElementDimInit* src) {
    dest->limbIndex = src->limbIndex;
    dest->modelSphere = src->modelSphere;
    dest->scale = src->scale * 0.01f;
    return 1;
}

#ifdef NON_MATCHING
// 7 words off: the game copies the Cylinderf with VLDM/VSTM, where 5.04 b82 copies it with LDM/STM and saves registers
// for it (docs/compiler.md, "Pure float copies").
s32 Collider_SetCylinderType1(PlayState* play, ColliderCylinder* dest, Actor* actor, ColliderCylinderInitType1* src) {
    Collider_SetBaseType1(play, &dest->base, actor, &src->base);
    Collider_SetElement(play, &dest->elem, &src->elem);
    Collider_SetCylinderDim(play, &dest->dim, &src->dim);
    return 1;
}
#endif

#ifdef NON_MATCHING
// 5 words off: the game copies the Cylinderf with VLDM/VSTM, where 5.04 b82 copies it with LDM/STM and saves registers
// for it (docs/compiler.md, "Pure float copies").
s32 Collider_SetCylinder(PlayState* play, ColliderCylinder* dest, Actor* actor, ColliderCylinderInit* src) {
    Collider_SetBase(play, &dest->base, actor, &src->base);
    Collider_SetElement(play, &dest->elem, &src->elem);
    Collider_SetCylinderDim(play, &dest->dim, &src->dim);
    return 1;
}
#endif

#ifdef NON_MATCHING
// 7 words off: the game copies the Spheref with VLDM/VSTM, where 5.04 b82 copies it with LDM/STM and saves registers
// for it (docs/compiler.md, "Pure float copies").
s32 Collider_SetSphere(PlayState* play, ColliderSphere* dest, Actor* actor, ColliderSphereInit* src) {
    Collider_SetBase(play, &dest->base, actor, &src->base);
    Collider_SetElement(play, &dest->elem, &src->elem);
    Collider_SetJntSphElementDim(play, &dest->dim, &src->dim);
    return 1;
}
#endif

s32 FUN_002130a4(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    s32 index;

    if (FrameAdvance_IsEnabled(play)) {
        return -1;
    }
    sOCResetFuncs[col->shape](play, col);
    if ((col->actor != NULL) && (col->actor->update == NULL)) {
        return -1;
    }
    if (colChkCtx->colOCCount >= ARRAY_COUNT(colChkCtx->colOC)) {
        return -1;
    }
    if (colChkCtx->sacFlags & SAC_ON) {
        return -1;
    }
    index = colChkCtx->colOCCount;
    colChkCtx->colOC[index] = col;
    colChkCtx->colOCCount++;
    return index;
}

void CollisionCheck_ResetDamage(CollisionCheckInfo* info) {
    info->damage = 0;
    info->damageEffect = 0;
    info->atHitEffect = 0;
    info->acHitEffect = 0;
    info->displacement.x = info->displacement.y = info->displacement.z = 0.0f;
}

static void Collider_ResetATBase(PlayState* play, Collider* col) {
    col->atFlags &= ~(AT_HIT | AT_BOUNCED);
    col->at = NULL;
}

static void Collider_ResetOCBase(PlayState* play, Collider* col) {
    col->ocFlags1 &= ~OC1_HIT;
    col->oc = NULL;
    col->ocFlags2 &= ~OC2_HIT_PLAYER;
}

static void Collider_ResetATElementUnk(PlayState* play, ColliderElement* elem) {
}

static void Collider_ResetATElement(PlayState* play, ColliderElement* elem) {
    elem->atElemFlags &= ~ATELEM_HIT;
    elem->atElemFlags &= ~ATELEM_DREW_HITMARK;
    elem->atHit = NULL;
    elem->atHitElem = NULL;
    Collider_ResetATElementUnk(play, elem);
}

static void Collider_ResetOCElement(PlayState* play, ColliderElement* elem) {
    elem->ocElemFlags &= ~OCELEM_HIT;
}

static s32 Collider_ResetJntSphElementAT(PlayState* play, ColliderJntSphElement* jntSphElem) {
    Collider_ResetATElement(play, &jntSphElem->base);
    return 1;
}

static s32 Collider_ResetJntSphElementOC(PlayState* play, ColliderJntSphElement* jntSphElem) {
    Collider_ResetOCElement(play, &jntSphElem->base);
    return 1;
}

static s32 Collider_ResetTrisElementOC(PlayState* play, ColliderTrisElement* trisElem) {
    Collider_ResetOCElement(play, &trisElem->base);
    return 1;
}

static void Collider_ResetQuadACDist(PlayState* play, ColliderQuadDim* dim) {
    dim->acDist = 1.0e38f;
}

s32 Collider_ResetQuadAT(PlayState* play, Collider* col) {
    ColliderQuad* quad = (ColliderQuad*)col;

    Collider_ResetATBase(play, &quad->base);
    Collider_ResetATElement(play, &quad->elem);
    Collider_ResetQuadACDist(play, &quad->dim);
    return 1;
}

s32 Collider_ResetJntSphAT(PlayState* play, Collider* col) {
    ColliderJntSphElement* jntSphElem;
    ColliderJntSph* jntSph = (ColliderJntSph*)col;

    Collider_ResetATBase(play, &jntSph->base);
    for (jntSphElem = jntSph->elements; jntSphElem < &jntSph->elements[jntSph->count]; jntSphElem++) {
        Collider_ResetJntSphElementAT(play, jntSphElem);
    }
    return 1;
}

s32 Collider_ResetJntSphOC(PlayState* play, Collider* col) {
    ColliderJntSphElement* jntSphElem;
    ColliderJntSph* jntSph = (ColliderJntSph*)col;

    Collider_ResetOCBase(play, &jntSph->base);
    for (jntSphElem = jntSph->elements; jntSphElem < &jntSph->elements[jntSph->count]; jntSphElem++) {
        Collider_ResetJntSphElementOC(play, jntSphElem);
    }
    return 1;
}

s32 Collider_ResetTrisOC(PlayState* play, Collider* col) {
    ColliderTrisElement* trisElem;
    ColliderTris* tris = (ColliderTris*)col;

    Collider_ResetOCBase(play, &tris->base);
    for (trisElem = tris->elements; trisElem < &tris->elements[tris->count]; trisElem++) {
        Collider_ResetTrisElementOC(play, trisElem);
    }
    return 1;
}

s32 FUN_0020f6d0(PlayState* play, Collider* col) {
    ColliderCylinder* cyl = (ColliderCylinder*)col;

    Collider_ResetATBase(play, &cyl->base);
    Collider_ResetATElement(play, &cyl->elem);
    return 1;
}

s32 FUN_0034eebc(PlayState* play, Collider* col) {
    ColliderCylinder* cyl = (ColliderCylinder*)col;

    Collider_ResetATBase(play, &cyl->base);
    Collider_ResetATElement(play, &cyl->elem);
    return 1;
}

s32 FUN_0034eef0(PlayState* play, Collider* col) {
    ColliderCylinder* cyl = (ColliderCylinder*)col;

    Collider_ResetOCBase(play, &cyl->base);
    Collider_ResetOCElement(play, &cyl->elem);
    return 1;
}

s32 FUN_0038c228(PlayState* play, Collider* col) {
    ColliderCylinder* cyl = (ColliderCylinder*)col;

    Collider_ResetOCBase(play, &cyl->base);
    Collider_ResetOCElement(play, &cyl->elem);
    return 1;
}

s32 FUN_0038c260(PlayState* play, Collider* col) {
    ColliderCylinder* cyl = (ColliderCylinder*)col;

    Collider_ResetOCBase(play, &cyl->base);
    Collider_ResetOCElement(play, &cyl->elem);
    return 1;
}

s32 Collider_QuadSetNearestAC(PlayState* play, ColliderQuad* quad, Vec3f* hitPos) {
    f32 acDist;
    Vec3f dcMid;

    if (!(quad->elem.atElemFlags & ATELEM_NEAREST)) {
        return 1;
    }
    Math_Vec3s_ToVec3f(&dcMid, &quad->dim.dcMid);
    acDist = Math3D_Vec3fDistSq(&dcMid, hitPos);
    if (acDist < quad->dim.acDist) {
        quad->dim.acDist = acDist;
        if (quad->elem.atHit != NULL) {
            Collider_ResetACBase(play, quad->elem.atHit);
        }
        if (quad->elem.atHitElem != NULL) {
            Collider_ResetACElement(play, quad->elem.atHitElem);
        }
        return 1;
    } else {
        return 0;
    }
}

static f32 sDamageMultipliers[] = {
    0.0f, 1.0f, 2.0f, 0.5f, 0.25f, 3.0f, 4.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

static s32 CollisionCheck_GetElementATDamage(Collider* atCol, ColliderElement* atElem, Collider* acCol,
                                             ColliderElement* acElem) {
    if ((atCol->actor != NULL) && (atCol->actor->id == ACTOR_EN_BOM) && (acCol->actor != NULL) &&
        (acCol->actor->id == ACTOR_PLAYER)) {
        return 8;
    }
    return atElem->atDmgInfo.damage;
}

static f32 CollisionCheck_GetDamageAndEffectOnElementAC(Collider* atCol, ColliderElement* atElem, Collider* acCol,
                                                        ColliderElement* acElem, u32* effect) {
    f32 damage;

    *effect = 0;
    damage = CollisionCheck_GetElementATDamage(atCol, atElem, acCol, acElem);

    if (acCol->actor->colChkInfo.damageTable != NULL) {
        u32 dmgFlags = atElem->atDmgInfo.dmgFlags;
        s32 i;

        for (i = 0; i < ARRAY_COUNT(acCol->actor->colChkInfo.damageTable->table); i++) {
            if (dmgFlags == 1) {
                break;
            }
            dmgFlags >>= 1;
        }

        damage *= sDamageMultipliers[acCol->actor->colChkInfo.damageTable->table[i] & 0xF];
        *effect = (acCol->actor->colChkInfo.damageTable->table[i] >> 4) & 0xF;
    }
    return damage;
}

static f32 CollisionCheck_ApplyElementATDefense(f32 damage, ColliderElement* acElem) {
    f32 finalDamage = damage - acElem->acDmgInfo.defense;

    return finalDamage;
}

static void CollisionCheck_SetBounce(Collider* at, Collider* ac) {
    at->atFlags |= AT_BOUNCED;
    ac->acFlags |= AC_BOUNCED;
}

s32 CollisionCheck_SetATvsAC(PlayState* play, Collider* atCol, ColliderElement* atElem, Vec3f* atPos, Collider* acCol,
                             ColliderElement* acElem, Vec3f* acPos, Vec3f* hitPos) {
    f32 damage;
    u32 effect;

    if (CollisionCheck_GetElementATDamage(atCol, atElem, acCol, acElem) != 0) {
        damage = CollisionCheck_GetDamageAndEffectOnElementAC(atCol, atElem, acCol, acElem, &effect);
        if (damage < 1.0f) {
            if (effect == 0) {
                return 0;
            }
        } else if ((CollisionCheck_ApplyElementATDefense(damage, acElem) < 1.0f) && (effect == 0)) {
            return 0;
        }
    }
    if ((acCol->acFlags & AC_HARD) && (atCol->actor != NULL) && (acCol->actor != NULL)) {
        CollisionCheck_SetBounce(atCol, acCol);
    }
    if (!(acElem->acElemFlags & ACELEM_NO_AT_INFO)) {
        atCol->atFlags |= AT_HIT;
        atCol->at = acCol->actor;
        atElem->atElemFlags |= ATELEM_HIT;
        atElem->atHitElem = acElem;
        atElem->atHit = acCol;
        if (!(atElem->acElemFlags & ACELEM_HIT)) {
            atElem->acDmgInfo.hitPos.x = hitPos->x;
            atElem->acDmgInfo.hitPos.y = hitPos->y;
            atElem->acDmgInfo.hitPos.z = hitPos->z;
        }
        if (atCol->actor != NULL) {
            atCol->actor->colChkInfo.atHitEffect = acElem->acDmgInfo.effect;
        }
    }
    if (!(atElem->ocElemFlags & OCELEM_UNK2)) {
        acCol->acFlags |= AC_HIT;
        acCol->ac = atCol->actor;
        acElem->acElemFlags |= ACELEM_HIT;
        acElem->acHit = atCol;
        acElem->acHitElem = atElem;
        if (acCol->actor != NULL) {
            acCol->actor->colChkInfo.acHitEffect = atElem->atDmgInfo.effect;
        }
        acElem->acDmgInfo.hitPos.x = hitPos->x;
        acElem->acDmgInfo.hitPos.y = hitPos->y;
        acElem->acDmgInfo.hitPos.z = hitPos->z;
    }
    if (!(atElem->atElemFlags & ATELEM_AT_HITMARK) && (acCol->colMaterial != COL_MATERIAL_METAL) &&
        (acCol->colMaterial != COL_MATERIAL_WOOD) && (acCol->colMaterial != COL_MATERIAL_HARD)) {
        acElem->acElemFlags |= ACELEM_DRAW_HITMARK;
    } else {
        CollisionCheck_HitEffects(play, atCol, atElem, acCol, acElem, hitPos);
        atElem->atElemFlags |= ATELEM_DREW_HITMARK;
    }
    return 1;
}

void CollisionCheck_OC_SphereVsSphere(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol,
                                      Collider* rightCol) {
    ColliderSphere* leftSph = (ColliderSphere*)leftCol;
    ColliderSphere* rightSph = (ColliderSphere*)rightCol;
    f32 overlapSize;

    if ((leftSph->base.ocFlags1 & OCELEM_ON) && (leftSph->elem.ocElemFlags & OCELEM_ON) &&
        (rightSph->base.ocFlags1 & OCELEM_ON) && (rightSph->elem.ocElemFlags & OCELEM_ON)) {
        if (Math3D_SphVsSphOverlap(&leftSph->dim.worldSphere, &rightSph->dim.worldSphere, &overlapSize)) {
            Vec3f leftPos;
            Vec3f rightPos;

            Math_Vec3f_Copy(&leftPos, &leftSph->dim.worldSphere.center);
            Math_Vec3f_Copy(&rightPos, &rightSph->dim.worldSphere.center);
            CollisionCheck_SetOCvsOC(play, &leftSph->base, &leftSph->elem, &leftPos, &rightSph->base, &rightSph->elem,
                                     &rightPos, overlapSize);
        }
    }
}

void Collider_SetTrisVertices(ColliderTris* tris, s32 elemIndex, Vec3f* a, Vec3f* b, Vec3f* c) {
    ColliderTrisElement* trisElem = &tris->elements[elemIndex];
    f32 nx;
    f32 ny;
    f32 nz;
    f32 originDist;

    Math_Vec3f_Copy(&trisElem->dim.vtx[0], a);
    Math_Vec3f_Copy(&trisElem->dim.vtx[1], b);
    Math_Vec3f_Copy(&trisElem->dim.vtx[2], c);
    Math3D_DefPlane(a, b, c, &nx, &ny, &nz, &originDist);
    CopyF32(&trisElem->dim.plane.normal.x, &nx);
    CopyF32(&trisElem->dim.plane.normal.y, &ny);
    CopyF32(&trisElem->dim.plane.normal.z, &nz);
    CopyF32(&trisElem->dim.plane.originDist, &originDist);
}

void Collider_UpdateCylinder(Actor* actor, ColliderCylinder* cyl) {
    CopyF32(&cyl->dim.pos.x, &actor->world.pos.x);
    CopyF32(&cyl->dim.pos.y, &actor->world.pos.y);
    CopyF32(&cyl->dim.pos.z, &actor->world.pos.z);
}

static void Collider_SetQuadMidpoints(ColliderQuadDim* dim) {
    dim->dcMid.x = (dim->quad[2].x + dim->quad[3].x) * 0.5f;
    dim->dcMid.y = (dim->quad[2].y + dim->quad[3].y) * 0.5f;
    dim->dcMid.z = (dim->quad[2].z + dim->quad[3].z) * 0.5f;
    dim->baMid.x = (dim->quad[0].x + dim->quad[1].x) * 0.5f;
    dim->baMid.y = (dim->quad[0].y + dim->quad[1].y) * 0.5f;
    dim->baMid.z = (dim->quad[0].z + dim->quad[1].z) * 0.5f;
}

void Collider_SetQuadVertices(ColliderQuad* quad, Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d) {
    Math_Vec3f_Copy(&quad->dim.quad[2], c);
    Math_Vec3f_Copy(&quad->dim.quad[3], d);
    Math_Vec3f_Copy(&quad->dim.quad[0], a);
    Math_Vec3f_Copy(&quad->dim.quad[1], b);
    Collider_SetQuadMidpoints(&quad->dim);
}

void FUN_0014e4ec(PlayState* play, CollisionCheckContext* colChkCtx) {
    colChkCtx->unk_29C = 0;
}

void FUN_001743c0(PlayState* play, CollisionCheckContext* colChkCtx) {
    colChkCtx->sacFlags = 0;
    CollisionCheck_ClearContext(play, colChkCtx);
}

void CollisionCheck_ClearContext(PlayState* play, CollisionCheckContext* colChkCtx) {
    Collider** colP;
    OcLine** lineP;
    s32 i;

    if (colChkCtx->sacFlags & SAC_ON) {
        return;
    }

    colChkCtx->colATCount = 0;
    colChkCtx->colACCount = 0;
    colChkCtx->colOCCount = 0;
    colChkCtx->colLineCount = 0;
    colChkCtx->unk_29C = 0;

    for (colP = &colChkCtx->colAT[0]; colP < &colChkCtx->colAT[ARRAY_COUNT(colChkCtx->colAT)]; colP++) {
        *colP = NULL;
    }

    for (colP = &colChkCtx->colAC[0]; colP < &colChkCtx->colAC[ARRAY_COUNT(colChkCtx->colAC)]; colP++) {
        *colP = NULL;
    }

    for (colP = &colChkCtx->colOC[0]; colP < &colChkCtx->colOC[ARRAY_COUNT(colChkCtx->colOC)]; colP++) {
        *colP = NULL;
    }

    for (lineP = &colChkCtx->colLine[0]; lineP < &colChkCtx->colLine[ARRAY_COUNT(colChkCtx->colLine)]; lineP++) {
        *lineP = NULL;
    }

    for (i = 0; i < ARRAY_COUNT(colChkCtx->unk_2A0); i++) {
        colChkCtx->unk_2A0[i].at = NULL;
        colChkCtx->unk_2A0[i].ac = NULL;
    }
}

void CollisionCheck_RedBloodUnused(PlayState* play, Collider* col, Vec3f* v) {
    FUN_004745cc(play, v);
}

// 0x4F0404: the body of mm's CollisionCheck_RedBlood.
void FUN_004f0404(PlayState* play, Collider* col, Vec3f* v) {
    FUN_004745cc(play, v);
}

#ifdef NON_MATCHING
// mm's CollisionCheck_ApplyDamage. 43 words off: the registers of the collider's actor and of the attacker (0x508E1C).
void FUN_00508e18(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col, ColliderElement* elem) {
    f32 damage;
    f32 finalDamage = 0.0f;
    Collider* atCol;
    ColliderElement* atElem;
    u32 effect;

    if ((col->actor == NULL) || !(col->acFlags & AC_HIT)) {
        return;
    }
    if (!(elem->acElemFlags & ACELEM_HIT) || (elem->acElemFlags & ACELEM_NO_DAMAGE)) {
        return;
    }

    atCol = elem->acHit;
    atElem = elem->acHitElem;

    if ((atCol != NULL) && (atElem != NULL) && (col != NULL) && (elem != NULL)) {
        damage = CollisionCheck_GetDamageAndEffectOnElementAC(atCol, atElem, col, elem, &effect);

        if (CollisionCheck_GetElementATDamage(atCol, atElem, col, elem) != 0) {
            if (damage < 1.0f) {
                finalDamage = 0.0f;
                if (effect == 0) {
                    return;
                }
            } else {
                finalDamage = CollisionCheck_ApplyElementATDefense(damage, elem);
                if ((finalDamage < 1.0f) && (effect == 0)) {
                    return;
                }
            }
        }
        if (col->actor->colChkInfo.damageTable != NULL) {
            col->actor->colChkInfo.damageEffect = effect;
        }
        if (!(col->acFlags & AC_HARD) || ((col->acFlags & AC_HARD) && (atElem->atDmgInfo.dmgFlags == 0x20000000))) {
            if (col->actor->colChkInfo.damage < finalDamage) {
                col->actor->colChkInfo.damage = finalDamage;
            }
        }
    }
}
#endif
}

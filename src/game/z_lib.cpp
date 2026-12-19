/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0),
 * commit 3a4fc4f9f99711d7935be6e21956f01e4fb8566b, src/game/z_lib.cpp.
 * Function bodies unchanged: Math_Vec3f_Copy, Math_Vec3s_ToVec3f; Math_Vec3f_DistXZ and Math_Vec3f_Yaw
 * from include/z3Dmath.hpp, where they are inline; Math_Vec3f_Yaw calls Math_Atan2S_XY, MM3D's callee there
 * (0x1BEEE0) and the N64 game's.
 * From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_lib.c, bodies
 * unchanged: Math_Vec3f_Pitch and every function after it in this file, except FUN_003b6144,
 * which stores through s16 (MM3D sign-extends the value there and not in FUN_003b615c), and Math_Vec3f_StepTo, whose
 * speed MM3D scales by 2/3 for 30 frames a second. Math_ApproachZeroF scales scale and maxStep by 2/3 as well (MM3D's),
 * and when the value is under 1e-5 the step is the whole value, as in MM3D's Math_SmoothStepToF. Math_ApproachF
 * (NON_MATCHING) does the same with the difference to the target (in a local, diff, where mm computes the step
 * directly).
 * Lib_SegmentedToVirtual: mm returns SEGMENTED_TO_K0(ptr); MM3D has no segments and returns ptr. The game has no
 * call to it: armlink inlined each one as a NOP, and the build does the same (symbols/removed.csv).
 * Math_SmoothStepToS: MM3D scales minStep, step and the step taken for 30 frames a second (STEP_30FPS) where mm
 * uses them as they are; the clamps still assign step and -step unscaled.
 * FUN_001f7488 is mm's Rand_S16Offset with base and range scaled by 1.5 and rounded (MM3D's 30 frames a second);
 * named by address, as a second Rand_S16Offset. */
#include "global.h"

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

f32 Math_Vec3f_DistXZ(Vec3f* a, Vec3f* b) {
    f32 dx = b->x - a->x;
    f32 dz = b->z - a->z;

    return __sqrtf(SQ(dx) + SQ(dz));
}

s16 Math_Vec3f_Yaw(Vec3f* a, Vec3f* b) {
    f32 dx = b->x - a->x;
    f32 dz = b->z - a->z;

    return Math_Atan2S_XY(dz, dx);
}

s16 Math_Vec3f_Pitch(Vec3f* a, Vec3f* b) {
    return Math_Atan2S_XY(Math_Vec3f_DistXZ(a, b), a->y - b->y);
}

void Math_Vec3f_Copy(Vec3f* dest, Vec3f* src) {
    *dest = *src;
}

void Math_Vec3s_ToVec3f(Vec3f* dest, Vec3s* src) {
    dest->x = static_cast<f32>(src->x);
    dest->y = static_cast<f32>(src->y);
    dest->z = static_cast<f32>(src->z);
}

s16 Rand_S16Offset(s16 base, s16 range) {
    return (s16)(Rand_ZeroOne() * range) + base;
}

void Math_Vec3s_Copy(Vec3s* dest, Vec3s* src) {
    s16 x = src->x;
    s16 y = src->y;
    s16 z = src->z;

    dest->x = x;
    dest->y = y;
    dest->z = z;
}

void FUN_001ee1dc(Vec3f* l, Vec3f* r, Vec3f* dest) {
    dest->x = l->x + r->x;
    dest->y = l->y + r->y;
    dest->z = l->z + r->z;
}

void Math_Vec3f_Diff(Vec3f* l, Vec3f* r, Vec3f* dest) {
    dest->x = l->x - r->x;
    dest->y = l->y - r->y;
    dest->z = l->z - r->z;
}

void Math_Vec3f_Scale(Vec3f* vec, f32 scale) {
    vec->x *= scale;
    vec->y *= scale;
    vec->z *= scale;
}

void Math_Vec3f_ScaleAndStore(Vec3f* vec, f32 scale, Vec3f* dest) {
    dest->x = vec->x * scale;
    dest->y = vec->y * scale;
    dest->z = vec->z * scale;
}

void Math_Vec3f_Lerp(Vec3f* a, Vec3f* b, f32 t, Vec3f* dest) {
    dest->x = (b->x - a->x) * t + a->x;
    dest->y = (b->y - a->y) * t + a->y;
    dest->z = (b->z - a->z) * t + a->z;
}

void FUN_0020cb54(Vec3f* a, Vec3f* b, f32 scale, Vec3f* dest) {
    dest->x = b->x * scale + a->x;
    dest->y = b->y * scale + a->y;
    dest->z = b->z * scale + a->z;
}

void Math_Vec3f_AddRand(Vec3f* orig, f32 scale, Vec3f* dest) {
    dest->x = Rand_CenteredFloat(scale) + orig->x;
    dest->y = Rand_CenteredFloat(scale) + orig->y;
    dest->z = Rand_CenteredFloat(scale) + orig->z;
}

void Math_Vec3f_DistXYZAndStoreNormDiff(Vec3f* a, Vec3f* b, f32 scale, Vec3f* dest) {
    f32 diff = Math_Vec3f_DistXYZAndStoreDiff(a, b, dest);
    f32 normScale;

    if (diff == 0) {
        return;
    }

    normScale = scale / diff;

    dest->x *= normScale;
    dest->y *= normScale;
    dest->z *= normScale;
}

f32 Math_Vec3f_DistXYZ(Vec3f* a, Vec3f* b) {
    Vec3f diff;
    Math_Vec3f_Diff(b, a, &diff);
    return sqrtf(SQXYZ(diff));
}

f32 Math_Vec3f_DistXYZAndStoreDiff(Vec3f* a, Vec3f* b, Vec3f* dest) {
    Math_Vec3f_Diff(b, a, dest);
    return sqrtf(SQ(dest->x) + SQ(dest->y) + SQ(dest->z));
}

#ifdef NON_MATCHING
// 28 words off.
f32 Math_Vec3f_StepTo(Vec3f* start, Vec3f* target, f32 speed) {
    Vec3f diff;
    f32 f2;
    f32 f0;

    speed = speed * 2.0f / 3.0f;
    Math_Vec3f_Diff(target, start, &diff);
    f0 = Math3D_Vec3fMagnitude(&diff);
    if (speed < f0) {
        f2 = speed / f0;
        f0 -= speed;
        start->x += f2 * diff.x;
        start->y += f2 * diff.y;
        start->z += f2 * diff.z;
    } else {
        Math_Vec3f_Copy(start, target);
        f0 = 0.0f;
    }

    return f0;
}
#endif

// mm's Math_ApproachF without its `*pValue != target` test (functions.csv's candidate): it steps by the
// clamped difference every time.
void FUN_00517744(f32* pValue, f32 target, f32 scale, f32 maxStep) {
    f32 step = (target - *pValue) * scale;

    if (step > maxStep) {
        step = maxStep;
    }
    if (step < -maxStep) {
        step = -maxStep;
    }
    *pValue += step;
}

f32 FUN_0044a750(Vec3f* a, Vec3f* b) {
    return b->y - a->y;
}

void FUN_00371554(u8* ptr, InitChainEntry* ichain) {
    *(u8*)(ptr + ichain->offset) = (u8)(ichain->value);
}

void FUN_00371568(u8* ptr, InitChainEntry* ichain) {
    *(u8*)(ptr + ichain->offset) = (u8)(ichain->value);
}

void FUN_003b6144(u8* ptr, InitChainEntry* ichain) {
    *(s16*)(ptr + ichain->offset) = (s16)(ichain->value);
}

void FUN_003b615c(u8* ptr, InitChainEntry* ichain) {
    *(u16*)(ptr + ichain->offset) = (u16)(ichain->value);
}

void FUN_0032ffdc(u8* ptr, InitChainEntry* ichain) {
    *(u32*)(ptr + ichain->offset) = (u32)(ichain->value);
}

void FUN_00330010(u8* ptr, InitChainEntry* ichain) {
    *(u32*)(ptr + ichain->offset) = (u32)(ichain->value);
}

void IChain_Apply_f32(u8* ptr, InitChainEntry* ichain) {
    *(f32*)(ptr + ichain->offset) = (f32)(ichain->value);
}

void IChain_Apply_f32div1000(u8* ptr, InitChainEntry* ichain) {
    *(f32*)(ptr + ichain->offset) = (f32)(ichain->value) / 1000;
}

void IChain_Apply_Vec3f(u8* ptr, InitChainEntry* ichain) {
    Vec3f* v0 = (Vec3f*)(ptr + ichain->offset);
    f32 f0 = (f32)(ichain->value);

    v0->z = f0;
    v0->y = f0;
    v0->x = f0;
}

void IChain_Apply_Vec3fdiv1000(u8* ptr, InitChainEntry* ichain) {
    Vec3f* v0 = (Vec3f*)(ptr + ichain->offset);
    f32 f0 = (f32)(ichain->value) / 1000;

    v0->z = f0;
    v0->y = f0;
    v0->x = f0;
}

void IChain_Apply_Vec3s(u8* ptr, InitChainEntry* ichain) {
    Vec3s* v0 = (Vec3s*)(ptr + ichain->offset);
    s16 v1 = (s16)(ichain->value);

    v0->z = v1;
    v0->y = v1;
    v0->x = v1;
}

void Color_RGBA8_Copy(Color_RGBA8* dst, Color_RGBA8* src) {
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}

void Color_RGB8_Lerp(Color_RGB8* from, Color_RGB8* to, f32 lerp, Color_RGB8* dst) {
    f32 aF;

    aF = from->r;
    dst->r = aF + (to->r - aF) * lerp;
    aF = from->g;
    dst->g = aF + (to->g - aF) * lerp;
    aF = from->b;
    dst->b = aF + (to->b - aF) * lerp;
}

void* Lib_MemSet(void* buffer, s32 value, size_t size) {
    u8* v0;
    s32 i;

    if (value == 0) {
        bzero(buffer, size);

        return buffer;
    }

    for (v0 = (u8*)buffer, i = size; i > 0; i--) {
        *v0++ = value;
    }

    return buffer;
}

void* Lib_SegmentedToVirtual(void* ptr) {
    return ptr;
}

void Math_ApproachZeroF(f32* pValue, f32 scale, f32 maxStep) {
    f32 step;

    scale = scale * 2.0f / 3.0f;
    maxStep = maxStep * 2.0f / 3.0f;

    step = *pValue * scale;
    if (fabsf(*pValue) < 1e-5f) {
        step = *pValue;
    }

    if (step > maxStep) {
        step = maxStep;
    } else if (step < -maxStep) {
        step = -maxStep;
    }
    *pValue -= step;
}

#ifdef NON_MATCHING
// 4 words off: the game holds 2.0f in s6 and 1/3 in s5, armcc the other way round.
void Math_ApproachF(f32* pValue, f32 target, f32 scale, f32 maxStep) {
    f32 diff;
    f32 step;

    if (*pValue != target) {
        diff = target - *pValue;
        scale = scale * 2.0f / 3.0f;
        maxStep = maxStep * 2.0f / 3.0f;

        step = diff * scale;
        if (fabsf(diff) < 1e-5f) {
            step = diff;
        }

        if (step > maxStep) {
            step = maxStep;
        } else if (step < -maxStep) {
            step = -maxStep;
        }
        *pValue += step;
    }
}
#endif

void Lib_Vec3f_TranslateAndRotateY(Vec3f* translation, s16 rotAngle, Vec3f* src, Vec3f* dst) {
    f32 cos;
    f32 sin;

    cos = Math_CosS(rotAngle);
    sin = Math_SinS(rotAngle);
    dst->x = translation->x + (src->x * cos + src->z * sin);
    dst->y = translation->y + src->y;
    dst->z = translation->z + (src->z * cos - src->x * sin);
}

s16 Math_SmoothStepToS(s16* pValue, s16 target, s16 scale, s16 step, s16 minStep) {
    s16 stepSize = 0;
    s16 diff = target - *pValue;

    if (*pValue != target) {
        stepSize = diff / scale;

        if ((stepSize > STEP_30FPS(minStep)) || (stepSize < STEP_30FPS(-minStep))) {
            if (stepSize > STEP_30FPS(step)) {
                stepSize = step;
            }

            if (stepSize < STEP_30FPS(-step)) {
                stepSize = -step;
            }

            *pValue += STEP_30FPS(stepSize);
        } else {
            if (diff >= 0) {
                *pValue += STEP_30FPS(minStep);

                if ((s16)(target - *pValue) <= 0) {
                    *pValue = target;
                }
            } else {
                *pValue -= STEP_30FPS(minStep);

                if ((s16)(target - *pValue) >= 0) {
                    *pValue = target;
                }
            }
        }
    }

    return diff;
}

// mm's Rand_S16Offset with base and range scaled by 1.5 and rounded, for 30 frames a second.
s16 FUN_001f7488(s16 base, s16 range) {
    return (s16)(Rand_ZeroOne() * (s32)(range * 3.0f / 2.0f + 0.5f)) + (s32)(base * 3.0f / 2.0f + 0.5f);
}

#ifdef NON_MATCHING
// 8 words off. MM3D scales maxStep and the step taken by 2/3 (STEP_30FPS). armcc loads 2.0 into s1 and 1/3 into s2;
// the game loads 2.0 into s2 and 1/3 into s1 (as in Math_StepToS, z_lib_6.cpp). With mm's returns kept, armcc
// stores in each branch (35 off).
void Math_ApproachS(s16* pValue, s16 target, s16 scale, s16 maxStep) {
    s16 diff = target - *pValue;
    diff /= scale;

    maxStep = STEP_30FPS(maxStep);

    if (diff > maxStep) {
        *pValue += maxStep;
    } else if (diff < -maxStep) {
        *pValue -= maxStep;
    } else {
        *pValue += STEP_30FPS(diff);
    }
}
#endif
}

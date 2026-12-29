// Common macros. SQ and ABS are from zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997,
// include/macros.hpp; the N64 decompilations define them the same way.
#ifndef MM3D_MACROS_H
#define MM3D_MACROS_H

#define SQ(x) ((x) * (x))
#define ABS(x) ((x) >= 0 ? (x) : -(x))
// From zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997, include/ichain.hpp.
#define OFFSETOF(structure, member) ((size_t)&(((structure*)0)->member))
// From zeldaret/mm (CC0-1.0), include/macros.h.
// zeldaret/mm's IS_ZERO, with MM3D's threshold: 0.0001f, where the N64 game has 0.008f
// (Math3D_LineClosestToPoint's literal pool, docs/oot3d_shared.md).
#define IS_ZERO(f) (fabsf(f) < 0.0001f)
// From zeldaret/mm (CC0-1.0), include/macros.h.
// mm marks a switch case that falls through; armcc has no attribute for it.
#define FALLTHROUGH ((void)0)
// float.h's, which the N64 decompilation includes.
#define FLT_MAX 3.40282347e+38f
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/macros.h.
#define DECR(x) ((x) == 0 ? 0 : --(x))
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))
#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))
#define CLAMP_MAX(x, max) ((x) > (max) ? (max) : (x))
#define CLAMP_MIN(x, min) ((x) < (min) ? (min) : (x))
#define SWAP(type, a, b)  \
    {                     \
        type _temp = (a); \
        (a) = (b);        \
        (b) = _temp;      \
    }                     \
    (void)0
// From zeldaret/mm (CC0-1.0), include/z64math.h.
#define ABS_ALT(x) ((x) < 0 ? -(x) : (x))
// A time of day as the save holds it; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/macros.h.
#define CLOCK_TIME(hr, min) (s32)(((hr) * 60 + (min)) * 0x10000 / (24 * 60))
#define TIME_TO_HOURS_F(time) ((time) * (24.0f / 0x10000))
#define TIME_TO_MINUTES_F(time) ((time) * ((24.0f * 60.0f) / 0x10000))
#define CHECK_FLAG_ALL(flags, mask) (((flags) & (mask)) == (mask))
#define BINANG_ADD(a, b) ((s16)(a + b))
#define TRUNCF_BINANG(f) (s16)(s32)(f)
#define DEG_TO_BINANG(degrees) TRUNCF_BINANG((degrees) * (0x8000 / 180.0f))
#define DEG_TO_BINANG_ALT(degrees) TRUNCF_BINANG(((degrees) / 180.0f) * 0x8000)
#define DEG_TO_BINANG_ALT2(degrees) TRUNCF_BINANG(((degrees) * 0x10000) / 360.0f)
#define BINANG_TO_DEG(binang) ((f32)(binang) * (180.0f / 0x8000))
#define DEG_TO_BINANG_ALT3(degrees) ((degrees) * (0x8000 / 180.0f))
#define BINANG_SUB(a, b) ((s16)(a - b))
#define BINANG_ROT180(angle) ((s16)(angle + 0x8000))
#define DOTXYZ(vec1, vec2) ((vec1.x) * (vec2.x) + (vec1.y) * (vec2.y) + (vec1.z) * (vec2.z))
#define SQXYZ(vec) ((vec).x * (vec).x + (vec).y * (vec).y + (vec).z * (vec).z)
#define SQXZ(vec) ((vec).x * (vec).x + (vec).z * (vec).z)
// mm's step per frame at 20 frames a second as MM3D's at 30: x * 2 / 3, rounded half away from zero.
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

#endif

// Vectors, planes and lines. The N64 game's z64math.h, as far as MM3D needs it.
#ifndef MM3D_Z3DMATH_H
#define MM3D_Z3DMATH_H

#include "types.h"

typedef struct Vec3f {
    /* 0x0 */ float x;
    /* 0x4 */ float y;
    /* 0x8 */ float z;
} Vec3f; // size = 0xC

// mm's MtxF, which is 4x4 there; MM3D's has three rows (DynaPolyActor_UpdateCarriedActorPos's 0x30-byte locals).
typedef struct MtxF {
    /* 0x00 */ f32 mf[3][4];
} MtxF; // size = 0x30

#ifdef __cplusplus
// A Vec3f built by a constructor. MM3D's function-local static vectors are built at run time on first use, behind
// C++'s guard (__cxa_guard_acquire, 0x303484), where mm's are constant data; armcc does that only for a static
// with a constructor, so those statics are written `static Vec3fCtor sName(x, y, z);` (docs/compiler.md,
// Function-local statics). It converts to Vec3f* like a Vec3f.
struct Vec3fCtor : Vec3f {
    Vec3fCtor(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

// 2x3 and 3x4 float matrices with constructors; the names are placeholders. Each Identity() builds its matrix on first
// use behind C++'s guard, a COMDAT static (docs/compiler.md, Function-local statics): Matrix2x3's at 0x7CDB98 (guard
// 0x6B0AB4), Mtx34's at 0x7CDBD4 (guard 0x6B0ABC). The layouts have a second 3x4 one of their own
// (UiLayout_IdentityMtx, include/grezzo/class_0063ab30.h).
struct Matrix2x3 {
    f32 m[2][3];

    Matrix2x3(f32 m00, f32 m01, f32 m02, f32 m10, f32 m11, f32 m12) {
        m[0][0] = m00;
        m[0][1] = m01;
        m[0][2] = m02;
        m[1][0] = m10;
        m[1][1] = m11;
        m[1][2] = m12;
    }
    static const Matrix2x3& Identity() {
        static const Matrix2x3 sIdentity(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
        return sIdentity;
    }
};

// MM3D's MTX34Copy (dest first).
extern "C" void FUN_001fe8a0(MtxF* dest, const MtxF* src); // 0x1FE8A0
extern "C" void FUN_00224540(Vec3f* dest, MtxF* mtx,
                             Vec3f* src); // 0x224540 (Matrix_MultVec3f on a matrix of the caller's)

// The copy constructors are inline: a draw that starts from a copy of the actor's matrix calls FUN_001fe8a0 with the
// local as its destination first (docs/compiler.md, Matrix copies).
struct Mtx34 : public MtxF {
    Mtx34(const MtxF& src) {
        FUN_001fe8a0(this, &src);
    }
    Mtx34(const Mtx34& src) {
        FUN_001fe8a0(this, &src);
    }

    Mtx34(f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23) {
        mf[0][0] = m00;
        mf[0][1] = m01;
        mf[0][2] = m02;
        mf[0][3] = m03;
        mf[1][0] = m10;
        mf[1][1] = m11;
        mf[1][2] = m12;
        mf[1][3] = m13;
        mf[2][0] = m20;
        mf[2][1] = m21;
        mf[2][2] = m22;
        mf[2][3] = m23;
    }
    static const Mtx34& Identity() {
        static const Mtx34 sIdentity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
        return sIdentity;
    }
};

// A 4x4 float matrix, whose copy constructor is inline too. The name is a placeholder. Its Identity() builds its
// matrix on first use at 0x7CDC04 (guard 0x6B0AC0).
struct Mtx44;
extern "C" void FUN_00137e98(Mtx44* dest, const Mtx44* src); // 0x137E98: copies src to dest unless they are the same
struct Mtx44 {
    /* 0x00 */ f32 m[4][4];

    Mtx44() {
    }
    Mtx44(const Mtx44& src) {
        FUN_00137e98(this, &src);
    }
    Mtx44(f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23,
          f32 m30, f32 m31, f32 m32, f32 m33) {
        m[0][0] = m00;
        m[0][1] = m01;
        m[0][2] = m02;
        m[0][3] = m03;
        m[1][0] = m10;
        m[1][1] = m11;
        m[1][2] = m12;
        m[1][3] = m13;
        m[2][0] = m20;
        m[2][1] = m21;
        m[2][2] = m22;
        m[2][3] = m23;
        m[3][0] = m30;
        m[3][1] = m31;
        m[3][2] = m32;
        m[3][3] = m33;
    }
    static const Mtx44& Identity() {
        static const Mtx44 sIdentity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                     0.0f, 1.0f);
        return sIdentity;
    }
}; // size = 0x40
#endif

// zeldaret/mm's z64math.h: an x and a z.
typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 z;
} Vec2f; // size = 0x8

// A distance and an angle (zeldaret/mm's z64math.h).
typedef struct VecPolarS {
    /* 0x0 */ s16 distance;
    /* 0x2 */ s16 angle;
} VecPolarS; // size = 0x4

typedef struct Vec3s {
    /* 0x0 */ int16_t x;
    /* 0x2 */ int16_t y;
    /* 0x4 */ int16_t z;
} Vec3s; // size = 0x6

// Two angles (zeldaret/mm's z64math.h).
typedef struct Vec2s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 z;
} Vec2s; // size = 0x4

typedef struct Vec3us {
    /* 0x0 */ u16 x;
    /* 0x2 */ u16 y;
    /* 0x4 */ u16 z;
} Vec3us; // size = 0x6

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
typedef struct Vec3i {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
    /* 0x8 */ s32 z;
} Vec3i; // size = 0xC

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
typedef struct Plane {
    /* 0x0 */ Vec3f normal;
    /* 0xC */ float originDist;
} Plane; // size = 0x10

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
typedef struct InfiniteLine {
    /* 0x00 */ Vec3f point;
    /* 0x0C */ Vec3f dir;
} InfiniteLine; // size = 0x18

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
typedef struct Linef {
    /* 0x00 */ Vec3f a;
    /* 0x0C */ Vec3f b;
} Linef; // size = 0x18

// A position and a rotation (Actor.home, world and shape's focus; Camera.focalActorPosRot).
typedef struct PosRot {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3s rot;
} PosRot; // size = 0x14

typedef struct TriNorm {
    /* 0x00 */ Vec3f vtx[3];
    /* 0x24 */ Plane plane;
} TriNorm; // size = 0x34

// The 3DS games' float forms of mm's Cylinder16 and Sphere16; Cylinderf from zeldaret/oot3d (CC0-1.0),
// commit 3a4fc4f9f997, include/z3Dmath.hpp. Math3D_SphVsCylOverlap reads the sphere's radius at +0xC.
typedef struct Cylinderf {
    /* 0x00 */ f32 radius;
    /* 0x04 */ f32 height;
    /* 0x08 */ f32 yShift;
    /* 0x0C */ Vec3f pos;
} Cylinderf; // size = 0x18

typedef struct Spheref {
    /* 0x00 */ Vec3f center;
    /* 0x0C */ f32 radius;
} Spheref; // size = 0x10

// A point seen from another (OLib_Vec3fDiffToVecGeo): pitch is the elevation, so positive is above.
typedef struct VecGeo {
    /* 0x0 */ float r;
    /* 0x4 */ int16_t pitch;
    /* 0x6 */ int16_t yaw;
} VecGeo; // size = 0x8

// zeldaret/mm (CC0-1.0), include/z64math.h: VecSph and VecGeo are one struct.
typedef VecGeo VecSph;

// One entry of the 256-entry table Math_SinU and Math_CosU read (0x62F680), for the angle's top byte: the sine
// and cosine there, and the step each takes per unit of the angle's low byte over 256.
typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
    /* 0x8 */ f32 sinStep;
    /* 0xC */ f32 cosStep;
} SinCosEntry; // size = 0x10

#ifdef __cplusplus
extern "C" {
#endif
extern SinCosEntry D_0062F680[]; // 0x62F680: the sine and cosine table (Math_SinU, Math_CosU)
#ifdef __cplusplus
}
#endif

#define MTXMODE_NEW 0   // mm's: a matrix function's mode that starts from the identity
#define MTXMODE_APPLY 1 // mm's: a matrix function's mode that applies to the matrix

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
#define VEC3F_LERPIMPDST(dst, v0, v1, t)                \
    {                                                   \
        (dst)->x = (v0)->x + (((v1)->x - (v0)->x) * t); \
        (dst)->y = (v0)->y + (((v1)->y - (v0)->y) * t); \
        (dst)->z = (v0)->z + (((v1)->z - (v0)->z) * t); \
    }                                                   \
    (void)0

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

// The four bytes of a float.
static inline u32 F32_Bits(f32 v) {
    return *(u32*)&v;
}

// Where mm calls Matrix_MultVecX on the current matrix: (x, 0, 0) through a matrix of the caller's.
static inline void Mtx_MultVecX(MtxF* mtx, f32 x, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][0] * x;
    dest->y = mtx->mf[1][3] + mtx->mf[1][0] * x;
    dest->z = mtx->mf[2][3] + mtx->mf[2][0] * x;
}

// Where mm calls Matrix_MultVecY on the current matrix: (0, y, 0) through a matrix of the caller's.
static inline void Mtx_MultVecY(MtxF* mtx, f32 y, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][1] * y;
    dest->y = mtx->mf[1][3] + mtx->mf[1][1] * y;
    dest->z = mtx->mf[2][3] + mtx->mf[2][1] * y;
}

// Where mm calls Matrix_MultVecZ on the current matrix: (0, 0, z) through a matrix of the caller's.
static inline void Mtx_MultVecZ(MtxF* mtx, f32 z, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][2] * z;
    dest->y = mtx->mf[1][3] + mtx->mf[1][2] * z;
    dest->z = mtx->mf[2][3] + mtx->mf[2][2] * z;
}

// Where mm calls Matrix_Scale on the current matrix: a matrix of the caller's scaled in place.
static inline void Mtx_Scale(MtxF* mtx, f32 x, f32 y, f32 z) {
    mtx->mf[0][0] *= x;
    mtx->mf[1][0] *= x;
    mtx->mf[2][0] *= x;
    mtx->mf[0][1] *= y;
    mtx->mf[1][1] *= y;
    mtx->mf[2][1] *= y;
    mtx->mf[0][2] *= z;
    mtx->mf[1][2] *= z;
    mtx->mf[2][2] *= z;
}

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
#define F32_LERPIMP(v0, v1, t) ((f32)(v0) + (((f32)(v1) - (f32)(v0)) * (t)))

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
#define LERPIMP_ALT(v0, v1, t) (((v1) - (v0)) * (t) + (v0))

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64math.h.
#define M_PIf 3.14159265358979323846f
#define BINANG_TO_RAD(binang) ((f32)(binang) * (M_PIf / 0x8000))
#define RAD_TO_BINANG(radians) TRUNCF_BINANG((radians) * (0x8000 / M_PIf))
#define DEG_TO_RAD(degrees) ((degrees) * (M_PIf / 180.0f))

#endif

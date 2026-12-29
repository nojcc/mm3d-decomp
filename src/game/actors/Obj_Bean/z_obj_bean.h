// The magic bean plant and its soil. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Bean/z_obj_bean.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_BEAN_H
#define MM3D_Z_OBJ_BEAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjBean;

typedef void (*ObjBeanActionFunc)(struct ObjBean*, PlayState*);
typedef void (*ObjBeanUnkFunc)(struct ObjBean*);

typedef struct ObjBean {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjBeanActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x58];
    /* 0x268 */ s16 unk_1AC; // mm's names, after their offsets there
    /* 0x26A */ s16 unk_1AE;
    /* 0x26C */ s16 unk_1B0;
    /* 0x26E */ s16 unk_1B2;
    /* 0x270 */ s8 unk_1B4;
    /* 0x271 */ char unk_271[0x3];
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ Vec3f unk_1BC;
    /* 0x284 */ f32 unk_1C8;
    /* 0x288 */ f32 unk_1CC;
    /* 0x28C */ f32 unk_1D0;
    /* 0x290 */ Vec3s* pathPoints;
    /* 0x294 */ s16 unk_1D8;
    /* 0x296 */ s16 unk_1DA;
    /* 0x298 */ s16 unk_1DC;
    /* 0x29A */ s16 unk_29A;  // MM3D's (func_80938834 sets 30)
    /* 0x29C */ s16 unk_29C;  // MM3D's (func_809388A8 compares it with unk_1DC)
    /* 0x29E */ bool unk_29E; // MM3D's: only ever set to 1 or 0 and tested (func_80938834, func_809388A8)
    /* 0x29F */ char unk_29F[0x3];
    /* 0x2A2 */ s8 unk_1DE;
    /* 0x2A3 */ s8 unk_1DF;
    /* 0x2A4 */ s8 unk_1E0;
    /* 0x2A5 */ char unk_2A5[0x1];
    /* 0x2A6 */ u8 unk_1E4; // mm's s32
    /* 0x2A7 */ char unk_2A7[0x1];
    /* 0x2A8 */ ObjBeanUnkFunc unk_1E8;
    /* 0x2AC */ s16 unk_1EC;
    /* 0x2AE */ s16 unk_1EE;
    /* 0x2B0 */ s16 unk_1F0;
    /* 0x2B2 */ s16 unk_1F2;
    /* 0x2B4 */ s16 unk_1F4;
    /* 0x2B6 */ s16 unk_1F6;
    /* 0x2B8 */ s16 unk_1F8;
    /* 0x2BA */ s16 unk_1FA;
    /* 0x2BC */ s16 unk_1FC;
    /* 0x2BE */ u8 unk_1FE;
    /* 0x2BF */ char unk_2BF[0x1];
    /* 0x2C0 */ u8 unk_200; // mm's unk_200
    /* 0x2C1 */ char unk_2C1[0x3];
    /* 0x2C4 */ Model* unk_2C4; // MM3D's: the models func_80938E00 draws (mm's three display lists)
    /* 0x2C8 */ Model* unk_2C8;
    /* 0x2CC */ Model* unk_2CC;
} ObjBean; // size = 0x2D0 (at least)

#define OBJBEAN_GET_PATH_INDEX(thisx) (((thisx)->params >> 8) & 0x3F)

void func_80936F24(ObjBean* self);                  // 0x4C2A80
void func_80938804(ObjBean* self);                  // 0x3C15FC
void func_80938780(ObjBean* self, PlayState* play); // 0x4C51A8
void func_80938444(ObjBean* self, PlayState* play); // 0x314DCC
void func_80937CA0(ObjBean* self);                  // 0x260638
void func_80937D54(ObjBean* self);                  // 0x2AEC04
void func_80937FB0(ObjBean* self);                  // 0x4B0110
void func_80938358(ObjBean* self, PlayState* play); // 0x3C18B0
void func_80938AD8(ObjBean* self, PlayState* play); // 0x492830
void func_80938E00(Actor* thisx, PlayState* play);  // 0x407D00
void func_80938834(ObjBean* self, PlayState* play); // 0x2AE15C
void func_809388A8(ObjBean* self, PlayState* play); // 0x2AE1C0
void func_80938A5C(ObjBean* self, PlayState* play); // 0x41855C
void func_80938298(ObjBean* self, PlayState* play); // 0x418628
void func_80938C1C(Actor* thisx, PlayState* play);  // 0x4BE074
void func_80937C30(ObjBean* self);                  // 0x3465E4
void func_809385A8(ObjBean* self, PlayState* play); // 0x314EE4

static inline void func_80937B54(ObjBean* self) {
    Math_StepToS(&self->unk_1EE, self->unk_1F0, self->unk_1F2);
    Math_StepToS(&self->unk_1F4, self->unk_1F6, self->unk_1F8);
    self->unk_1FA += self->unk_1F4;
    self->unk_1FC = 6372.0f - (Math_SinS(self->unk_1FA) * self->unk_1EE);
    self->dyna.actor.scale.y = Math_SinS(self->unk_1FC) * 0.17434467f;
    self->dyna.actor.scale.x = self->dyna.actor.scale.z = Math_CosS(self->unk_1FC) * 0.12207746f;
}

static inline void func_80938AA4(ObjBean* self) {
    self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->dyna.actor.draw = func_80938E00;
    self->unk_1B2 = 45;
    self->actionFunc = func_80938AD8;
}

#ifdef __cplusplus
}
#endif

#endif

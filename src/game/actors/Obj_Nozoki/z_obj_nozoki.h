// The Curiosity Shop back room's peephole and sliding wall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Nozoki/z_obj_nozoki.h, as far as it is used.
#ifndef MM3D_Z_OBJ_NOZOKI_H
#define MM3D_Z_OBJ_NOZOKI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJNOZOKI_GET_SWITCH_FLAG1(thisx) ((thisx)->params & 0x7F)
#define OBJNOZOKI_GET_200(thisx) ((thisx)->params & 0x200)
#define OBJNOZOKI_GET_180(thisx) (((thisx)->params >> 7) & 3)
#define OBJNOZOKI_GET_400(thisx) ((thisx)->params & 0x400)

#define OBJNOZOKI_400 0x400

struct ObjNozoki;

typedef void (*ObjNozokiActionFunc)(struct ObjNozoki*, PlayState*);

typedef struct ObjNozoki {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ u8 unk_15C; // mm's names, after their offsets there
    /* 0x20D */ u8 unk_15D;
    /* 0x20E */ s8 unk_15E;
    /* 0x20F */ s8 csId;
    /* 0x210 */ ObjNozokiActionFunc actionFunc;
    /* 0x214 */ void* model;       // MM3D's own
    /* 0x218 */ f32 wallPosY;      // MM3D's own: the closing wall's height, given to world.pos.y when it gives way
    /* 0x21C */ s8 slideSfxPlayed; // MM3D's own: the wall's sliding sound plays once per slide home
} ObjNozoki;

void func_80BA3044(ObjNozoki* self, PlayState* play); // 0x57B1C0
void func_80BA3230(ObjNozoki* self, PlayState* play); // 0x384714
void func_80BA3344(ObjNozoki* self, PlayState* play); // 0x384664
void func_80BA311C(ObjNozoki* self, PlayState* play); // 0x25A670
void func_80BA2C94(ObjNozoki* self, PlayState* play); // 0x310050
void func_80BA27C4(ObjNozoki* self, PlayState* play); // 0x310A60
void func_80BA2790(ObjNozoki* self);                  // 0x28A9B0
void ObjNozoki_Init(Actor* thisx, PlayState* play);   // 0x40A4D4
void func_80BA2514(ObjNozoki* self, PlayState* play); // 0x2CDF1C
void func_80BA28DC(ObjNozoki* self, PlayState* play); // 0x57CFF8
void func_80BA2AB4(ObjNozoki* self, PlayState* play); // 0x2587A4

static inline void ObjNozoki_SetupAction(ObjNozoki* self, ObjNozokiActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

#ifdef __cplusplus
}
#endif

#endif

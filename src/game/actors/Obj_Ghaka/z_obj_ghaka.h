// Darmani's grave. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Obj_Ghaka/z_obj_ghaka.h,
// as far as it is used.
#ifndef MM3D_Z_OBJ_GHAKA_H
#define MM3D_Z_OBJ_GHAKA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjGhaka;

typedef void (*ObjGhakaActionFunc)(struct ObjGhaka*, PlayState*);

typedef struct ObjGhaka {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjGhakaActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x8];
    /* 0x218 */ s16 unk_168; // mm's name, after its offset there
    /* 0x21A */ char unk_21A[0x2];
    /* 0x21C */ void* model; // MM3D's
} ObjGhaka;

extern InitChainEntry sObjGhakaInitChain[]; // 0x0068A9C0, mm's D_80B3C96C
extern Vec3f D_80B3C960;                    // 0x007ABB84

void func_80B3C39C(ObjGhaka* self, PlayState* play); // 0x2EAB70
void func_80B3C4E0(ObjGhaka* self, PlayState* play); // 0x2EAA88
void func_80B3C624(ObjGhaka* self, PlayState* play); // 0x32DAC8
void func_80B3C260(ObjGhaka* self);                  // 0x4095FC
void ObjGhaka_Init(Actor* thisx, PlayState* play);   // 0x3DB9C4

static inline void func_80B3C2C4(ObjGhaka* self, PlayState* play) {
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_20_20)) {
        Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_BG_GORON_OYU, 0.0f, 25.0f, 261.0f, 0, 0, 0, 0,
                                      self->dyna.actor.csId, self->dyna.actor.halfDaysBits, NULL, 1);
    } else {
        Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_BG_GORON_OYU, 0.0f, 25.0f, 261.0f, 0, 0, 0, 1,
                                      CS_ID_NONE, self->dyna.actor.halfDaysBits, NULL, 1);
    }
}

#ifdef __cplusplus
}
#endif

#endif

// Prototypes of the game's functions, as far as they are decompiled or called from C.
#ifndef MM3D_FUNCTIONS_H
#define MM3D_FUNCTIONS_H

#include "z3D.h"

#ifdef __cplusplus
extern "C" {
#endif

// z_actor.cpp
void ActorShape_Init(ActorShape* shape, f32 yOffset, ActorShadowFunc shadowDraw, f32 shadowScale);
void ActorShadow_Draw(struct Actor* actor, struct Lights* lights, struct PlayState* play, s32 arg3,
                      Color_RGBA8* color);
void ActorShadow_DrawWhiteCircle(struct Actor* actor, struct Lights* lights, struct PlayState* play);
void ActorShadow_DrawHorse(struct Actor* actor, struct Lights* lights, struct PlayState* play);
void Actor_ProcessInitChain(struct Actor* actor, InitChainEntry* chain);

// z_collision_check.cpp
void CollisionCheck_SetInfo(CollisionCheckInfo* info, DamageTable* damageTable, CollisionCheckInfoInit* init);
void CollisionCheck_SetInfo2(CollisionCheckInfo* info, DamageTable* damageTable, CollisionCheckInfoInit2* init);

// z_lib.cpp
void Math_Vec3f_Copy(Vec3f* dest, Vec3f* src);
void Math_Vec3s_ToVec3f(Vec3f* dest, Vec3s* src);

#ifdef __cplusplus
}
#endif

#endif

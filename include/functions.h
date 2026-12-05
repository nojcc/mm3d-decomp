// Prototypes of the game's functions, as far as they are decompiled or called from C.
#ifndef MM3D_FUNCTIONS_H
#define MM3D_FUNCTIONS_H

#include "z3D.h"

#ifdef __cplusplus
extern "C" {
#endif

// z_actor.cpp
void Actor_Kill(struct Actor* actor);
struct Actor* Actor_Find(struct ActorContext* actorCtx, s32 actorId, s32 actorCategory);
s32 Actor_IsFacingAndNearPlayer(struct Actor* actor, f32 range, s16 maxAngle);
void Actor_SetScale(struct Actor* actor, f32 scale);
f32 Actor_WorldDistXZToPoint(struct Actor* actor, Vec3f* point);
u8 Actor_ApplyDamage(struct Actor* actor);
s32 Actor_IsFacingPlayer(struct Actor* actor, s16 angle);
s16 Actor_WorldPitchTowardPoint(struct Actor* actor, Vec3f* point);
s16 Actor_WorldYawTowardPoint(struct Actor* actor, Vec3f* point);
s32 Flags_GetTreasure(struct PlayState* play, s32 flag);
void Flags_SetTreasure(struct PlayState* play, s32 flag);
void Flags_UnsetTreasure(struct PlayState* play, s32 flag);
s32 Flags_GetAllTreasure(struct PlayState* play);
void Flags_SetAllTreasure(struct PlayState* play, s32 flag);
s32 Flags_GetClear(struct PlayState* play, s32 roomNumber);
void Flags_SetClear(struct PlayState* play, s32 roomNumber);
s32 Flags_GetClearTemp(struct PlayState* play, s32 roomNumber);
void Flags_SetClearTemp(struct PlayState* play, s32 roomNumber);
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
f32 Math_Vec3f_DistXZ(Vec3f* a, Vec3f* b);
s16 Math_Vec3f_Yaw(Vec3f* a, Vec3f* b);
s16 Math_Vec3f_Pitch(Vec3f* a, Vec3f* b);

// not decompiled yet
s16 Math_Atan2S(f32 a, f32 b); // 0x1BEEE0
void Math_Vec3f_Copy(Vec3f* dest, Vec3f* src);
void Math_Vec3s_ToVec3f(Vec3f* dest, Vec3s* src);

#ifdef __cplusplus
}
#endif

#endif

// Prototypes of the game's functions, as far as they are decompiled or called from C.
#ifndef MM3D_FUNCTIONS_H
#define MM3D_FUNCTIONS_H

#include "macros.h"
#include "z3D.h"

#ifdef __cplusplus
extern "C" {
#endif

// z_actor.cpp
void Actor_Kill(struct Actor* actor);
struct Actor* Actor_Find(struct ActorContext* actorCtx, s32 actorId, s32 actorCategory);
s32 Actor_IsFacingAndNearPlayer(struct Actor* actor, f32 range, s16 maxAngle);
void Actor_SetScale(struct Actor* actor, f32 scale);
// MM3D's has nothing to do (no segment table); armlink inlines every call to a NOP (docs/build_pipeline.md).
void Actor_SetObjectDependency(struct PlayState* play, struct Actor* actor);
f32 FUN_00503b04(struct Actor* actor, Vec3f* point);
u8 Actor_ApplyDamage(struct Actor* actor);
s32 Actor_IsFacingPlayer(struct Actor* actor, s16 angle);
s16 FUN_004e81bc(struct Actor* actor, Vec3f* point);
s16 FUN_004e81c4(struct Actor* actor, Vec3f* point);
f32 FUN_004f8534(struct Actor* actor, Vec3f* point); // candidate Actor_WorldDistXYZToPoint
s32 Flags_GetTreasure(struct PlayState* play, s32 flag);
void FUN_004c6ea0(struct PlayState* play, s32 flag);
void FUN_004d42d4(struct PlayState* play, s32 flag);
s32 FUN_005001f0(struct PlayState* play);
void FUN_005001fc(struct PlayState* play, s32 flag);
s32 Flags_GetClear(struct PlayState* play, s32 roomNumber);
void Flags_SetClear(struct PlayState* play, s32 roomNumber);
s32 FUN_00503ab4(struct PlayState* play, s32 roomNumber);
void FUN_004efda4(struct PlayState* play, s32 roomNumber);
s32 Flags_GetSwitch(struct PlayState* play, s32 flag);
void Flags_SetSwitch(struct PlayState* play, s32 flag);
void Flags_UnsetSwitch(struct PlayState* play, s32 flag);
s32 Flags_GetCollectible(struct PlayState* play, s32 flag);
void Flags_SetCollectible(struct PlayState* play, s32 flag);
// MM3D's: an actor's model from its object, (actor, play, 0 or 1, 1); Init stores what it returns. Mm has no
// counterpart.
void* func_003B9C2C(struct Actor* actor, struct PlayState* play, s32 arg2, s32 arg3); // 0x3B9D84
bool FUN_00515af4(struct PlayState* play);                                            // 0x515AF4
void FUN_001b6538(struct ModelMaterial* material, s32 index);                         // 0x1B6538
void Target_Draw(void* attention, struct PlayState* play);                            // 0x18F32C: mm's Attention_Draw
void BgCheck_Allocate(CollisionContext* colCtx, struct PlayState* play, CollisionHeader* colHeader); // 0x29B5D4
CollisionHeader* BgCheck_GetCollisionHeader(CollisionContext* colCtx, s32 bgId);                     // 0x4AB8B0
f32 FUN_0048af28(CollisionContext* colCtx, s32 waterBoxNum, s32 bgId); // 0x48AF28: a water box's surface
void* FUN_0060a020(void* heap, u32 key);                               // 0x60A020
void* FUN_0060a0a8(void* heap, u32 key, u32 size);                     // 0x60A0A8
f32 FUN_003e2dc8(struct Actor* actor); // 0x3E2DC8: Actor.unk_1EE over unk_1EF, or over 10 when that is 0
void FUN_0051693c(SkelAnime* skelAnime, s32* animation, f32 playSpeed); // 0x51693C
// MM3D's: an actor's skeleton (mm's SkelAnime_InitFlex); EnDs2n_Init passes zeros for the rest. Byte-identical to
// FUN_004e7848 (the skeleton index, then the animation, joint table, morph table and limb count).
s32 FUN_00222064(struct Actor* actor, struct PlayState* play, SkelAnime* skelAnime, s32 arg3, s32 arg4,
                 SkelJoint* jointTable, SkelJoint* morphTable, s32 limbCount); // 0x222064
// MM3D's: frees the model func_003B9C2C made and clears the pointer; Destroy calls it. Mm has no counterpart.
void func_0048E654(void** model);                     // 0x48E7AC
void FUN_004b1588(struct Actor* actor);               // 0x4B1588
void Actor_SetFocus(struct Actor* actor, f32 height); // 0x3C3C4C
void ActorShape_Init(ActorShape* shape, f32 yOffset, ActorShadowFunc shadowDraw, f32 shadowScale);
void ActorShadow_Draw(struct Actor* actor, struct Lights* lights, struct PlayState* play, s32 arg3, Color_RGBA8* color);
void func_800BBFB0(struct PlayState* play, Vec3f* position, f32 arg2, s32 arg3, s16 arg4, s16 scaleStep,
                   u8 arg6);                                            // 0x2BEE08
void func_800B4AEC(struct PlayState* play, struct Actor* actor, f32 y); // 0x4B1598: finds the floor below
void ActorShadow_DrawCircle(struct Actor* actor, struct Lights* lights, struct PlayState* play); // 0x203890
void FUN_003f0940(struct Actor* actor, struct Lights* lights, struct PlayState* play);           // 0x3F0940
void FUN_004c6fe4(struct Actor* actor, struct Lights* lights, struct PlayState* play);
void FUN_004d4358(struct Actor* actor, struct Lights* lights, struct PlayState* play); // 0x4D4358
void ActorShadow_DrawHorse(struct Actor* actor, struct Lights* lights, struct PlayState* play);
void Actor_ProcessInitChain(struct Actor* actor, InitChainEntry* chain);

// sys_math3d.cpp
f32 Math3D_Vec3fMagnitude(Vec3f* vec);
void Math3D_Vec3f_Cross(Vec3f* a, Vec3f* b, Vec3f* ret); // 0x4A7AC4
s32 Math3D_CosOut(Vec3f* a, Vec3f* b, f32* dst);

// sys_math_atan.cpp
s16 Math_Atan2S(f32 y, f32 x);
void* Lib_SegmentedToVirtual(void* ptr); // MM3D's returns ptr; armlink inlines every call (docs/build_pipeline.md)

// z_bgcheck.cpp
f32 BgCheck_EntityRaycastFloor5(CollisionContext* colCtx, CollisionPoly** outPoly, s32* outBgId, struct Actor* actor,
                                Vec3f* pos);
f32 BgCheck_CameraRaycastFloor2(CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId, Vec3f* pos);
// The shape of mm's BgCheck_EntityRaycastFloor1 (ambiguous: symbols/functions.csv's candidate column).
f32 FUN_004c0d6c(CollisionContext* colCtx, CollisionPoly** outPoly, Vec3f* pos); // 0x4C0D6C
// The shape of mm's BgCheck_EntityRaycastFloor3 (ambiguous: symbols/functions.csv's candidate column).
f32 FUN_001e0f24(CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId, Vec3f* pos); // 0x1E0F24
s32 BgCheck_EntityCheckCeiling(CollisionContext* colCtx, f32* outY, Vec3f* pos, f32 checkHeight,
                               CollisionPoly** outPoly, s32* outBgId, struct Actor* actor);

// z_collision_check.cpp
void CollisionCheck_SetInfo(CollisionCheckInfo* info, DamageTable* damageTable, CollisionCheckInfoInit* init);
void CollisionCheck_SetInfo2(CollisionCheckInfo* info, DamageTable* damageTable, CollisionCheckInfoInit2* init);

// z_kankyo.cpp
f32 Environment_LerpWeight(u16 max, u16 min, u16 val);

// z_lib.cpp
f32 Math_Vec3f_DistXZ(Vec3f* a, Vec3f* b);
s16 Math_Vec3f_Yaw(Vec3f* a, Vec3f* b);
s16 Math_Vec3f_Pitch(Vec3f* a, Vec3f* b);

void Math_Vec3s_Copy(Vec3s* dest, Vec3s* src);
void FUN_001ee1dc(Vec3f* l, Vec3f* r, Vec3f* dest);
void Math_Vec3f_Diff(Vec3f* l, Vec3f* r, Vec3f* dest);
s32 Math3D_TriChkPointParaYImpl(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 z, f32 x, f32 detMax, f32 chkDist,
                                f32 ny); // 0x20A45C
s32 Math3D_TriChkPointParaZImpl(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 x, f32 y, f32 detMax, f32 chkDist,
                                f32 nz); // 0x21810C
s32 Math3D_TriChkPointParaXImpl(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 y, f32 z, f32 detMax, f32 chkDist,
                                f32 nx);                                // 0x217E80
s32 FUN_001c00c0(f32 z0, f32 x0, Vec3f* p1, Vec3f* p2, f32* lineLenSq); // 0x1C00C0
s32 Math3D_TriLineIntersect(Vec3f* v0, Vec3f* v1, Vec3f* v2, f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* linePointA,
                            Vec3f* linePointB, Vec3f* intersect, s32 fromFront);
s32 Math3D_LineSegVsPlane(f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* linePointA, Vec3f* linePointB,
                          Vec3f* intersect, s32 fromFront); // 0x1D8CE4
void Math_Vec3f_Scale(Vec3f* vec, f32 scale);
void Math_Vec3f_ScaleAndStore(Vec3f* vec, f32 scale, Vec3f* dest);
void Math_Vec3f_Lerp(Vec3f* a, Vec3f* b, f32 t, Vec3f* dest);
void FUN_0020cb54(Vec3f* a, Vec3f* b, f32 scale, Vec3f* dest);
void Math_Vec3f_AddRand(Vec3f* orig, f32 scale, Vec3f* dest);
void Math_Vec3f_DistXYZAndStoreNormDiff(Vec3f* a, Vec3f* b, f32 scale, Vec3f* dest);
f32 Math_Vec3f_DistXYZ(Vec3f* a, Vec3f* b);
// A NOP that runs on into Math_Vec3f_DistXYZ, which computes the same.
f32 Math3D_Vec3f_DistXYZ(Vec3f* a, Vec3f* b); // 0x22C2F0
f32 Math_Vec3f_DistXYZAndStoreDiff(Vec3f* a, Vec3f* b, Vec3f* dest);
f32 FUN_0044a750(Vec3f* a, Vec3f* b);
s16 Rand_S16Offset(s16 base, s16 range);
// MM3D's Rand_S16Offset on N64 frame counts: base and range scaled by 1.5 (20 to 30 frames a second) and rounded.
s16 FUN_001f7488(s16 base, s16 range); // 0x1F7488
// The same for per-frame steps: base and range scaled by 2/3 and rounded away from zero.
s16 FUN_00376320(s16 base, s16 range); // 0x376320
void FUN_00371554(u8* ptr, InitChainEntry* ichain);
void FUN_00371568(u8* ptr, InitChainEntry* ichain);
void FUN_003b6144(u8* ptr, InitChainEntry* ichain);
void FUN_003b615c(u8* ptr, InitChainEntry* ichain);
void FUN_0032ffdc(u8* ptr, InitChainEntry* ichain);
void FUN_00330010(u8* ptr, InitChainEntry* ichain);
void IChain_Apply_f32(u8* ptr, InitChainEntry* ichain);
void IChain_Apply_f32div1000(u8* ptr, InitChainEntry* ichain);
void IChain_Apply_Vec3f(u8* ptr, InitChainEntry* ichain);
void IChain_Apply_Vec3fdiv1000(u8* ptr, InitChainEntry* ichain);
void IChain_Apply_Vec3s(u8* ptr, InitChainEntry* ichain);
void Color_RGBA8_Copy(Color_RGBA8* dst, Color_RGBA8* src);
void Color_RGB8_Lerp(Color_RGB8* from, Color_RGB8* to, f32 lerp, Color_RGB8* dst);
void* Lib_MemSet(void* buffer, s32 value, size_t size);

// z_demo.cpp
void Cutscene_StartManual(struct PlayState* play, struct CutsceneContext* csCtx);        // 0x31AA5C
void FUN_0031aa18(struct PlayState* play, struct CutsceneContext* csCtx);                // 0x31AA18
void CutsceneHandler_StartManual(struct PlayState* play, struct CutsceneContext* csCtx); // 0x41C274
void CutsceneHandler_StartScript(struct PlayState* play, struct CutsceneContext* csCtx); // 0x4CFB08

// not decompiled yet
void Cutscene_ProcessCommands(struct PlayState* play, struct CutsceneContext* csCtx, void* script); // 0x184558
void Interface_SetHudVisibility(u16 hudVisibility);                                                 // 0x1AD908
void ShrinkWindow_Letterbox_SetSizeTarget(s32 target);                                              // 0x1DDF9C
// Called where mm calls Audio_SetCutsceneFlag.
void FUN_001b2574(s32 flag); // 0x1B2574

s16 Math_SmoothStepToS(s16* pValue, s16 target, s16 scale, s16 step, s16 minStep); // 0x2303C0
void Math_ApproachS(s16* pValue, s16 target, s16 scale, s16 maxStep);              // 0x237E98
VecGeo OLib_Vec3fToVecGeo(Vec3f* vec);
s16 CutsceneManager_GetAdditionalCsId(s16 csId);     // 0x43ECA8
u16 QuestHint_GetTatlTextId(struct PlayState* play); // 0x333D20: the text id of Tatl's hint
// mm's SubS_GetPathByIndex or Path_GetByIndex (the two share its code, z_path.cpp).
struct Path* FUN_00333eb4(struct PlayState* play, s16 index, s16 indexNone); // 0x333EB4
s16 CutsceneManager_GetCurrentCsId(void);                                    // 0x1F3B68
s16 CutsceneManager_Stop(s16 csId);                                          // 0x20E804
s16 CutsceneManager_GetCurrentSubCamId(s16 csId);                            // 0x1E4378
// MM3D's Queue and IsNext take a second argument the N64 game's don't: the actors pass 1 to Queue and 0 to IsNext.
void CutsceneManager_Queue(s16 csId, s32 arg1);                                 // 0x20EBE8
s16 CutsceneManager_IsNext(s16 csId, s32 arg1);                                 // 0x21E8EC
s16 CutsceneManager_StartWithPlayerCsAndSetFlag(s16 csId, struct Actor* actor); // 0x3C257C
s16 CutsceneManager_Start(s16 csId, struct Actor* actor);                       // 0x203150
s16 CutsceneManager_StartWithPlayerCs(s16 csId, struct Actor* actor);           // 0x15E880
s16 CutsceneManager_GetCutsceneScriptIndex(s16 csId);                           // 0x15E9B0
s16 CutsceneManager_FindEntranceCsId(void);                                     // 0x175B10
f32 Math3D_Dist1DSq(f32 a, f32 b);
f32 Math3D_Vec3fMagnitudeSq(Vec3f* vec);
s32 BgCheck_GetWaterSurfaceNoBgIdAlt(struct PlayState* play, CollisionContext* colCtx, f32 x, f32 z, f32* ySurface,
                                     WaterBox** outWaterBox); // 0x1ECC48
s32 BgCheck_GetWaterSurfaceNoBgId(struct PlayState* play, CollisionContext* colCtx, f32 x, f32 z, f32* ySurface,
                                  WaterBox** outWaterBox); // 0x4ECEA0
s32 BgCheck_GetWaterSurface(struct PlayState* play, CollisionContext* colCtx, f32 x, f32 z, f32* outWaterSurface,
                            WaterBox** outWaterBox, s32* outBgId); // 0x17771C
f32 BgCheck_RaycastFloorImpl(struct PlayState* play, CollisionContext* colCtx, u16 xpFlags, CollisionPoly** outPoly,
                             s32* outBgId, Vec3f* pos, struct Actor* actor, u32 arg7, f32 checkDist,
                             s32 arg9); // 0x227ECC
s32 BgCheck_CheckWallImpl(CollisionContext* colCtx, u16 xpFlags, Vec3f* posResult, Vec3f* posNext, Vec3f* posPrev,
                          f32 radius, CollisionPoly** outPoly, s32* outBgId, struct Actor* actor, f32 checkHeight,
                          u8 argA); // 0x1EC610
s32 BgCheck_CheckCeilingImpl(CollisionContext* colCtx, u16 xpFlags, f32* outY, Vec3f* pos, f32 checkHeight,
                             CollisionPoly** outPoly, s32* outBgId, struct Actor* actor); // 0x1D35A4
s32 BgCheck_CheckLineAgainstSSList(StaticLineTest* arg0);                                 // 0x1D2A84
s32 BgCheck_SphVsFirstPolyImpl(CollisionContext* colCtx, u16 xpFlags, CollisionPoly** outPoly, s32* outBgId,
                               Vec3f* center, f32 radius, struct Actor* actor, u16 bciFlags);    // 0x22CA20
struct CutsceneEntry* CutsceneManager_GetCutsceneEntry(s16 csId);                                // 0x20F804
s32 Cutscene_IsCueInChannel(struct PlayState* play, u16 cueType);                                // 0x296ADC
struct Actor* Item_DropCollectible2(struct PlayState* play, Vec3f* spawnPos, u32 params);        // 0x5478D4
s32 Cutscene_GetCueChannel(struct PlayState* play, u16 cueType);                                 // 0x2B4EA8
void Cutscene_ActorTranslateAndYaw(struct Actor* actor, struct PlayState* play, s32 cueChannel); // 0x296A54
void Actor_PlaySfx(struct Actor* actor, u32 sfxId); // 0x226000: MM3D's sound ids are wider than the N64 game's u16
void FUN_004c7000(struct Actor* actor, u32 sfxId);  // 0x4C7000
void Actor_PlaySfx_FlaggedCentered2(struct Actor* actor, u32 sfxId);   // 0x472804
void Audio_PlaySfx_AtPos(Vec3f* pos, u32 sfxId);                       // 0x226008
void FUN_003db5c4(Vec3f* pos, u32 sfxId);                              // 0x3DB5C4: calls Audio_PlaySfx_AtPos
void FUN_001e11e8(u32 sfxId);                                          // 0x1E11E8: mm's AudioSfx_StopById, ambiguous
void AudioSfx_StopByPos(Vec3f* pos);                                   // 0x1F2C90
void FUN_001e5c2c(s32 arg);                                            // 0x1E5C2C
void FUN_0022a628(s32 arg);                                            // 0x22A628
s32 FUN_005a916c(struct Unk63A3B8* skelAnime, struct PlayState* play); // 0x5A916C, its update (class_0063a3b8.h)
void Math_ApproachZeroF(f32* pValue, f32 scale, f32 maxStep);          // 0x548B04
void Actor_GetScreenPos(struct PlayState* play, struct Actor* actor, s16* posX, s16* posY); // 0x1D3530
f32 OLib_ClampMaxDist(f32 val, f32 max);                                                    // 0x19107C
f32 Camera_GetFocalActorHeight(struct Camera* camera);                                      // 0x171D20
f32 Camera_CalcSlopeYAdj(Vec3f* floorNorm, s16 playerYRot, s16 eyeAtYaw, f32 maxYAdj);      // 0x3B6AA4
f32 Camera_ScaledStepToCeilF(f32 target, f32 cur, f32 stepScale, f32 minDiff);              // 0x518518
void Camera_SetFocalActor(struct Camera* camera, struct Actor* actor);                      // 0x61B9B0
void Camera_ScaledStepToCeilVec3f(Vec3f* target, Vec3f* cur, f32 xzStepScale, f32 yStepScale,
                                  f32 minDiff);                                                             // 0x26EBDC
s32 Camera_BgCheck(struct Camera* camera, Vec3f* from, Vec3f* to);                                          // 0x2BDE90
void Actor_GetClosestPosOnPath(Vec3s* points, s32 numPoints, Vec3f* srcPos, Vec3f* dstPos, s32 isPathLoop); // 0x4DD77C
s32 FUN_001e0f6c(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId);   // 0x1E0F6C, a ConveyorSpeed
f32 Math3D_DistPlaneToPos(f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* p); // 0x1ECC64
f32 Math3D_PlaneF(f32 nx, f32 ny, f32 nz, f32 originDist, Vec3f* pos);       // 0x32D754
f32 Math3D_Dist1D(f32 a, f32 b);                                             // 0x3B0A78
s32 func_800BE184(struct PlayState* play, struct Actor* actor, f32 xzDist, s16 arg3, s16 arg4, s16 arg5); // 0x37008C
// mm's func_800B0F18: a puff of dust.
void FUN_004f2f14(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* primColor,
                  Color_RGBA8* envColor, s16 scale, s16 scaleStep, s16 life);                            // 0x4F2F14
void Actor_PlaySfx_Flagged(struct Actor* actor, u32 sfxId);                                              // 0x3C3268
void func_800B8D50(struct PlayState* play, struct Actor* actor, f32 arg2, s16 arg3, f32 arg4, u32 arg5); // 0x503AC8
void FUN_00508608(struct PlayState* play, struct Actor* actor, f32 arg2, s16 arg3, f32 arg4, u32 arg5);  // 0x508608
void func_800B8D98(struct PlayState* play, struct Actor* actor, f32 arg2, s16 arg3, f32 arg4);           // 0x4EFDBC
void func_80169FDC(struct PlayState* play); // 0x227CB4, the void-out respawn
// Where mm calls Animation_Change with an animation that MM3D holds by handle: it reads the animation through the
// handle and changes to it with ANIMTAPER_NONE.
void FUN_0048e844(SkelAnime* skelAnime, s32* animation, f32 playSpeed, f32 startFrame, f32 endFrame, u8 mode,
                  f32 morphFrames); // 0x48E844
// mm's Animation_Change (z_skelanime.cpp).
void FUN_0046bf8c(SkelAnime* skelAnime, s32 animation, f32 playSpeed, f32 startFrame, f32 endFrame, u8 mode,
                  f32 morphFrames); // 0x46BF8C
// Where mm calls Animation_GetLastFrame; MM3D passes the skeleton too.
s16 FUN_00240c08(SkelAnime* skelAnime, s32 animation); // 0x240C08
// The same body: FUN_00240c08 is one nop that runs into it, and some callers branch here.
s16 FUN_00240c0c(SkelAnime* skelAnime, s32 animation); // 0x240C0C
void Animation_MorphToPlayOnce(SkelAnime* skelAnime, s32* animation,
                               f32 morphFrames);               // 0x513CCC, by handle
void Animation_PlayOnce(SkelAnime* skelAnime, s32* animation); // 0x50AE30, by handle
void Animation_PlayLoop(SkelAnime* skelAnime, s32* animation); // 0x50E8A8, by handle
void Animation_PlayLoopSetSpeed(SkelAnime* skelAnime, s32* animation,
                                f32 playSpeed);                                   // 0x516DD4, by handle
void Animation_MorphToLoop(SkelAnime* skelAnime, s32 animation, f32 morphFrames); // 0x516A0C
// Animation_MorphToPlayOnce by index, as Animation_MorphToLoop takes it.
void EffectSsDFire_Spawn(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale, s16 scaleStep,
                         s16 alpha, s16 alphaStep, s16 fadeDelay, s32 life); // 0x4208DC
void FUN_0050f550(SkelAnime* skelAnime, s32 animation);                      // 0x50F550, Animation_PlayOnce by index
void FUN_00515538(SkelAnime* skelAnime, s32 animation, f32 morphFrames);     // 0x515538
// Animation_PlayOnceSetSpeed by index: Animation_Change from frame 0 to the last frame, once, at playSpeed.
void FUN_00516e28(SkelAnime* skelAnime, s32 animation, f32 playSpeed); // 0x516E28
// Animation_PlayLoopSetSpeed by index.
void FUN_0051719c(SkelAnime* skelAnime, s32 animation, f32 playSpeed); // 0x51719C
// Animation_MorphToLoop by handle: Animation_Change at 1.0f from frame 0, looping.
void FUN_005153c0(SkelAnime* skelAnime, s32* animation, f32 morphFrames); // 0x5153C0
void Animation_ChangeImpl(SkelAnime* skelAnime, s32 animation, f32 playSpeed, f32 startFrame, f32 endFrame, u8 mode,
                          f32 morphFrames, s8 taper);                            // 0x48E850
void Actor_WorldToActorCoords(struct Actor* actor, Vec3f* offset, Vec3f* point); // 0x514CFC
void Actor_UpdateBgCheckInfo(struct PlayState* play, struct Actor* actor, f32 wallCheckHeight, f32 wallCheckRadius,
                             f32 ceilingCheckHeight, u32 updBgCheckInfoFlags); // 0x1E5DB4
void Audio_PlayObjSoundBgm(Vec3f* pos, u32 seqId);                             // 0x3B0F84
void FUN_0050d254(struct Actor* actor, struct PlayState* play, s32 count, void** models, s32 cmbIndex,
                  s32 arg5);                                      // 0x50D254: makes the actor's models
void FUN_0022ed3c(struct Player* self, struct PlayState* play);   // 0x22ED3C: mm's Player_Action_45
void FUN_0023d728(struct Player* player, struct PlayState* play); // 0x23D728
void FUN_0023a088(struct Player* self, struct PlayState* play);   // 0x23A088: the action for pushing
void FUN_00234da8(struct PlayState* play, struct Player* self, f32 arg2, f32 arg3, f32 arg4, f32 arg5); // 0x234DA8
void Player_SetModelGroup(struct Player* player, s32 modelGroup);                                       // 0x1F2AE0
struct Actor* SubS_FindNearestActor(struct Actor* actor, struct PlayState* play, u8 actorCategory,
                                    s16 actorId);            // 0x3C1968
void SubS_SetOfferMode(u16* flags, u16 offerMode, u16 mask); // 0x388800
#define HAHEN_OBJECT_DEFAULT -1
#define HAHEN_XLU (1 << 1)
// MM3D's last argument is -1 where mm passes a NULL display list.
void Actor_ChangeAnimationByInfo(SkelAnime* skelAnime, struct AnimationInfo* animationInfo, s32 animIndex); // 0x388C04
// A second copy of Actor_ChangeAnimationByInfo; most of MM3D's actors call this one.
void Actor_ChangeAnimationByInfo2(SkelAnime* skelAnime, struct AnimationInfo* animationInfo, s32 animIndex); // 0x2F4A40
// Where mm calls Animation_PlayLoop: MM3D passes the animation's index in the skeleton's list.
void FUN_00512ba4(SkelAnime* skelAnime, s32 animIndex); // 0x512BA4
// Returns skelAnime->unk_3C.animation, as one instruction: the linker puts that instruction at every call
// (EnToto_SoundCheck).
s32 FUN_00610858(SkelAnime* skelAnime); // 0x610858
s16 FaceChange_UpdateBlinking(FaceChange* faceChange, s16 blinkIntervalBase, s16 blinkIntervalRandRange,
                              s16 blinkDuration); // 0x213988
s16 FaceChange_UpdateBlinkingNonHuman(FaceChange* faceChange, s16 blinkIntervalBase, s16 blinkIntervalRandRange,
                                      s16 blinkDuration); // 0x213C54
void Actor_SetColorFilter(struct Actor* actor, u32 colorFlag, u16 colorIntensityMax, u16 bufFlag,
                          u16 duration);                                    // 0x51E384
void Enemy_StartFinishingBlow(struct PlayState* play, struct Actor* actor); // 0x389A88
void func_800BE504(struct Actor* actor, ColliderCylinder* cyl);             // 0x4AB810
void FUN_0048aee8(struct Actor* actor, ColliderSphere* sphere);             // 0x48AEE8 (mm's func_800BE568)
void func_800BE33C(Vec3f* arg0, Vec3f* arg1, Vec3s* dst, s32 arg3);         // 0x4B0F28
void Actor_SpawnIceEffects(struct PlayState* play, struct Actor* actor, Vec3f bodyPartsPos[], s32 bodyPartsCount,
                           s32 effectsPerBodyPart, f32 scale, f32 scaleRange); // 0x3F0720
void EffectSsKirakira_SpawnDispersed(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel,
                                     Color_RGBA8* primColor, Color_RGBA8* envColor, s16 scale, s32 life); // 0x22C90C
void FUN_00509054(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGB8* color, s16 scale,
                  s32 life); // 0x509054: the fairies' sparkle
void FUN_004f9854(Actor* actor, struct PlayState* play, struct Unk1F202C** samplers, class Unk79CEC0** lists,
                  struct Unk63C030** models, s32 arg5); // 0x4F9854
void EffectSsKirakira_SpawnSmall(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel,
                                 Color_RGBA8* primColor, Color_RGBA8* envColor);                           // 0x23FE9C
void EffectSsKirakira_SpawnSmallYellow(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel); // 0x4E9C04

// Effect_Ss_Kirakira's functions. FUN_00475464 reads as mm's EffectSsKirakira_Init and FUN_004f25ac, which it stores
// as the draw function, as mm's EffectSsKirakira_Draw; FUN_004f2950 is where mm has func_80977DB4.
u32 FUN_00475464(struct PlayState* play, u32 index, struct EffectSs* self, void* initParamsx); // 0x475464
void FUN_004f25ac(struct PlayState* play, u32 index, struct EffectSs* self);                   // 0x4F25AC
void FUN_004f2950(struct PlayState* play, u32 index, struct EffectSs* self);                   // 0x4F2950
void func_80977E6C(struct PlayState* play, u32 index, struct EffectSs* self);                  // 0x50C168
void func_80977F28(struct PlayState* play, u32 index, struct EffectSs* self);                  // 0x511DEC
extern const f32 D_00623DDC[8]; // 0x623DDC: the coordinates FUN_00475464 gives FUN_0021a1d4

void EffectSsHahen_SpawnBurst(struct PlayState* play, Vec3f* pos, f32 burstScale, s16 flags, s16 scale,
                              s16 randScaleRange, s16 count, s16 objectId, s16 life, s32 dList); // 0x1EBEB0
// MM3D passes a model index where mm passes a display list.
void EffectSsHahen_Spawn(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 flags, s16 scale,
                         s16 objectId, s16 life, s32 dList); // 0x1E63D0
// MM3D's dList is an index into the object's display lists, as EffectSsHahen's.
void EffectSsKakera_Spawn(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* arg3, s16 gravity, s16 arg5,
                          s16 arg6, s16 arg7, s16 arg8, s16 scale, s16 arg10, s16 arg11, s32 life, s16 colorIdx,
                          s16 objectId, s32 dList); // 0x38E438
void func_800B1210(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale,
                   s16 scaleStep);             // 0x22C228, a dust spawn
u8 Item_Give(struct PlayState* play, u8 item); // 0x2339F8
f32 Math_SinF(f32 angle);                      // 0x1F5AC8
// MM3D's: stores arg1 in a byte of every loaded room (roomCtx is play->roomNum's address); DmHina_Update calls it
// with 0 where mm clears roomCtx.curRoom.segment.
void FUN_001f5998(void* roomCtx, u8 arg1); // 0x1F5998
f32 Math_CosF(f32 angle);                  // 0x1F5AAC
// A copy of SubS_HasReachedPoint's shape, EnScopenuts_HasReachedPoint in mm (one of five).
s32 FUN_003883d4(struct Actor* actor, struct Path* path, s32 pointIndex); // 0x3883D4
// The same code, EnSellnuts_HasReachedPoint in mm.
s32 FUN_00388524(struct Actor* actor, struct Path* path, s32 pointIndex); // 0x388524
// The same code, EnTrt2_HasReachedPoint in mm (EnTrt2's path-following functions call it).
s32 FUN_00388674(struct Actor* actor, struct Path* path, s32 pointIndex); // 0x388674
struct Actor* SubS_FindActor(struct PlayState* play, struct Actor* actorListStart, u8 actorCategory,
                             s16 actorId);                        // 0x2EDBB8
s32 DynaPolyActor_IsPlayerAbove(struct DynaPolyActor* dynaActor); // 0x4EC7CC
void Item_DropCollectibleRandom(struct PlayState* play, struct Actor* fromActor, Vec3f* spawnPos,
                                s16 params);                                      // 0x299E88
s32 SubS_StartCutscene(struct Actor* actor, s16 nextCsId, s16 curCsId, s32 type); // 0x4AC814
s32 SubS_OfferTalkExchangeFacing(struct Actor* actor, struct PlayState* play, f32 xzRange, f32 yRange,
                                 s32 exchangeItemAction, s16 playerYawRange, s16 actorYawRange); // 0x514AAC
void Message_DisplayOcarinaStaff(struct PlayState* play, u16 ocarinaAction);                     // 0x1E124C
// mm's Message_DisplayOcarinaStaffImpl, which Message_DisplayOcarinaStaff calls after clearing blockSunsSong.
void FUN_001bf0a4(struct PlayState* play, u16 ocarinaAction);                                            // 0x1BF0A4
s8 SubS_GetObjectSlot(s16 objectId, struct PlayState* play);                                             // 0x2BFEE0
s32 SubS_CopyPointFromPath(struct Path* path, s32 pointIndex, Vec3f* dst);                               // 0x411C50
s32 SubS_MoveActorToPoint(struct Actor* actor, Vec3f* point, s16 rotStep);                               // 0x2D35A0
s32 Actor_TalkOfferAccepted(struct Actor* actor, struct GameState* gameState);                           // 0x34827C
s32 Actor_OfferTalk(struct Actor* actor, struct PlayState* play, f32 radius);                            // 0x500220
s32 Actor_OfferOcarinaInteraction(struct Actor* actor, struct PlayState* play, f32 xzRange, f32 yRange); // 0x4C6F48
s32 Actor_OfferTalkExchange(struct Actor* actor, struct PlayState* play, f32 xzRange, f32 yRange,
                            s32 exchangeItemAction); // 0x50022C
s32 Actor_OfferTalkExchangeEquiCylinder(struct Actor* actor, struct PlayState* play, f32 radius,
                                        s32 exchangeItemAction); // 0x4E0BBC
u8 Message_GetState(struct MessageContext* msgCtx);              // 0x1C4E10
void FUN_001ae0d8(u32 flag);               // 0x1AE0D8: mm's Environment_SetLetterToKafeiScheduledIf
void FUN_001836dc(struct PlayState* play); // 0x1836DC: mm's Environment_UpdatePostmanEvents
s32 FUN_001ae168(
    struct PlayState* play); // 0x1AE168: Message_ShouldAdvance's byte by the window's state, without a sound
s32 Message_ShouldAdvance(struct PlayState* play);                                                           // 0x1AD990
f32 Rand_ZeroFloat(f32 scale);                                                                               // 0x218418
s32 Actor_OfferGetItemNearby(struct Actor* actor, struct PlayState* play, s32 getItemId);                    // 0x494F20
s32 Actor_OfferGetItem(struct Actor* actor, struct PlayState* play, s32 getItemId, f32 xzRange, f32 yRange); // 0x4B13E8
s32 FUN_00494dc4(struct Actor* actor, struct PlayState* play, s32 getItemId, Vec3f* pos, f32 xzRange,
                 f32 yRange);                       // 0x494DC4
s32 Player_GetExplosiveHeld(struct Player* player); // 0x1D42B4
// mm's CollisionCheck_SpawnShieldParticles takes (play, v); MM3D's also takes a third argument, 8 from EnFz_Damaged.
void CollisionCheck_SpawnShieldParticles(struct PlayState* play, Vec3f* v, s32 arg2); // 0x237868
void SoundSource_PlaySfxAtFixedWorldPos(struct PlayState* play, Vec3f* worldPos, s32 duration,
                                        u32 sfxId);  // 0x23AE54: duration converted signed
void Message_CloseTextbox(struct PlayState* play);   // 0x1EF018
f32 Math3D_Dist2D(f32 x0, f32 y0, f32 x1, f32 y1);   // 0x2EA84C
s32 Quake_GetNumActiveQuakes(void);                  // 0x18D9B4
void Interface_StartTimer(s16 timerId, s16 seconds); // 0x3B8008
s32 Pictograph_IsOn(void);                           // 0x4B0128
void Actor_ChangeCategory(struct PlayState* play, struct ActorContext* actorCtx, struct Actor* actor,
                          u8 actorCategory);                              // 0x211524
void Actor_MoveWithGravity(struct Actor* actor);                          // 0x212988
void Actor_MoveWithoutGravity(struct Actor* actor);                       // 0x494F34
void AudioOcarina_SetInstrument(u8 ocarinaInstrumentId);                  // 0x1DF230
void AudioOcarina_SetPlaybackSong(s8 songIndexPlusOne, u8 playbackState); // 0x1CEF54
void FUN_004bda38(void);                 // 0x4BDA38: mm's AudioOcarina_TerminaWallGenerateNotes, ambiguous
void FUN_004e52e4(u32 ocarinaFlags);     // 0x4E52E4: mm's AudioOcarina_StartDefault, ambiguous
struct OcarinaStaff* FUN_001cf240(void); // 0x1CF240: mm's AudioOcarina_GetPlaybackStaff, ambiguous
struct OcarinaStaff* FUN_001c9cbc(void); // 0x1C9CBC: mm's AudioOcarina_GetRecordingStaff, ambiguous
struct OcarinaStaff* AudioOcarina_GetPlayingStaff(void);                                 // 0x464AA0
void FUN_004365b0(void);                                                                 // 0x4365B0
void FUN_004bda94(s32 arg);                                                              // 0x4BDA94
void FUN_004dba58(void);                                                                 // 0x4DBA58
void FUN_004e5348(s32 arg);                                                              // 0x4E5348
void FUN_004e53ac(u32 arg0, u8 arg1);                                                    // 0x4E53AC
void FUN_004e5418(s32 arg);                                                              // 0x4E5418
void FUN_004fe21c(s32 arg0, s32 arg1);                                                   // 0x4FE21C
f32 Math_SmoothStepToF(f32* pValue, f32 target, f32 fraction, f32 step, f32 minStep);    // 0x222FD8
s32 Math_StepToF(f32* pValue, f32 target, f32 step);                                     // 0x22CDFC
s32 FUN_0023cbac(f32* pValue, f32 target, f32 step);                                     // 0x23CBAC
s32 Math_AsymStepToF(f32* pValue, f32 target, f32 incrStep, f32 decrStep);               // 0x231D74
struct Actor* Item_DropCollectible(struct PlayState* play, Vec3f* spawnPos, u32 params); // 0x238174
bool Item_CanDropBigFairy(struct PlayState* play, s32 index, s32 collectibleFlag);       // 0x4D1810
s32 func_800A8150(s32 index);                                                            // 0x418D08
s32 func_800A817C(s32 index);                                                            // 0x493A18
s32 Actor_HasParent(struct Actor* actor, struct PlayState* play);                        // 0x389A78
s32 Actor_OfferCarry(struct Actor* actor, struct PlayState* play);                       // 0x3F090C
s32 Actor_HasNoParent(struct Actor* actor, struct PlayState* play);                      // 0x44C7A4
f32 FUN_00494fec(struct Actor* actor1, struct Actor* actor2);                            // 0x494FEC
s32 SkelAnime_Update(SkelAnime* skelAnime);                                              // 0x4E7918
// A second copy of SkelAnime_Update's body (0x4E7918), an inline function of its own: most actors' skeletons are
// updated through this one (595 calls, to 0x4E7918's 396).
s32 FUN_004cfab0(SkelAnime* skelAnime); // 0x4CFAB0
// MM3D's: frees a skeleton's joint tables (+0x80, +0x84, when the byte at +0x8A is set) and its model (+0x34);
// Destroy calls it on the actor's skeleton (267 calls). Mm has no counterpart.
void FUN_001fd148(SkelAnime* skelAnime); // 0x1FD148
// MM3D's limb callback: the limb's matrix in mtx (EnSnowman_PostLimbDraw).
typedef void (*SkelAnimePostLimbDrawMtx)(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* actor);
void SkelAnime_DrawOpa(SkelAnime* skelAnime, MtxF* mtx, void* overrideLimbDraw, SkelAnimePostLimbDrawMtx postLimbDraw,
                       struct Actor* actor,
                       s32 arg5); // 0x1FE904
// One branch into 0x22DC60 past its first instruction; where mm calls Animation_OnFrame (639 calls). The third
// argument is 2/3 at the calls read so far: MM3D's 30 frames a second against the N64 game's 20.
s32 FUN_004cfac0(SkelAnime* skelAnime, f32 frame, f32 arg2); // 0x4CFAC0
// The same function from its first instruction, a NOP the function table keeps as a piece of its own.
s32 FUN_0022dc60(SkelAnime* skelAnime, f32 frame, f32 arg2); // 0x22DC60
s32 FUN_0022dc64(SkelAnime* skelAnime, f32 frame, f32 arg2); // 0x22DC64: what FUN_0022dc60 and FUN_004cfac0 reach
// The skeleton's current frame, wrapped forward by 0x58 when negative (MM3D only); where mm reads skelAnime.curFrame.
f32 FUN_004ab850(SkelAnime* skelAnime); // 0x4AB850
// Sets the skeleton's play speed; MM3D calls it where mm stores skelAnime.playSpeed (func_80B2D140).
void FUN_004f7144(SkelAnime* skelAnime, f32 playSpeed); // 0x4F7144
f32 SkelAnime_GetPlaySpeed(SkelAnime* skelAnime);
void SkelAnime_SetCurFrame(SkelAnime* skelAnime, f32 curFrame);
f32 SkelAnime_GetStartFrame(SkelAnime* skelAnime);
f32 SkelAnime_GetEndFrame(SkelAnime* skelAnime);
void SkelAnime_SetEndFrame(SkelAnime* skelAnime, f32 endFrame);
f32 FUN_0022dd30(SkelAnime* skelAnime, f32 frame); // 0x22DD30: the current frame less another
// Always inlined, so the game has no copy of it. 17 placed functions need it, among them FUN_0037ca7c and FUN_002d376c:
// the game loads the value for the store alone, where a plain store shares a register with an equal constant. Of the 13
// placed functions that store the byte directly, 10 match with this as well. The name is ours.
static inline void SkelAnime_SetUnk89(SkelAnime* skelAnime, u8 value) {
    skelAnime->unk_89 = value;
}
// The body of Actor_ChangeAnimationByInfo (0x388C04), for functions that inline it, such as
// FUN_002e7fa8 (0x2E8074) and func_8099571C (0x432014, 0x43205C, 0x432090).
static inline void ChangeAnimationByInfoInline(SkelAnime* skelAnime, struct AnimationInfo* info, s32 index) {
    Actor_ChangeAnimationByInfo2(skelAnime, info, index);
    SkelAnime_SetUnk89(skelAnime, info[0].animation == 0 || info[0].animation == 16);
}
#ifdef __cplusplus
// mm's PlayerAnimation_Update (z_skelanime.c), which MM3D inlines: the update is a virtual function here.
static inline s32 PlayerAnimation_Update(struct PlayState* play, SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(play);
}
#endif
// A second one-store playSpeed setter, which the game calls (EnRat_Revive).
void FUN_00503620(SkelAnime* skelAnime, f32 playSpeed); // 0x503620
u8 func_001F3D5C(u8 item);          // 0x1F3B4C: mm's INV_CONTENT(item), the item in item's inventory slot
u8 Inventory_GetSlotItem(s32 slot); // 0x200E50: SaveData.items[slot]
u8 FUN_0023d784(s32 slot);          // 0x23D784: SaveData.masks[slot]
// Loads a cached object (0x656764) and sets one of its flags. EnMs_Wait calls both when the talk is accepted.
void FUN_0011d8bc(void);                                                // 0x11D8BC: the hint movie screen's main
void FUN_0011e364(void);                                                // 0x11E364: the hint movie screen's destroy
void FUN_0011e6b4(void);                                                // 0x11E6B4
void FUN_0012a724(void);                                                // 0x12A724
void FUN_00145a84(void* heap);                                          // 0x145A84
void FUN_00139098(void);                                                // 0x139098: clears five week event flags
void FUN_00139208(void);                                                // 0x139208
void FUN_001512fc(void);                                                // 0x1512FC: opens the color converter
void FUN_00129b78(u32 mask);                                            // 0x129B78
void FUN_00129cc8(u32 mask, s32 arg1);                                  // 0x129CC8
const char* FUN_00333d10(u32 index);                                    // 0x333D10: the path of a save file
s32 FUN_0014f7c0(const char* path);                                     // 0x14F7C0: whether the file is there
u32 FUN_00139694(const char* path);                                     // 0x139694: its size
void FUN_001331f8(u8* dest, const f32* color);                          // 0x1331F8: a colour as four bytes
void CommonData_Copy(struct CommonData* dest, struct CommonData* src);  // 0x5A49E4
struct Unk63C7E4* FUN_00169074(void);                                   // 0x169074
void FUN_00169118(struct Unk63C7E4* self, s32 index, s32 bit, s32 set); // 0x169118
s32 FUN_00611c50(struct Unk63C7E4* self, s32 index, s32 bit);           // 0x611C50, the bit FUN_00169118 sets
s32 Player_GetMask(struct PlayState* play);                             // 0x24B230
u8 FUN_001f5494(s32 maskIdMinusOne);                                    // 0x1F5494
// mm's Player_SetAutoLockOnActor, where EnRd_AttemptPlayerFreeze calls it.
void FUN_002d4b90(struct PlayState* play, struct Actor* actor);                            // 0x2D4B90
u8 Inventory_DeleteEquipment(struct PlayState* play, s16 equipment);                       // 0x31A850
s32 Actor_ChangeFocus(struct Actor* actor1, struct PlayState* play, struct Actor* actor2); // 0x389B20
void Audio_PlaySfx_MessageDecide(void);                                                    // 0x1AEE34
void Audio_PlaySfx_MessageCancel(void);                                                    // 0x1AE298
u8 Inventory_GetAmmo(u8 item);                                                             // 0x224CE8
u8 Item_CheckObtainability(u8 item);                                                       // 0x23569C
u8 FUN_001dae18(u8 slot);                  // 0x1DAE18: D_006273AC[slot], 0xFF for a slot with no count
extern u8 D_006273AC[];                    // 0x006273AC
void Inventory_SetAmmo(u8 item, s8 count); // 0x21D230
void FUN_002105d4(s16 slot, u8 item);      // 0x2105D4: MM3D's; stores an inventory slot's item where mm assigns it
void Player_SetEquipmentData(struct PlayState* play, struct Player* player);         // 0x22677C
void Message_BombersNotebookQueueEvent(struct PlayState* play, u16 event, s16 arg2); // 0x2202DC
void CollisionCheck_HitEffects(struct PlayState* play, Collider* at, ColliderElement* atElem, Collider* ac,
                               ColliderElement* acElem, Vec3f* hitPos);     // 0x4C8694
u8 FUN_004c8d28(s32 index);                                                 // 0x4C8D28: entry index of D_006232A8
s32 Math3D_CylVsCylOverlap(Cylinderf* ca, Cylinderf* cb, f32* overlapSize); // 0x436330
s32 Math3D_CylVsCylOverlapCenterDist(Cylinderf* ca, Cylinderf* cb, f32* overlapSize, f32* centerDist); // 0x4A7EFC
s32 Math3D_SphVsCylOverlap(Spheref* sph, Cylinderf* cyl, f32* overlapSize);                            // 0x486E40
s32 Math3D_SphVsCylOverlapCenterDist(Spheref* sph, Cylinderf* cyl, f32* overlapSize, f32* centerDist); // 0x4CDE7C
s32 Math3D_SphVsSphOverlap(Spheref* sphereA, Spheref* sphereB, f32* overlapSize);                      // 0x4E5274
void Math3D_DefPlane(Vec3f* va, Vec3f* vb, Vec3f* vc, f32* nx, f32* ny, f32* nz, f32* originDist);     // 0x269810
s32 Collider_QuadSetNearestAC(struct PlayState* play, struct ColliderQuad* quad, Vec3f* hitPos);       // 0x44FC5C
// Where mm calls Math3D_TriNorm, Math3D_TriVsSphIntersect and CollisionCheck_QuadAvgPoint
// (CollisionCheck_AC_QuadVsSphere).
void FUN_003dae00(TriNorm* tri, Vec3f* va, Vec3f* vb, Vec3f* vc);       // 0x3DAE00
s32 FUN_0023c818(Spheref* sphere, TriNorm* tri, Vec3f* intersectPoint); // 0x23C818
void FUN_004f040c(struct ColliderQuad* quad, Vec3f* avgPoint);          // 0x4F040C
void FUN_004745cc(struct PlayState* play, Vec3f* v);                    // 0x4745CC, mm's CollisionCheck_SpawnRedBlood
void CollisionCheck_RedBloodUnused(struct PlayState* play, struct Collider* col, Vec3f* v); // 0x4745C4
s32 CollisionCheck_SetATvsAC(struct PlayState* play, Collider* atCol, ColliderElement* atElem, Vec3f* atPos,
                             Collider* acCol, ColliderElement* acElem, Vec3f* acPos, Vec3f* hitPos); // 0x4F8BD8
s32 Collider_InitCylinder(struct PlayState* play, ColliderCylinder* cyl);                            // 0x296978
s32 Collider_DestroyJntSph(struct PlayState* play, ColliderJntSph* jntSph);                          // 0x203404
s32 Collider_InitJntSph(struct PlayState* play, ColliderJntSph* collider);                           // 0x20D5C8
s32 Collider_SetJntSph(struct PlayState* play, ColliderJntSph* collider, struct Actor* actor,
                       struct ColliderJntSphInit* src, ColliderJntSphElement* elements); // 0x212A3C
s32 Collider_InitAndSetJntSph(struct PlayState* play, ColliderJntSph* jntSph, struct Actor* actor,
                              struct ColliderJntSphInit* src, ColliderJntSphElement* elements); // 0x41B978
s32 Collider_DestroyCylinder(struct PlayState* play, ColliderCylinder* cyl);                    // 0x2969E4
s32 Collider_DestroyQuad(struct PlayState* play, ColliderQuad* quad); // inlined by the linker (symbols/removed.csv)
s32 Collider_DestroySphere(struct PlayState* play, ColliderSphere* sphere); // likewise
s32 Collider_DestroyTris(struct PlayState* play, ColliderTris* tris);       // 0x34EF28
s32 Collider_SetCylinder(struct PlayState* play, ColliderCylinder* cyl, struct Actor* actor,
                         ColliderCylinderInit* src); // 0x2D8FF4
s32 Collider_SetCylinderType1(struct PlayState* play, ColliderCylinder* cyl, struct Actor* actor,
                              ColliderCylinderInitType1* init);
void Collider_UpdateCylinder(struct Actor* actor, ColliderCylinder* cyl);         // 0x2183FC
void Collider_SetCylinderPosition(ColliderCylinder* cyl, Vec3s* pos);             // 0x4F033C
s32 CutsceneFlags_Get(struct PlayState* play, s16 flag);                          // 0x2F374C
void Actor_SetClosestSecretDistance(struct Actor* actor, struct PlayState* play); // 0x44C7B8
s32 Collider_InitAndSetCylinder(struct PlayState* play, ColliderCylinder* cyl, struct Actor* actor,
                                ColliderCylinderInit* src); // 0x20D5EC
s32 Collider_InitAndSetQuad(struct PlayState* play, ColliderQuad* quad, struct Actor* actor,
                            ColliderQuadInit* src);                                                     // 0x20D6C4
void Collider_SetQuadVertices(ColliderQuad* quad, Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d);              // 0x22212C
s32 CollisionCheck_SetAC(struct PlayState* play, CollisionCheckContext* colChkCtx, Collider* collider); // 0x212BCC
s32 FUN_002130a4(struct PlayState* play, CollisionCheckContext* colChkCtx,
                 Collider* collider); // mm's CollisionCheck_SetOC
s32 CollisionCheck_SetAT(struct PlayState* play, CollisionCheckContext* colChkCtx, Collider* collider); // 0x2201E8
void CollisionCheck_SetOCvsOC(struct PlayState* play, Collider* leftCol, ColliderElement* leftElem, Vec3f* leftPos,
                              Collider* rightCol, ColliderElement* rightElem, Vec3f* rightPos,
                              f32 overlapSize);                                  // 0x4E91AC
s32 BgCheck_SphVsFirstWall(CollisionContext* colCtx, Vec3f* center, f32 radius); // 0x4DE290
s32 BgCheck_SphVsFirstPoly(CollisionContext* colCtx, Vec3f* center, f32 radius); // 0x230394
void FUN_001fc0ec(struct Actor* actor);                               // 0x1FC0EC, mm's Actor_UpdateVelocityWithGravity
void Actor_UpdatePos(struct Actor* actor);                            // 0x1FBCC8
void Math_ApproachF(f32* pValue, f32 target, f32 scale, f32 maxStep); // 0x548B70
void Inventory_ChangeAmmo(s16 item, s16 ammoChange);                  // 0x20E684
void Rupees_ChangeBy(s16 rupeeChange);                                // 0x2C157C
void AudioSfx_StopByPosAndId(Vec3f* pos, u32 sfxId);                  // 0x3B11A0
s32 Inventory_HasEmptyBottle(void);                                   // 0x3335F4
s32 Math_ScaledStepToS(s16* pValue, s16 target, s16 step);            // 0x22E13C
s32 FUN_0023d64c(s16* pValue, s16 target, s16 step, s32 divisor);     // 0x23D64C
s32 Player_IsFacingActor(struct Actor* actor, s16 maxAngleDiff, struct PlayState* play);            // 0x5085D4
void Play_SetupRespawnPoint(struct PlayState* play, s32 respawnMode, s32 playerParams);             // 0x226C98
bool Play_InCsMode(struct PlayState* play);                                                         // 0x1E0EF8
void Play_GetScreenPos(struct PlayState* play, Vec3f* worldPos, Vec3f* screenPos);                  // 0x1B2A14
s32 Player_SetCsActionWithHaltedActors(struct PlayState* play, struct Actor* csActor, u8 csAction); // 0x20420C
void Actor_SetControlStickData(struct PlayState* play, struct Input* input, f32 controlStickMagnitude,
                               s16 controlStickAngle);                              // 0x3ECD20
s32 Player_SetCsAction(struct PlayState* play, struct Actor* csActor, u8 csAction); // 0x46F51C
f32 Actor_WorldDistXZToActor(struct Actor* actorA, struct Actor* actorB);           // 0x236F4C
s16 Actor_WorldYawTowardActor(struct Actor* actorA, struct Actor* actorB);          // 0x231078
f32 Actor_WorldDistXYZToActor(struct Actor* actorA, struct Actor* actorB);          // 0x4E0BB0
void* Actor_FindSharedMemoryEntry(struct PlayState* play, s16 id);                  // 0x44C7E0
void* Actor_FreeSharedMemoryEntry(struct PlayState* play, s16 id);                  // 0x4B1524
void func_800B0DE0(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* primColor,
                   Color_RGBA8* envColor, s16 scale, s16 scaleStep); // 0x49A218
void func_800B0EB0(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* primColor,
                   Color_RGBA8* envColor, s16 scale, s16 scaleStep, s16 life);                        // 0x1F5548
void func_800B8C20(struct Actor* actorA, struct Actor* actorB, struct PlayState* play);               // 0x3C3210
void Actor_KillAllWithMissingObject(struct PlayState* play, struct ActorContext* actorCtx);           // 0x4E0AD4
s32 Actor_OtherIsTargeted(struct PlayState* play, struct Actor* actor);                               // 0x3F09D0
s32 Actor_IsTargeted(struct PlayState* play, struct Actor* actor);                                    // 0x3C3C8C
s16 Actor_TestFloorInDirection(struct Actor* actor, struct PlayState* play, f32 distance, s16 angle); // 0x2D8250
bool Player_HasMirrorShieldEquipped(struct PlayState* play);                                          // 0x41335C
struct Actor* Actor_FindNearby(struct PlayState* play, struct Actor* inActor, s16 actorId, u8 actorCategory,
                               f32 distance); // 0x26142C
// Show and hide one joint of a model (slots 5 and 6 of its unk_A0); EnHgo_Init hides joint 2 of skelAnime.model.
void FUN_0021aa04(struct Model* model, s32 jointIndex); // 0x21AA04
void FUN_0021aa14(struct Model* model, s32 jointIndex); // 0x21AA14
s8 FUN_0020bb00(struct Model* model, s32 jointIndex);   // 0x20BB00: whether the model shows the joint (slot 7)
void FUN_005ec12c(struct Model* model, u8 arg);         // 0x5EC12C: slot 16 of the model's unk_A0
// mm's Npc_TrackPoint (EnMaYto_Update's call); not named yet.
void FUN_0054abf8(struct Actor* actor, struct NpcInteractInfo* interactInfo, s16 presetIndex, s16 trackingMode);
s32 Player_InCsMode(struct PlayState* play);               // 0x1E71C0
s32 Player_GetEnvironmentalHazard(struct PlayState* play); // 0x1E806C
// MM3D only: resets the actor id at Player+0x12AEA to -1 when it is actorId
// (src/game/unsorted/player_talk_actor_id.cpp).
void FUN_0059c4f0(struct Player* player, s16 actorId);                                               // 0x59C4F0
void func_80122F28(struct Player* player);                                                           // 0x4D333C
void Actor_GetProjectedPos(struct PlayState* play, Vec3f* worldPos, Vec3f* projectedPos, f32* invW); // 0x1BFE30
u32 SurfaceType_GetData(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId, s32 dataIdx);       // 0x220574
u32 FUN_00220b3c(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId);                           // 0x220B3C
void Environment_ChangeLightSetting(struct PlayState* play, u8 lightSetting);                        // 0x21C2C0
f32 BgCheck_EntityRaycastFloor5_3(struct PlayState* play, CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId,
                                  struct Actor* actor, Vec3f* pos); // 0x190ED8
// MM3D's sine and cosine of a binary angle take it unsigned; callers pass it through s16 first, as mm's
// Math_SinS(s16) and Math_CosS(s16): an int argument is truncated to s16, then widened to u16 (z_obj_mure2.cpp).
f32 Math_CosU(u16 angle); // 0x229260
f32 Math_SinU(u16 angle); // 0x229298
static inline f32 Math_CosS(s16 angle) {
    return Math_CosU(angle);
}
static inline f32 Math_SinS(s16 angle) {
    return Math_SinU(angle);
}
Camera* Play_GetCamera(struct PlayState* play, s16 camId);                  // 0x21312C
s16 Play_CreateSubCamera(struct PlayState* play);                           // 0x175828
s32 Play_ChangeCameraStatus(struct PlayState* play, s16 camId, s16 status); // 0x181DFC
void func_800B3030(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale, s16 scaleStep,
                   s32 colorIndex, s32 arg7);                              // 0x4E1994: mm's, with one more argument
f32 Math3D_Dist2DSq(f32 x0, f32 y0, f32 x1, f32 y1);                       // 0x435BFC
void Player_PlaySfx(struct Player* player, u32 sfxId);                     // 0x1D2144
void FUN_001d8aec(Vec3f* pos, u32 sfxId);                                  // 0x1D8AEC, mm's Audio_PlaySfx_GiantsMask
void Play_EnableMotionBlur(u32 alpha);                                     // 0x1AFA94
void Play_DisableMotionBlur(void);                                         // 0x1BFE14
void FUN_001ef428(void);                                                   // 0x1EF428
s32 Play_SetCameraRoll(struct PlayState* play, s16 camId, s16 roll);       // 0x4A7668
void Play_CopyCamera(struct PlayState* play, s16 destCamId, s16 srcCamId); // 0x199F68
s32 FUN_00199f90(Camera* dstCam, Camera* srcCam);                          // 0x199F90: mm's Camera_Copy
void Play_SetMotionBlurAlpha(u32 alpha);                                   // 0x1B184C
s32 Math_StepToS(s16* pValue, s16 target, s16 step);                       // 0x1FC440
void Play_SetRespawnData(struct PlayState* play, s32 respawnMode, u16 entrance, s32 roomIndex, s32 playerParams,
                         Vec3f* pos,
                         s16 yaw);                                                 // 0x486C6C
void func_80169EFC(struct PlayState* play);                                        // 0x230CD4
void Math3D_RotateXZPlane(Vec3f* pointOnPlane, s32 angle, f32* a, f32* c, f32* d); // 0x435C10, s32 angle in MM3D
void Horse_RotateToPoint(struct Actor* actor, Vec3f* pos, s16 turnAmount);         // 0x411F6C
s32 Horse_IsActive(struct PlayState* play, struct ActorContext* actorCtx);         // 0x435B80
void FUN_00512adc(struct PlayState* play, ColliderElement* elem, s32 arg2); // 0x512ADC, MM3D's: called after a hit
void FUN_0043f6ec(struct Actor* actor, SkelAnime* skelAnime, AnimationInfo* animationInfo,
                  s32 animIndex);                // 0x43F6EC, MM3D's Actor_ChangeAnimationByInfo with the actor first
void Audio_PlaySfx_2(u32 sfxId);                 // 0x1E997C
void* FUN_005e80a4(void* dest, void* src);       // 0x5E80A4: FUN_005e7dcc unless they are the same; returns dest
struct ModelMaterial* FUN_001f26c8(void* model); // 0x1F26C8: a model's material (its +0xA0 object's vtable +0x24)
void FUN_001e884c(struct ModelMaterial* self, s32 bit); // 0x1E884C: sets one of the material's four flags
struct ModelMaterial;
void FUN_001e4d54(struct ModelMaterial* material, s32 index); // 0x1E4D54: sets bit index of the material's flags
void FUN_00610830(struct ModelMaterial* material, s32 index, Color_RGBAf* out);   // 0x610830: its constant colour index
void FUN_001e4a8c(struct ModelMaterial* material, s32 index, Color_RGBAf* color); // 0x1E4A8C: sets it
void FUN_005e7db4(struct ModelMaterial* material);                                // 0x5E7DB4
void FUN_005e7dc0(struct ModelMaterial* material);                                // 0x5E7DC0
void FUN_005e7d24(struct ModelMaterial* material, u32 value, MtxF* mtx);          // 0x5E7D24
void FUN_0059c1e0(struct Player* player, struct ModelMaterial* material, f32 distance); // 0x59C1E0
// 0x5E7CDC: sets the material's colour index
void FUN_005e7cdc(struct ModelMaterial* self, s32 index, f32 r, f32 g, f32 b, f32 a);
void FUN_005e7c70(struct ModelMaterial* self, s32 index, f32 a); // 0x5E7C70: sets its alpha, from 0 to 1
void FUN_001b6518(struct ModelMaterial* self, s8 value);         // 0x1B6518
void FUN_0021a1e4(void* self, Vec3f* pos, MtxF* mtx, Vec3f* scale, struct Color_RGBAf* color, void* arg5, void* arg6,
                  void* arg7);                                               // 0x21A1E4
void FUN_0021a1d4(void* self, const f32* coords);                            // 0x21A1D4: takes four pairs of floats
extern const f32 DAT_00623448[8];                                            // four such pairs, EffectSsFhgFlash_Init's
void FUN_004d7ea8(struct PlayState* play, u32 index, struct EffectSs* self); // 0x4D7EA8, mm's EffectSsFhgFlash_Draw
f32 FUN_00333c4c(struct PlayState* play, Vec3f* pos);                        // 0x333C4C
void EffectSsIceSmoke_Spawn(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale); // 0x4B5EA4
void Audio_MuteSeqPlayerBgmSub(s8 isMuted);                                                                // 0x487048
// A copy of FUN_004ab850: the skeleton's current frame, wrapped forward by 0x58 when negative (MM3D only).
f32 FUN_004d19ec(SkelAnime* skelAnime); // 0x4D19EC
s32 Collider_SetSphere(struct PlayState* play, ColliderSphere* sphere, struct Actor* actor,
                       ColliderSphereInit* src);                                                // 0x2B4C70
void Collider_SetTrisVertices(ColliderTris* tris, s32 elemIndex, Vec3f* a, Vec3f* b, Vec3f* c); // 0x4F0370
// Loads the index-th object's two resources (arg3 0 and 1) and returns one of them. EnSi_Init's index is 0x56.
void* FUN_00504ce8(void* arg0, struct PlayState* play, s32 index, s32 arg3); // 0x504CE8
s32 SubS_ChangeAnimationByInfoS(SkelAnime* skelAnime, AnimationInfoS* animationInfo,
                                s32 animIndex); // 0x26F484
s32 SubS_UpdateFidgetTables(struct PlayState* play, s16* fidgetTableY, s16* fidgetTableZ,
                            s32 tableLen); // 0x529D3C
// MM3D's animation change for the scrubs: the 0x10-byte entry's change (0x26F484), then a flag on the
// skeleton for one entry.
s32 FUN_00315444(SkelAnime* skelAnime, AnimationInfoS* animationInfo, s32 animIndex);      // 0x315444
void Environment_StartTime(void);                                                          // 0x33004C
void Environment_NewDay(struct EnvironmentContext* envCtx);                                // 0x412CA8
void Actor_PlaySeq_FlaggedKamaroDance(struct Actor* actor);                                // 0x4C6F38
void Environment_LerpAmbientColor(struct PlayState* play, Color_RGB8* to, f32 lerp);       // 0x1F4E2C
s32 SurfaceType_IsWallDamage(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId);     // 0x227BD8
s32 SubS_ArePlayerAndActorFacing(struct PlayState* play, struct Actor* actor, void* data); // 0x46B838
s16 Inventory_GetSkullTokenCount(s16 sceneId);                                             // 0x1DBEF8
s32 FUN_001cf004(struct PlayState* play);                                                  // 0x1CF004
s32 Inventory_IsMapVisible(s16 sceneId);                                                   // 0x547718
void Audio_PlayFanfare(u32 seqId, s32 arg1);                                               // 0x21E10C
void Audio_PlaySubBgm(u32 seqId);                                                          // 0x4073D8
// mm's Audio_IsSequencePlaying takes a u8 sequence id. This call passes the full word.
s32 Audio_IsSequencePlaying(u32 seqId);                                                                    // 0x1F0320
void FUN_001d8a2c(s32 arg0);                                                                               // 0x1D8A2C
s16 CutsceneManager_GetCutsceneCustomValue(s16 csId);                                                      // 0x3B9058
s16 CutsceneManager_GetLength(s16 csId);                                                                   // 0x411C14
s32 Collider_InitSphere(struct PlayState* play, ColliderSphere* sphere);                                   // 0x2658AC
void FUN_004d06c0(struct PlayState* play);                                                                 // 0x4D06C0
struct Model* FUN_00231cb0(struct PlayState* play, void* arg1, s32 objectId, s32 cmbIndex, s32 cmabIndex); // 0x231CB0
void DynaPoly_DeleteBgActor(struct PlayState* play, DynaCollisionContext* dyna, s32 bgId);                 // 0x49957C
s32 func_800B7128(struct Player* player);                                                                  // 0x2364B4
u8 FUN_0023d63c(struct PlayState* play);                                                                   // 0x23D63C
u16 Entrance_CreateFromSpawn(s32 spawn);                                                                   // 0x3DCA94
// mm's Entrance_GetTransitionFlags: the entrance table entry's transition flags.
u16 FUN_0018e58c(u16 entrance);                                                             // 0x18E58C
u32 SurfaceType_GetSceneExitIndex(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x222228
// MM3D's: func_003B9C2C's form that takes the object slot; EnTest2_Update keeps the model it makes.
void* FUN_004ee478(struct Actor* actor, struct PlayState* play, s32 objectSlot, s32 index, s32 arg4); // 0x4EE478
// Called where mm calls Audio_MuteAllSeqExceptSystemAndOcarina (EnWarpTag_GrottoReturn); not confirmed as it.
void FUN_001ea718(u16 duration); // 0x1EA718
// MM3D's PlayerAnimation_PlayOnceSetSpeed: the player's skeleton first, then play and an animation index.
void FUN_00228fcc(SkelAnime* skelAnime, struct PlayState* play, s32 animIndex, f32 playSpeed); // 0x228FCC
void FUN_00219ac4(SkelAnime* skelAnime, struct PlayState* play, s32 animIndex, f32 playSpeed); // 0x219AC4
void FUN_0021e194(struct PlayState* play, struct Player* self,
                  s32 movementFlags); // 0x21E194: mm's Player_AnimReplace_Setup
void FUN_00507e14(struct PlayState* play, struct Player* self, s32 animIndex); // 0x507E14
// 0x412C0C; the third argument, which it does not read, is where mm has textBoxPos
void FUN_00412c0c(struct PlayState* play, u16 textId, u8 textBoxPos);
// Where mm sets msgCtx.msgMode to MSGMODE_PAUSED (EnTest3_HandleTalk_LookAtPeephole).
void FUN_00606b1c(struct MessageWindow* window, s32 arg1); // 0x606B1C
void SubS_ChangeAnimationBySpeedInfo(SkelAnime* skelAnime, AnimationSpeedInfo* animationInfo, s32 nextAnimIndex,
                                     s32* curAnimIndex); // 0x2A2A54
// MM3D's: a test of the message window's state (+0x3DC); EnToto's spotlight check adds it.
s32 FUN_001df924(struct MessageWindow* window);               // 0x1DF924
f32 OLib_Vec3fDist(Vec3f* a, Vec3f* b);                       // 0x1BF4A8
struct Vec3f* FUN_0022323c(struct Player* player, s32 index); // 0x22323C: &player->bodyPartsPos[index]
void FUN_004c3660(EffectBlure* blure);                        // 0x4C3660 (MM3D only: on a blure effect)
void FUN_00226120(MtxF* mtx, s32 mode, f32 rad);              // 0x226120 (Matrix_RotateY on a matrix of the caller's)
// mm's Matrix_TranslateRotateZYX on a matrix of the caller's.
void FUN_0046bcc8(MtxF* cmf, Vec3f* translation, Vec3s* rot); // 0x46BCC8
// mm's Matrix_RotateYS on a matrix of the caller's.
static inline void Mtx_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, BINANG_TO_RAD(angle));
}
void FUN_0022ae28(MtxF* mtx, s32 mode, f32 rad);            // 0x22AE28 (Matrix_RotateZ on a matrix of the caller's)
s32 FUN_001b2468(const char* name, struct PlayState* play); // 0x1B2468 (MM3D only: a cutscene's id by its file name)
void EffectSsIceBlock_Spawn(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale); // 0x508FF8
void func_800B2B44(struct PlayState* play, struct Actor* actor, Vec3f* pos, f32 scale);                    // 0x34FD50
struct Unk1097F4* FUN_001f19e8(void); // 0x1F19E8 (MM3D only: what makes the models)
struct Model* FUN_001fd6f4(struct Unk1097F4* arg0, void* cmb,
                           void* arg2);                         // 0x1FD6F4 (MM3D only: makes a model of a CMB manager)
struct CmabResource* FUN_001f269c(ZARInfo* zarInfo, s32 index); // 0x1F269C: an archive's material animation by index
ZARInfo* FUN_00222240(s32 slot, struct PlayState* play);        // 0x222240: the archive of the object in a slot
struct Unk63BADC* FUN_001fe7d8(ZARInfo* zarInfo, s32 index);    // 0x1FE7D8
void FUN_0022d578(MtxF* mtx, Vec3f* axis, f32 angle); // 0x22D578 (Matrix_RotateAxisF into a matrix of the caller's)
// The SDK's table-based arctangent of y / x, cosine and sine, with angles in 128ths of pi (En_Pametfrog).
f32 FUN_001ee31c(f32 y, f32 x); // 0x1EE31C
f32 FUN_0022d688(f32 idx);      // 0x22D688
f32 FUN_001ee2a0(f32 idx);      // 0x1EE2A0
// The sine and cosine of a binary angle at once, from the table Math_SinU and Math_CosU read.
void FUN_001fe8c0(f32* sin, f32* cos, u16 angle);     // 0x1FE8C0
f32 FUN_0022de58(f32 x);                              // 0x22DE58 (mm's Math_FAcosF where EnBomChu calls it)
void FUN_0043f6b4(struct PlayState* play, u32 seqId); // 0x43F6B4
void FUN_004b4e44(struct PlayState* play, Vec3f* pos, s32 duration, u32 sfxId); // 0x4B4E44
void FUN_00516e78(struct PlayState* play, Vec3f* v, Vec3f* pos);                // 0x516E78
s32 FUN_0051445c(CollisionContext* colCtx, Vec3f* posA, Vec3f* posB, Vec3f* posResult, Vec3f* arg4,
                 struct CollisionPoly** outPoly, s32 checkWall, s32 checkFloor, s32 checkCeil, s32 checkOneFace,
                 s32* bgId, f32 radius); // 0x51445C: BgCheck_CameraLineTest1 with a radius and one more result
void FUN_0015d050(u32 seqId);            // 0x15D050
void FUN_0020e884(s32 arg);              // 0x20E884
// Where EnRz plays NA_BGM_ROSA_SISTERS from its position within maxDist (mm's sequence call at a position).
void FUN_0018d7e8(s32 seqPlayerIndex, Vec3f* pos, s32 seqId, f32 maxDist); // 0x18D7E8
void Actor_RequestQuakeAndRumble(struct Actor* actor, struct PlayState* play, s16 quakeY,
                                 s16 quakeDuration); // 0x3F08B0: MM3D's has no rumble
// The pushable block's callees (ObjOshihiki_Init, _SetGround and _CheckWall).
s32 BgCheck_EntityLineTest3(CollisionContext* colCtx, Vec3f* posA, Vec3f* posB, Vec3f* posResult,
                            CollisionPoly** outPoly, s32 checkWall, s32 checkFloor, s32 checkCeil, s32 checkOneFace,
                            s32* bgId, struct Actor* actor, f32 checkDist); // 0x516990
f32 BgCheck_EntityRaycastFloor6(CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId, struct Actor* actor,
                                Vec3f* pos, f32 chkDist);        // 0x50AF0C
void* FUN_0048e800(struct Actor* actor, struct PlayState* play); // 0x48E800: the actor's object, by objectSlot
struct CollisionHeader* FUN_0060a6f8(void* object, s32 index);   // 0x60A6F8: an object's collision header
// MM3D only: makes the actor's models, a (model slot, s32 index) pair each, up to NULL (ObjOshihiki_Init hands it
// the block's unk_210; EnSyatekiOkuta_Init makes two).
ZARInfo* FUN_001f4fec(struct Actor* actor, struct PlayState* play, ...); // 0x1F4FEC: returns the archive
// MM3D's model and skeleton setup (mm's SkelAnime_Init and SkelAnime_InitFlex). The actor's object's archive comes
// from Actor_GetObjectZARInfo (include/z3Dplay.h, FUN_0048e800 out of line).
// The CMB manager of file index of the archive's first type (models and skeletons), made on first use (0x4C bytes,
// its byte 0x2D set to arg2, 1 at almost every call), or NULL for an index past the type's file count. The name is
// zeldaret/oot3d's ZARInfo getters' (GetCMABByIndex, GetQDBByIndex: the same count test), for its first pointer
// array, which oot3d documents as the CMB managers; its callers build a model (0x1FD6F4) or a skeleton from it.
void* ZARInfo_GetCMBByIndex(ZARInfo* zarInfo, s32 index, u8 arg2); // 0x1F59F0
void* FUN_001987e0(ZARInfo* zarInfo, s32 index);                   // 0x1987E0 oot3d's ZARInfo::GetQDBByIndex
// The same count test for filetypeMap[9], returning unk_80[index]. Not GetQDBByIndex (that slot is [12], at 0x8C).
void* FUN_0019880c(ZARInfo* zarInfo, s32 index); // 0x19880C
// The same count test for filetypeMap[1], returning unk_64[index].
void* FUN_0022dd3c(ZARInfo* zarInfo, s32 index); // 0x22DD3C
// mm's Matrix_ReplaceRotation on cmf in place of the matrix stack's current one (mtxf_replace_rotation.cpp).
void FUN_0022cd1c(MtxF* cmf, MtxF* mf); // 0x22CD1C
// Constructs the skeleton in place (0x22904C, its vtable and cleared fields) and calls its virtual init (slot 3)
// with the rest; arg4 is the actor's unk_17C at every call. Returns 0. The game has two byte-identical copies.
s32 FUN_004c3b88(ZARInfo* zarInfo, struct PlayState* play, SkelAnime* skelAnime, void* cmb, void* arg4, s32 animation,
                 SkelJoint* jointTable, SkelJoint* morphTable,
                 s32 limbCount); // 0x4C3B88
s32 FUN_0046bf14(ZARInfo* zarInfo, struct PlayState* play, SkelAnime* skelAnime, void* cmb, void* arg4, s32 animation,
                 SkelJoint* jointTable, SkelJoint* morphTable,
                 s32 limbCount); // 0x46BF14
// MM3D's SkelAnime_Init by handle, as EnLookNuts_Init calls it: the actor's skeleton and first animation, and its
// joint and morph tables of limbCount SkelJoints; zeldaret/oot3d's FUN_00353c9c (actor, play, skelAnime, cmbIndex,
// csabIndex, jointTable, morphTable, limbCount). The archive, ZARInfo_GetCMBByIndex(.., skeleton, 1), then
// FUN_004c3b88's body with the actor's unk_17C; returns 0. Byte-identical to FUN_00222064.
s32 FUN_004e7848(struct Actor* actor, struct PlayState* play, SkelAnime* skelAnime, void* skeleton, s32 animation,
                 SkelJoint* jointTable, SkelJoint* morphTable,
                 s32 limbCount); // 0x4E7848
// zeldaret/oot3d's name: its EnKz_Init calls it as (&faceAnims, &skelAnime, 0, -1, -1) after the skeleton init, as
// MM3D's EnLookNuts_Init and NPC Inits do. faceAnims is MM3D's 0x1F0-byte block (three present flags, then three
// 0xA4-byte material animations from the skeleton's archive by index; -1 for none).
void SkelAnime_SetFaceAnimations(void* faceAnims, SkelAnime* skelAnime, s32 index0, s32 index1,
                                 s32 index2); // 0x609E60

// Set up a model's material for its actor's draw.
void FUN_00200db4(struct PlayState* play, struct Actor* actor, struct ModelMaterial* material); // 0x200DB4
void FUN_001feb28(struct PlayState* play, struct Actor* actor, struct ModelMaterial* material); // 0x1FEB28

void FUN_001b654c(struct ModelMaterial* self, s8 value); // 0x1B654C (MM3D only; EnKusa_Init passes 0)
s32 FUN_00406344(struct PlayState* play);                // 0x406344 (MM3D only: 3 once every 30 frames, else 1)
void FUN_003f3338(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* arg3, s16 gravity, s16 arg5, s16 arg6,
                  s16 arg7, s16 arg8, s16 scale, s16 arg10, s16 arg11, s32 life, s16 colorIdx,
                  s32 arg14); // 0x3F3338 (MM3D's leaf fragment spawner, EnKusa_SpawnFragments)
void FUN_0038e438(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* arg3, s16 gravity, s16 arg5, s16 arg6,
                  s16 arg7, s16 arg8, s16 scale, s16 arg10, s16 arg11, s32 life, s16 colorIdx, s32 arg14,
                  s32 arg15);        // 0x38E438 (MM3D's bush fragment spawner, EnKusa_SpawnFragments)
void FUN_004d196c(void* owner, ...); // 0x4D196C: frees each model slot (void**) up to NULL
// Deletes a model of what models are made in (FUN_001f19e8): its virtual destructor, then the maker's free.
void FUN_001ee4b4(void* mgr, void* model); // 0x1EE4B4
// MM3D's: called with the actor's object slot before func_003B9C2C makes its model.
void FUN_001f13a4(struct ObjectContext* objectCtx, s32 objectSlot); // 0x1F13A4
void FUN_0013c524(OsCriticalSection* cs); // 0x13C524: signals one of the critical section's waiters
void FUN_001218d8(s32* event);            // 0x1218D8: stores 1 with ldrex/strex
void FUN_001e4adc(void* model, Color_RGBAf* color, s32 arg2, s32 arg3); // 0x1E4ADC
void FUN_0022a690(struct Model* model, s32 materialIndex, s32 constantIndex, s32 arg3, f32 r, f32 g, f32 b,
                  f32 a); // 0x22A690: a constant colour of one of the model's materials
u32 SurfaceType_IsHorseBlocked(struct CollisionContext* colCtx, struct CollisionPoly* poly, s32 bgId); // 0x5032A0
void FUN_001fe898(void* model, MtxF* mtx);                          // 0x1FE898: sets a model's matrix (FUN_004f85b4)
void FUN_0020af54(struct Model* model, struct Unk63BDE4* callback); // 0x20AF54: sets its skeleton's limb callback
void FUN_0020a898(void* model, s32 arg1);                           // 0x20A898: draws a model (FUN_004f85b4)
// 0x1EEA40: returns the singleton at 0x727598, built on first use by 0x11F04C (which passes SceneGraph.cpp's location).
void* FUN_001eea40(void);
void* FUN_0018bd54(void);             // 0x18BD54: the same for the object at 0x7275A8
struct Unk63A044* FUN_0011ece0(void); // 0x11ECE0: the same for the object at 0x72768C
struct Unk727970* FUN_001882f8(void); // 0x1882F8: the same for the object at 0x727970
void FUN_0020a8b8(void* mgr, void* model,
                  s32 arg1);               // 0x20A8B8: queues the model with that singleton, then Model_Update
void Model_Update(struct Unk223EDC* self); // 0x223EDC
void FUN_001b3094(void* mgr, void* model, s32 arg1); // 0x1B3094
void FUN_0061c1bc(Camera* camera, s32 set);          // 0x61C1BC: sets or clears the camera's +0x144 bit 4
// 0x61C0C4: puts the camera's eye 180 from its at, behind the actor it follows
void FUN_0061c0c4(Camera* camera);
void FUN_0061c1e0(Camera* camera, s32 set);                       // 0x61C1E0: sets or clears the camera's +0x144 bit 5
void FUN_0049a2e8(struct PlayState* play, f32 scale, Vec3f* pos); // 0x49A2E8
s32 FUN_001bee4c(void);                                           // 0x1BEE4C
void FUN_0019048c(f32 mf[4][4], Vec3f* src, Vec3f* xyzDest, f32* wDest); // 0x19048C (mm's SkinMatrix_Vec3fMtxFMultXYZW)
void FUN_00198708(void* arg); // 0x198708: the screens call it with PlayState's unk_11010 when they close
s32 FUN_00190d48(PlayState* play, Vec3f* projectedPos, f32 distance, f32 scale, f32 downward, f32 w); // 0x190D48
s32 FUN_005dfd80(void* arg0);                                                                         // 0x5DFD80
f32 Math_Atan2F_XY(f32 x, f32 y);                                                                     // 0x26B228
void FUN_003b0f04(u8 targetVolume, u8 volumeFadeTimer);                                               // 0x3B0F04
void func_80169F78(struct PlayState* play);                                                           // 0x190940
void* FUN_00124cc8(void);                                                                             // 0x124CC8
void FUN_005e6aec(void* arg0, Color_RGBAf* color);                                                    // 0x5E6AEC
s32 FUN_00224424(SkelAnime* skelAnime, s32 animation);                                                // 0x224424
void FUN_0032d7dc(void);                                                                              // 0x32D7DC
struct Path* SubS_GetAdditionalPath(struct PlayState* play, u8 pathIndex, s32 limit);                 // 0x54B2D8
void FUN_0024a378(Vec3f* point, Vec3f* unitVec, Vec3s* rot, Plane* plane);                            // 0x24A378
f32 FUN_001e8770(void);                                                                               // 0x1E8770
void Player_UpdateBottleHeld(struct PlayState* play, struct Player* player, s32 item, s32 action);    // 0x1FB9BC
void Inventory_UpdateBottleItem(struct PlayState* play, u8 item, s8 slot);                            // 0x233288
DamageTable* DamageTable_Get(s32 index); // 0x3F19C0: the index-th of 23 tables, NULL past them (EnDns_Init's 0x16)
s32 Collider_InitAndSetSphere(struct PlayState* play, ColliderSphere* sphere, struct Actor* actor,
                              ColliderSphereInit* src); // 0x2B4D30
s32 Collider_InitAndSetTris(struct PlayState* play, ColliderTris* tris, struct Actor* actor,
                            struct ColliderTrisInit* src, ColliderTrisElement* elements); // 0x3C5C34
s32 Collider_InitTris(struct PlayState* play, ColliderTris* tris);                        // 0x296A30
s32 Collider_SetTris(struct PlayState* play, ColliderTris* tris, struct Actor* actor, struct ColliderTrisInit* src,
                     ColliderTrisElement* elements);                                            // 0x3C5A9C
void Collider_SetTrisVertices(ColliderTris* tris, s32 elemIndex, Vec3f* a, Vec3f* b, Vec3f* c); // 0x4F0370
void* FUN_00203a30(
    struct Actor* actor, struct PlayState* play, s16 objectId, s32 cmbIndex,
    s32 arg4); // 0x203A30: a model from another object's archive (func_003B9C2C's form taking an object id)
void Interface_SetAButtonDoAction(struct PlayState* play, u16 action); // 0x21FDA4
s32 Inventory_HasItemInBottle(u8 item);                                // 0x1E7858
void FUN_0041a3e0(struct PlayState* play);                             // 0x41A3E0, mm's Interface_InitMinigame
s32 FUN_004e04f4(struct PlayState* play);                              // 0x4E04F4
s32 Math3D_PointInSquare2D(f32 upperLeftX, f32 lowerRightX, f32 upperLeftY, f32 lowerRightY, f32 x, f32 y); // 0x435C78
void Environment_StopTime(void);                                                                            // 0x2EDA6C
void FUN_004de8a4(s16 camId);                                                                               // 0x4DE8A4
void Lib_Vec3f_TranslateAndRotateY(Vec3f* translation, s16 rotAngle, Vec3f* src, Vec3f* dst);               // 0x22AF68
u8 CFGU_SecureInfoGetRegion_ByValue(void); // 0x151BAC: a system byte (0x1622B0)
void Play_FillScreen(struct PlayState* play, s16 fillScreenOn, u8 red, u8 green, u8 blue, u8 alpha); // 0x486C38
void FUN_0020a72c(struct Player* player, s32 modelGroup); // 0x20A72C: MM3D's Player_SetModels
void FUN_001f0738(MtxF* mtx, Vec3f pos,
                  Vec3s* rot); // 0x1F0738 (mm's Matrix_SetTranslateRotateYXZ on a matrix of the caller's)
void Collider_UpdateSpheres(s32 limb, ColliderJntSph* jntSph, MtxF* mtx); // 0x50D064: mm's, with the limb's matrix
void Collider_UpdateSpheresElement(ColliderJntSph* jntSph, s32 index, struct Actor* actor); // 0x514D78

// 0x4CFA54: turns the actor toward what hit the ColliderJntSph's element at `index`; mm's func_800BE5CC
void FUN_004cfa54(struct Actor* actor, ColliderJntSph* collider, s32 index);
void FUN_002272ec(MtxF* src, Vec3s* dest, s32 flag); // 0x2272EC (mm's Matrix_MtxFToYXZRot)
void* FUN_00110220(void);                            // 0x110220 (MM3D only: the effect manager unk_998 belongs to)
void FUN_005db6dc(void* manager, void* arg1);        // 0x5DB6DC (MM3D only: frees unk_998)
void FUN_005dfc9c(void* arg0);                       // 0x5DFC9C (MM3D only)
s32 SurfaceType_IsIgnoredByProjectiles(CollisionContext* colCtx, struct CollisionPoly* poly, s32 bgId); // 0x1BFF5C
struct LightNode* FUN_001e77c4(struct PlayState* play, struct LightContext* lightCtx,
                               struct LightInfo* info); // 0x1E77C4: where mm calls LightContext_InsertLight
void FUN_001f1090(struct PlayState* play, struct LightContext* lightCtx,
                  struct LightNode* node); // 0x1F1090: where mm calls LightContext_RemoveLight
void FUN_00226094(Vec3f* pos, u32 sfxId);  // 0x226094: Audio_PlaySfx_AtPos's twin, where mm calls AudioSfx_PlaySfx
s32 FUN_0050f448(struct Actor* actor, struct PlayState* play, SkelAnime* skelAnime, s32 skeleton, s32 animation,
                 SkelJoint* jointTable, SkelJoint* morphTable, s32 limbCount, s32 arg8,
                 s32 arg9);             // 0x50F448: ObjKibako's skeleton setup (bank 1)
f32* FUN_002411ec(f32* dest, f32* src); // 0x2411EC: copies nine floats and returns dest
// Gives FUN_0050f448 the slots of objects arg8 and arg9.
s32 FUN_005083a8(struct Actor* actor, struct PlayState* play, SkelAnime* skelAnime, s32 skeleton, s32 animation,
                 SkelJoint* jointTable, SkelJoint* morphTable, s32 limbCount, s32 arg8, s32 arg9); // 0x5083A8
void FUN_002ea848(struct EnSob1* self, struct PlayState* play); // 0x2EA848: empty; EnSob1 stores it in changeObjectFunc
s32 SubS_FillCutscenesList(struct Actor* actor, s16 csIdList[], s16 numCutscenes); // 0x333BDC
s32 SubS_ActorPathing_Update(struct PlayState* play, struct ActorPathing* actorPath,
                             ActorPathingComputeFunc computePointInfoFunc, ActorPathingUpdateFunc updateActorInfoFunc,
                             ActorPathingUpdateFunc moveFunc, ActorPathingUpdateFunc setNextPointFunc); // 0x2BF97C
void SubS_ActorPathing_ComputePointInfo(struct PlayState* play, struct ActorPathing* actorPath);        // 0x2AF174
s32 SubS_ActorPathing_SetNextPoint(struct PlayState* play, struct ActorPathing* actorPath);             // 0x4D3390
s32 FUN_00289f84(struct PlayState* play, struct ActorPathing* actorPath);                               // 0x289F84
void FUN_004b15ec(struct Actor* actor);    // 0x4B15EC: mm's Actor_MoveWithoutGravityReverse (EnOt's func_80B5BED4)
void FUN_001d24e4(struct PlayState* play); // 0x1D24E4: MM3D's, after the Bombers' Notebook events of a seahorse given
s32 func_801242B4(struct Player* player);  // 0x21B87C
void FUN_005f2988(struct PlayHud* self);   // 0x5F2988: MM3D's; EnFu_Init passes it PlayState.unk_CCC4
void FUN_003db6a8(void);                   // 0x3DB6A8: where mm's func_80962F4C calls Audio_StopSubBgm
void FUN_002d3304(struct PlayState* play,
                  s16 perfectLettersType);         // 0x2D3304: mm's Interface_SetPerfectLetters (func_80962F4C)
void FUN_00208e4c(void** model);                   // 0x208E4C: frees the model at *model (EnFu_Destroy's ten)
void FUN_003e2df0(MtxF* mtx, u16 angle, s32 mode); // 0x3E2DF0 (Matrix_RotateXS on a matrix of the caller's)
void FUN_003e2f04(MtxF* mtx, u16 angle, s32 mode); // 0x3E2F04 (Matrix_RotateYS on a matrix of the caller's)
void FUN_0021e974(MtxF* mtx, s32 mode, f32 rad);   // 0x21E974 (where mm's EnFu_OverrideLimbDraw calls Matrix_RotateXS)
void EffectSsDeadDb_Spawn(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* prim,
                          Color_RGBA8* env, s16 scale, s16 scaleStep, s32 life); // 0x31B3A0

// 0x476158
void FUN_00476158(struct PlayState* play, u32 index, struct EffectSs* self);

// 0x4763E0
void FUN_004763e0(struct PlayState* play, u32 index, struct EffectSs* self);

struct Actor* func_800BC270(struct PlayState* play, struct Actor* actor, f32 distance, u32 dmgFlags); // 0x498CE0
struct Actor* func_800BC444(struct PlayState* play, struct Actor* actor, f32 distance);               // 0x4E8E90
void Inventory_DeleteItem(s16 item, s16 slot);                                                        // 0x1AFC8C
s32 FUN_0046870c(struct PlayState* play, s32 arg1);                                                   // 0x46870C
void Inventory_UnequipItem(s16 item);                                                                 // 0x41239C
struct Actor* SubS_FindActorCustom(struct PlayState* play, struct Actor* actor, struct Actor* actorListStart,
                                   u8 actorCategory, s16 actorId, void* verifyData,
                                   VerifyFindActorFunc verifyActorFunc);   // 0x4698C8
struct EnDoor* SubS_FindScheduleDoor(struct PlayState* play, s32 schType); // 0x41932C
s32 SubS_UpdateLimb(s16 newRotZ, s16 newRotY, Vec3f* pos, Vec3s* rot, s32 stepRot, s32 overrideRot,
                    MtxF* mtx); // 0x2A2B4C, mm's with the matrix it reads as an extra argument
s32 SubS_Offer(struct Actor* actor, struct PlayState* play, f32 xzRange, f32 yRange, s32 itemId,
               SubSOfferMode mode); // 0x2D4340
s16 SubS_ComputeTrackPointRot(s16* rot, s16 rotMax, s16 target, f32 slowness, f32 stepMin,
                              f32 stepMax); // 0x5495D0
s32 SubS_TrackPoint(Vec3f* target, Vec3f* focusPos, Vec3s* shapeRot, Vec3s* trackTarget, Vec3s* headRot,
                    Vec3s* torsoRot, TrackOptionsSet* options); // 0x24A114
s32 SubS_TrackPointStep(Vec3f* worldPos, Vec3f* focusPos, s16 shapeYRot, Vec3f* yawTarget, Vec3f* pitchTarget,
                        s16* headZRotStep, s16* headXRotStep, s16* torsoZRotStep, s16* torsoXRotStep,
                        u16 headZRotStepMax, u16 headXRotStepMax, u16 torsoZRotStepMax,
                        u16 torsoXRotStepMax);                                                  // 0x411860
void Scene_SetExitFade(struct PlayState* play);                                                 // 0x22A5E8
s32 Play_SetCameraAtEyeUp(struct PlayState* play, s16 camId, Vec3f* at, Vec3f* eye, Vec3f* up); // 0x4A758C
s32 Player_UpdateOverrideInput(struct PlayState* play, struct PlayerOverrideInputEntry* entry,
                               f32 distXZRange); // 0x449F4C
s32 Player_InitOverrideInput(struct PlayState* play, struct PlayerOverrideInputEntry* entry, u32 numPoints,
                             Vec3s* targetPosList);                            // 0x418B00
s32 Camera_AddQuake(Camera* camera, s32 arg1, s32 y, s32 countdown);           // 0x61C164
void Camera_SetTargetActor(Camera* camera, struct Actor* actor);               // 0x61BA68
s16 Camera_GetInputDirYaw(Camera* camera);                                     // 0x233164
void func_800E0348(Camera* camera);                                            // 0x1E4FDC
s16 Camera_GetCamDirYaw(Camera* camera);                                       // 0x22DF84
s16 FUN_0061bb7c(Camera* camera);                                              // 0x61BB7C
f32 Camera_QuadraticAttenuation(f32 xRange, f32 x);                            // 0x531154
s16 Camera_ScaledStepToCeilS(s16 target, s16 cur, f32 stepScale, s16 minDiff); // 0x19103C
f32 BgCheck_EntityRaycastFloor5_2(struct PlayState* play, CollisionContext* colCtx, CollisionPoly** outPoly, s32* bgId,
                                  struct Actor* actor, Vec3f* pos);                    // 0x22201C
s32 SurfaceType_GetFloorType(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x22189C
s32 FUN_00237588(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x237588 (mm's SurfaceType_GetMaterial)
u32 FUN_001e7708(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x1E7708
u32 FUN_001e86c0(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x1E86C0
u32 FUN_002371b4(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x2371B4
s32 BgCheck_EntityLineTest1(CollisionContext* colCtx, Vec3f* posA, Vec3f* posB, Vec3f* posResult,
                            CollisionPoly** outPoly, s32 checkWall, s32 checkFloor, s32 checkCeil, s32 checkOneFace,
                            s32* bgId); // 0x231C2C
s32 BgCheck_CameraLineTest1(CollisionContext* colCtx, Vec3f* posA, Vec3f* posB, Vec3f* posResult,
                            CollisionPoly** outPoly, s32 checkWall, s32 checkFloor, s32 checkCeil, s32 checkOneFace,
                            s32* bgId);                             // 0x1C003C
Vec3f* OLib_Vec3fDistNormalize(Vec3f* dest, Vec3f* a, Vec3f* b);    // 0x3F04F4, as in zeldaret/oot
void OLib_AddVecGeoToVec3f(Vec3f* dest, Vec3f* a, VecGeo* geo);     // 0x1B029C: mm's, the sum through dest
s32 Camera_SetViewParam(Camera* camera, s32 viewFlag, void* param); // 0x21B4A4
s32 Camera_ChangeStatus(Camera* camera, s16 status);                // 0x181E20
void Camera_Init(Camera* camera, View* view, CollisionContext* colCtx, struct PlayState* play); // 0x16B388
void func_0014E060(struct PlayState* play);                                                     // 0x14DF18
void FUN_0015e8e8(void);                                                                        // 0x15E8E8
void CommonData_Init(void);                                                                     // 0x15C95C
void* Effect_GetByIndex(s32 index);                                                             // 0x2174D4
typedef enum EffectType {
    /* 0 */ EFFECT_SPARK,
    /* 1 */ EFFECT_BLURE1,
    /* 2 */ EFFECT_BLURE2,
    /* 3 */ EFFECT_SHIELD_PARTICLE,
    /* 4 */ EFFECT_TIRE_MARK
} EffectType;
void Effect_Add(struct PlayState* play, s32* pIndex, EffectType type, u8 arg3, u8 arg4, void* initParams); // 0x237F44
// MM3D's EffectBlureInit1 (EnJso_Init): mm's colours, elemDuration, unkFlag and calcMode from 0x244, after 16
// elements of 36 bytes from 0x4 (built by an empty constructor, 0x5B4B48), then the PlayState and a byte.
typedef struct EffectBlureInit1 {
    /* 0x000 */ char unk_000[0x244];
    /* 0x244 */ u8 p1StartColor[4];
    /* 0x248 */ u8 p2StartColor[4];
    /* 0x24C */ u8 p1EndColor[4];
    /* 0x250 */ u8 p2EndColor[4];
    /* 0x254 */ s32 elemDuration;
    /* 0x258 */ s32 unkFlag;
    /* 0x25C */ s32 calcMode;
    /* 0x260 */ struct PlayState* play;
    /* 0x264 */ u8 unk_264;
} EffectBlureInit1;                                   // size = 0x268
void FUN_0023004c(void* blure, Vec3f* p1, Vec3f* p2); // 0x23004C (where mm calls EffectBlure_AddVertex)
void FUN_0045189c(EffectBlure* blure);                // 0x45189C (where mm calls EffectBlure_AddSpace)
// Where mm calls Matrix_Translate on the current matrix: dest = src translated by t (EnJso_PostLimbDraw).
void FUN_0020bba4(MtxF* dest, MtxF* src, Vec3f* t); // 0x20BBA4
// A matrix of the caller's moved by an offset. Always inlined, so the game has no copy of it; six placed functions need
// it, among them FUN_00496218 and FUN_0026b70c. The name is ours.
static inline void Mtx_Translate(MtxF* mtx, f32 x, f32 y, f32 z) {
    Vec3f v;

    v.x = x;
    v.y = y;
    v.z = z;
    FUN_0020bba4(mtx, mtx, &v);
}
// Where mm calls Actor_SpawnBodyParts (EnJso_PostLimbDraw): the limb's matrix and MM3D's two more arguments.
void FUN_004a27b4(struct Actor* actor, struct PlayState* play, s32 type, s32 limbIndex, MtxF* mtx, s32 arg5,
                  void* arg6); // 0x4A27B4
// MM3D's allocator with a source location (docs/source_file_attribution.md), the model constructor 0x1D7194 that
// EnJso_Init runs on what it allocates, and the value it stores first in each model.
void* FUN_001df978(void* heap, u32 size, const char* loc); // 0x1DF978
void* FUN_001da234(void);                                  // 0x1DA234
extern char DAT_0072f7f0[];                                // the heap EnJso_Init allocates its afterimage models from
// Called where EnJso_FallDownAndTalk opens the hint (MM3D only).
void FUN_00231fc8(struct Player* player, s32 arg1); // 0x231FC8
void FUN_0020b9ec(void* arg0, s32 arg1);            // 0x20B9EC

// 0x231FB8: calls FUN_00231fc8 on the player with 4
void FUN_00231fb8(struct PlayState* play);

// Where mm calls AudioSfx_SetChannelIO (EnJso_DashAttack), with the actor's position for its projected one.
void FUN_001aed18(Vec3f* pos, u32 sfxId, s32 arg2);                                  // 0x1AED18
void Effect_Init(struct PlayState* play);                                            // 0x137F28
struct PlayState* FUN_004518d4(void);                                                // 0x4518D4
s32 FrameAdvance_IsEnabled(struct PlayState* play);                                  // 0x21F030
void Effect_DrawAll(struct GraphicsContext* gfxCtx);                                 // 0x182DA4
void Effect_UpdateAll(struct PlayState* play);                                       // 0x16E520
void Effect_Destroy(struct PlayState* play, s32 index);                              // 0x1EF6EC
void Effect_DestroyAll(struct PlayState* play);                                      // 0x14E6A4
s32 View_ClearDistortion(View* view);                                                // 0x17230C
void Distortion_Init(struct PlayState* play);                                        // 0x1380C8
u16 BgCheck_GetBgCamSettingImpl(CollisionContext* colCtx, u32 bgCamIndex, s32 bgId); // 0x1779E8
u16 Play_GetActorCsCamSetting(struct PlayState* play, s32 csCamDataIndex);           // 0x17792C
s32 Camera_ResetActionFuncState(Camera* camera, s32 mode);                           // 0x1DBB74
s32 Camera_ChangeModeFlags(Camera* camera, s16 mode, u8 forceChange);                // 0x18B1C0
s16 Camera_ChangeSettingFlags(Camera* camera, s16 setting, s16 flags);               // 0x1DBA18
s32 Camera_ChangeActorCsCamIndex(Camera* camera, s32 bgCamIndex);                    // 0x181CFC
s32 Camera_ChangeSetting(Camera* camera, s16 setting);                               // 0x22A364
void FUN_001c10f0(Camera* camera);                                                   // 0x1C10F0: sets bit 2 of unk_144
void FUN_001c1104(Camera* camera);                                                   // 0x1C1104: clears it
void Magic_Reset(struct PlayState* play);                                            // 0x1EAAC8
void Magic_Add(struct PlayState* play, s16 magicToAdd);                              // 0x1EABE4
void FUN_00223118(void* mainScreen); // 0x223118: takes gUiScreens[UI_SCREEN_MAIN] where mm plays NA_SE_SY_GAUGE_UP
s32 FUN_0020f690(struct PlayState* play, Collider* col);         // 0x20F690: mm's Collider_ResetCylinderAC
s32 Collider_ResetQuadAT(struct PlayState* play, Collider* col); // 0x21EFF4
void FUN_0020eac4(struct Model* model, s32 constantIndex, s32 arg4, f32 r, f32 g, f32 b, f32 a); // 0x20EAC4
s32 FUN_001786f4(void* mainScreen); // 0x1786F4: takes it where mm resets the magic meter outline's colour
s32 Actor_TextboxIsClosing(struct Actor* actor, struct PlayState* play);               // 0x41A454
void Message_ContinueTextbox(struct PlayState* play, u16 textId);                      // 0x1CEC1C
void Message_StartTextbox(struct PlayState* play, u16 textId, struct Actor* actor);    // 0x21B8EC
void EffectSs_Spawn(struct PlayState* play, s32 type, s32 priority, void* initParams); // 0x22166C

// 0x1D8E78 (mm's EffectSs_Delete): stops the entry's sounds, resets it and moves it to another list
s32 FUN_001d8e78(struct EffectSs* effectSs, s32 arg1);

s16 Math_Atan2S_XY(f32 x, f32 y);                                            // 0x1BEEE0, runs on into Math_Atan2S
f32 Math3D_Cos(Vec3f* a, Vec3f* b);                                          // 0x246674
VecSph OLib_Vec3fToVecSph(Vec3f* vec);                                       // 0x1C84DC
void Audio_PlaySfx(u32 sfxId);                                               // 0x2004D4
void Actor_Noop(struct Actor* actor, struct PlayState* play);                // 0x2D8F54
f32 Rand_ZeroOne(void);                                                      // 0x20A6E8
u32 Rand_Next(void);                                                         // 0x14F414
f32 Rand_CenteredFloat(f32 scale);                                           // 0x22CDE0
s32 DynaPoly_IsBgIdBgActor(s32 bgId);                                        // 0x1F1068
struct DynaPolyActor* DynaPoly_GetActor(CollisionContext* colCtx, s32 bgId); // 0x222284
void DynaPolyActor_UpdateCarriedActorPos(CollisionContext* colCtx, s32 bgId, struct Actor* carriedActor); // 0x1F14EC
// Where mm calls SkinMatrix_SetScaleRotateYRPTranslate, SkinMatrix_Invert and SkinMatrix_Vec3fMtxFMultXYZ
// (DynaPolyActor_UpdateCarriedActorPos).
void FUN_001e43a0(MtxF* mf, f32 scaleX, f32 scaleY, f32 scaleZ, s16 rotX, s16 rotY, s16 rotZ, f32 x, f32 y,
                  f32 z);                                                                                // 0x1E43A0
s32 FUN_001f5684(MtxF* src, MtxF* dest);                                                                 // 0x1F5684
void FUN_0022452c(MtxF* mf, Vec3f* src, Vec3f* dest);                                                    // 0x22452C
u32 DynaPolyActor_TransformCarriedActor(CollisionContext* colCtx, s32 bgId, struct Actor* carriedActor); // 0x1EBA60
void FUN_001afc80(struct DynaPolyActor* dynaActor);                                                      // 0x1AFC80
f32 BgCheck_EntityRaycastFloor2(struct PlayState* play, struct CollisionContext* colCtx, struct CollisionPoly** outPoly,
                                Vec3f* pos);                                        // 0x4CFAC4
void func_800C0094(struct CollisionPoly* poly, f32 tx, f32 ty, f32 tz, MtxF* dest); // 0x227BF0
void CollisionHeader_GetVirtual(void* colHeader, struct CollisionHeader** dest);    // 0x4995F0
// The collision header at index in the actor's object, where mm passes the object's header (BgSinkaiKabe_Init).
void* FUN_00334434(struct Actor* actor, struct PlayState* play, s32 index); // 0x334434
s32 DynaPoly_SetBgActor(struct PlayState* play, struct DynaCollisionContext* dyna, struct Actor* actor,
                        struct CollisionHeader* colHeader); // 0x451440
void FUN_004d66a0(struct PlayState* play, struct DynaCollisionContext* dyna,
                  s32 bgId); // 0x4D66A0, mm's DynaPoly_DisableCollision
void FUN_004e9810(struct PlayState* play, struct DynaCollisionContext* dyna,
                  s32 bgId); // 0x4E9810, mm's DynaPoly_EnableCollision
void FUN_004e983c(struct PlayState* play, struct DynaCollisionContext* dyna,
                  s32 bgId); // 0x4E983C, mm's DynaPoly_DisableFloorCollision
void DynaPolyActor_Init(struct DynaPolyActor* dynaActor, s32 transformFlags); // 0x547B50
void DynaPolyActor_LoadMesh(struct PlayState* play, struct DynaPolyActor* dynaActor,
                            struct CollisionHeader* meshHeader); // 0x2466E4
#define OBJECT_SLOT_NONE -1
s32 Object_GetSlot(struct ObjectContext* objectCtx, s16 objectId);    // 0x1F55CC: MM3D returns a word
s32 Object_IsLoaded(struct ObjectContext* objectCtx, s32 slot);       // 0x1DF798
s8 SubS_IsObjectLoaded(s8 objectSlot, struct PlayState* play);        // 0x3DD978
s8 SubS_GetObjectSlot(s16 objectId, struct PlayState* play);          // 0x2BFEE0
void DynaPolyActor_SetActorOnTop(struct DynaPolyActor* dynaActor);    // 0x1F066C
void DynaPolyActor_SetSwitchPressed(struct DynaPolyActor* dynaActor); // 0x1F067C
// mm's, with one more argument at the end (MM3D passes 1 from ObjMure2's spawn).
// mm's Actor_Spawn, with a last argument MM3D adds (1 from Item_DropCollectible).
s32 Play_SetCameraAtEye(struct PlayState* play, s16 camId, Vec3f* at, Vec3f* eye); // 0x4BD4C8
s32 Play_SetCameraFov(struct PlayState* play, s16 camId, f32 fov);                 // 0x4CDAD8
void EffectSsDtBubble_SpawnCustomColor(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel,
                                       Color_RGBA8* primColor, Color_RGBA8* envColor, s16 scale, s16 life,
                                       s16 randXZ); // 0x500D04
void EffectSsDeadDd_Spawn(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* prim,
                          Color_RGBA8* env, s16 scale, s16 scaleStep, s16 alphaStep, s32 life); // 0x34FDE4
void EffectSsGSplash_Spawn(struct PlayState* play, Vec3f* pos, Color_RGBA8* primColor, Color_RGBA8* envColor, s16 type,
                           s16 scale); // 0x1DE0EC
void func_800B12F0(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale, s16 scaleStep,
                   s32 life); // 0x4D7380
void EffectSsBubble_Spawn(struct PlayState* play, Vec3f* pos, f32 yPosOffset, f32 yPosRandScale, f32 xzPosRandScale,
                          f32 scale);                                                   // 0x21FD54
s32 Actor_OfferTalkNearColChkInfoCylinder(struct Actor* actor, struct PlayState* play); // 0x3C3384
s32 Actor_OcarinaInteractionAccepted(struct Actor* actor, struct GameState* gameState); // 0x3F0924
void Actor_SpawnFloorDustRing(struct PlayState* play, struct Actor* actor, Vec3f* posXZ, f32 radius, s32 countMinusOne,
                              f32 randAccelWeight, s16 scale, s16 scaleStep, u8 useLighting); // 0x1F2CF4
struct Actor* Actor_SpawnEntry(struct ActorContext* actorCtx, struct ActorEntry* actorEntry, struct PlayState* play,
                               s32 arg3); // 0x15DA78
struct Actor* Actor_Spawn(struct ActorContext* actorCtx, struct PlayState* play, s16 actorId, f32 posX, f32 posY,
                          f32 posZ, s16 rotX, s16 rotY, s16 rotZ, s32 params, s32 arg10); // 0x22053C
struct Actor* Actor_SpawnAsChild(struct ActorContext* actorCtx, struct Actor* parent, struct PlayState* play,
                                 s16 actorId, f32 posX, f32 posY, f32 posZ, s16 rotX, s16 rotY, s16 rotZ,
                                 s32 params); // 0x22C8B8
struct Actor* Actor_SpawnAsChildAndCutscene(struct ActorContext* actorCtx, struct PlayState* play, s16 index, f32 x,
                                            f32 y, f32 z, s16 rotX, s16 rotY, s16 rotZ, s32 params, u32 csId,
                                            u32 halfDaysBits, struct Actor* parent, s32 arg13); // 0x1F49B8
void DynaPolyActor_SetHeavySwitchPressed(struct DynaPolyActor* dynaActor);                      // 0x1F0728
s32 DynaPolyActor_IsSwitchPressed(struct DynaPolyActor* dynaActor);                             // 0x486EF4
// DynaPolyActor_IsPlayerOnTop, as ObjSwitch_SetFloorSwitchSnapPlayerState calls it.
s32 FUN_004ec7dc(struct DynaPolyActor* dynaActor); // 0x4EC7DC
// DynaPolyActor_IsActorOnTop. The game has several copies of this code; this one is the danpei platforms'.
s32 FUN_00486ee4(struct DynaPolyActor* dynaActor);                       // 0x486EE4
s32 DynaPolyActor_IsHeavySwitchPressed(struct DynaPolyActor* dynaActor); // 0x4A7FFC

// The C library. armcc compiles memset(p, 0, n) to a call of __aeabi_memclr (0x16E4E0) and
// __sqrtf to one VSQRT (and __fabsf to one VABS); sqrtf, fabsf and bzero are the N64 game's names for them.
void* memset(void* s, int c, size_t n);
float sinf(float x); // 0x22A19C, which armcc links as __hardfp_sinf
float cosf(float x); // 0x22A024, which armcc links as __hardfp_cosf

// mm's Matrix_RotateYS inline, as FUN_00226120 is not called at 0x499018. Placed code only shows MTXMODE_APPLY.
static inline void Mtx_RotateYSInline(MtxF* cmf, s16 y, s32 mode) {
    f32 sin;
    f32 cos;
    f32 tempX;
    f32 tempZ;
    f32 rad = BINANG_TO_RAD(y);

    if (mode == MTXMODE_APPLY) {
        if (rad != 0) {
            sin = sinf(rad);
            cos = cosf(rad);

            tempX = cmf->mf[0][0];
            tempZ = cmf->mf[0][2];
            cmf->mf[0][0] = tempX * cos - tempZ * sin;
            cmf->mf[0][2] = tempX * sin + tempZ * cos;

            tempX = cmf->mf[1][0];
            tempZ = cmf->mf[1][2];
            cmf->mf[1][0] = tempX * cos - tempZ * sin;
            cmf->mf[1][2] = tempX * sin + tempZ * cos;

            tempX = cmf->mf[2][0];
            tempZ = cmf->mf[2][2];
            cmf->mf[2][0] = tempX * cos - tempZ * sin;
            cmf->mf[2][2] = tempX * sin + tempZ * cos;
        }
    } else {
        if (rad != 0) {
            sin = sinf(rad);
            cos = cosf(rad);
        } else {
            sin = 0.0f;
            cos = 1.0f;
        }

        cmf->mf[0][0] = cos;
        cmf->mf[0][1] = 0.0f;
        cmf->mf[0][2] = sin;
        cmf->mf[0][3] = 0.0f;
        cmf->mf[1][0] = 0.0f;
        cmf->mf[1][1] = 1.0f;
        cmf->mf[1][2] = 0.0f;
        cmf->mf[1][3] = 0.0f;
        cmf->mf[2][0] = -sin;
        cmf->mf[2][1] = 0.0f;
        cmf->mf[2][2] = cos;
        cmf->mf[2][3] = 0.0f;
    }
}

// mm's Matrix_RotateYS with MTXMODE_APPLY on a matrix of the caller's, out of line (0x4C3C00).
void FUN_004c3c00(MtxF* mtx, s16 y);

// mm's Matrix_RotateXS on a matrix of the caller's, inline; MM3D's takes the sine and cosine of the angle in radians.
static inline void Mtx_RotateXS(MtxF* cmf, s16 x, s32 mode) {
    f32 sin;
    f32 cos;
    f32 tempY;
    f32 tempZ;
    f32 rad = BINANG_TO_RAD(x);

    if (mode == MTXMODE_APPLY) {
        if (rad != 0) {
            sin = sinf(rad);
            cos = cosf(rad);

            tempY = cmf->mf[0][1];
            tempZ = cmf->mf[0][2];
            cmf->mf[0][1] = tempY * cos + tempZ * sin;
            cmf->mf[0][2] = tempZ * cos - tempY * sin;

            tempY = cmf->mf[1][1];
            tempZ = cmf->mf[1][2];
            cmf->mf[1][1] = tempY * cos + tempZ * sin;
            cmf->mf[1][2] = tempZ * cos - tempY * sin;

            tempY = cmf->mf[2][1];
            tempZ = cmf->mf[2][2];
            cmf->mf[2][1] = tempY * cos + tempZ * sin;
            cmf->mf[2][2] = tempZ * cos - tempY * sin;
        }
    } else {
        if (rad != 0) {
            sin = sinf(rad);
            cos = cosf(rad);
        } else {
            sin = 0.0f;
            cos = 1.0f;
        }

        cmf->mf[0][0] = 1.0f;
        cmf->mf[0][1] = 0.0f;
        cmf->mf[0][2] = 0.0f;
        cmf->mf[0][3] = 0.0f;
        cmf->mf[1][0] = 0.0f;
        cmf->mf[1][1] = cos;
        cmf->mf[1][2] = -sin;
        cmf->mf[1][3] = 0.0f;
        cmf->mf[2][0] = 0.0f;
        cmf->mf[2][1] = sin;
        cmf->mf[2][2] = cos;
        cmf->mf[2][3] = 0.0f;
    }
}

// mm's Matrix_RotateZS on a matrix of the caller's, inline; MM3D's takes the sine and cosine of the angle in radians.
static inline void Mtx_RotateZS(MtxF* cmf, s16 z, s32 mode) {
    f32 sin;
    f32 cos;
    f32 tempX;
    f32 tempY;
    f32 zero = 0.0;
    f32 one = 1.0;
    f32 rad = BINANG_TO_RAD(z);

    if (mode == MTXMODE_APPLY) {
        if (rad != 0) {
            sin = sinf(rad);
            cos = cosf(rad);

            tempX = cmf->mf[0][0];
            tempY = cmf->mf[0][1];
            cmf->mf[0][0] = tempX * cos + tempY * sin;
            cmf->mf[0][1] = tempY * cos - tempX * sin;

            tempX = cmf->mf[1][0];
            tempY = cmf->mf[1][1];
            cmf->mf[1][0] = tempX * cos + tempY * sin;
            cmf->mf[1][1] = tempY * cos - tempX * sin;

            tempX = cmf->mf[2][0];
            tempY = cmf->mf[2][1];
            cmf->mf[2][0] = tempX * cos + tempY * sin;
            cmf->mf[2][1] = tempY * cos - tempX * sin;
        }
    } else {
        if (rad != 0) {
            sin = sinf(rad);
            cos = cosf(rad);
        } else {
            sin = zero;
            cos = one;
        }

        cmf->mf[0][0] = cos;
        cmf->mf[0][1] = -sin;
        cmf->mf[0][2] = zero;
        cmf->mf[0][3] = zero;
        cmf->mf[1][0] = sin;
        cmf->mf[1][1] = cos;
        cmf->mf[1][2] = zero;
        cmf->mf[1][3] = zero;
        cmf->mf[2][0] = zero;
        cmf->mf[2][1] = zero;
        cmf->mf[2][2] = one;
        cmf->mf[2][3] = zero;
    }
}
#define sqrtf __sqrtf
#define fabsf __fabsf
static inline void bzero(void* s, size_t n) {
    memset(s, 0, n);
}
void* memcpy(void* dst, const void* src, size_t n);
// A float copied as its four bytes: armcc moves it through a core register (ldr/str). Used only where the
// game's bytes copy a float that way; plain assignment everywhere else (CONTRIBUTING section 6, the float-copy
// exception).
static inline void CopyF32(f32* dst, const f32* src) {
    memcpy(dst, src, sizeof(f32));
}
void Math_Vec3f_Copy(Vec3f* dest, Vec3f* src);
f32 Math_Vec3f_StepToXZ(Vec3f* start, Vec3f* target, f32 speed); // 0x1EBE4C
f32 Math_Vec3f_StepTo(Vec3f* start, Vec3f* target, f32 speed);   // 0x26BE74
void Math_Vec3s_ToVec3f(Vec3f* dest, Vec3s* src);
f32 Math3D_Vec3fDistSq(Vec3f* a, Vec3f* b); // 0x1CF034

// The lighter skeleton's (include/grezzo/class_0063a3b8.h) Animation_Change by index: 0x5A901C with the five floats,
// then the mode. loopStart is what the partial loops wrap to (its startFrame).
void FUN_005a9350(struct Unk63A3B8* skelAnime, s32 animation, u8 mode, f32 loopStart, f32 endFrame, f32 startFrame,
                  f32 playSpeed, f32 morphFrames);            // 0x5A9350
s32 FUN_0060a69c(struct Unk63A3B8* skelAnime, s32 animation); // 0x60A69C, Animation_GetLastFrame by index

// MM3D only: func_808B921C's warp waits while it returns nonzero.
s32 FUN_002f4990(void); // 0x2F4990

// mm's func_800A817C (Obj_Snowball2's call where mm has it): 0 for an index of 32 or more, else a byte of a table.
s32 FUN_00493a18(s32 index); // 0x493A18
// mm's func_800B0E48 (Obj_Snowball2's snow dust, where mm calls it): scale and scaleStep are s16.
void FUN_004d7334(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* primColor,
                  Color_RGBA8* envColor, s16 scale, s16 scaleStep); // 0x4D7334
// MM3D only: func_80B3A500 (Obj_Snowball2) scales its velocity by this of mm's per-frame factor squared (30 frames
// a second); what it computes is not checked.
f32 FUN_00618758(f32 x); // 0x618758
// MM3D only: EnNeoReeba_Init kills the actor when it returns nonzero.
s32 FUN_0046bfd8(struct PlayState* play); // 0x46BFD8
// MM3D only: makes count models of the actor's object, by index (-1 for none), into models; returns the object's
// archive. withUnk17C passes the actor's unk_17C on to each model.
ZARInfo* FUN_004ee530(struct Actor* actor, struct PlayState* play, s32 count, void** models, s32* indices,
                      s32 withUnk17C); // 0x4EE530
// mm's Actor_DrawDamageEffects, with the actor's matrix after the actor.
void FUN_0043f288(struct PlayState* play, struct Actor* actor, MtxF* mtx, Vec3f bodyPartsPos[], s16 bodyPartsCount,
                  f32 effectScale, f32 frozenSteamScale, f32 effectAlpha, u8 type); // 0x43F288
void Sram_IncrementDay(void);                                                       // 0x138C50
/* Small functions in src/game/unsorted/ that another file there calls. */
void FUN_00151f50(void* address, s32 value);          // 0x151F50: passes value to FUN_00162ec0
void FUN_00156b1c(struct Unk156B1C* self);            // 0x156B1C: clears its five words
struct Unk63BB04* FUN_001ccdb4(void);                 // 0x1CCDB4: returns the allocator at 0x6A3A48
void FUN_00151ce4(struct Unk63AF88* heap, void* ptr); // 0x151CE4: frees ptr into the heap
struct Unk63AF88* FUN_0014f0a8(void);                 // 0x14F0A8: the heap at 0x72F8C4
void FUN_00143790(struct Unk63C420* self, u8 index);  // 0x143790
void FUN_00143ef4(struct Unk13440C* self);            // 0x143EF4
void FUN_005d4ad4(struct Unk6A40B0* self);            // 0x5D4AD4: clears its two words
/* Functions in src/game/unsorted/, or not read yet, that Grezzo's classes and other files call. */
void FUN_00125d3c(struct Unk63C128* self);                       // 0x125D3C: clears its four words
void FUN_001108c4(s32 arg0);                                     // 0x1108C4: not read yet
void FUN_001162b0(void* gameState);                              // 0x1162B0: empty
struct UiOwner* FUN_0013908c(void);                              // 0x13908C: the game's system
s32 FUN_001517c0(void* obj);                                     // 0x1517C0: nonzero while obj is busy
struct Unk63A44C* FUN_00175a88(void);                            // 0x175A88
void FUN_001c2074(void* obj);                                    // 0x1C2074: initialises a 0x10-byte record
void FUN_001cc85c(void* self);                                   // 0x1CC85C
s32 FUN_0022b62c(struct Player* self);                           // 0x22B62C: mm's Player_FriendlyLockOnOrParallel
s32 Player_UpdateHostileLockOn(struct Player* self);             // 0x22BFA4
void FUN_001e74a0(struct Player* self, struct PlayState* play);  // 0x1E74A0
s32 FUN_0020ba34(struct Player* player);                         // 0x20BA34
s32 FUN_0020dc5c(struct PlayState* play, struct Player* self);   // 0x20DC5C: mm's Player_UpdateBodyBurn
u32 FUN_0021b868(struct Player* self);                           // 0x21B868: mm's Player_IsHoldingHookshot
bool func_80831194(struct PlayState* play, struct Player* self); // 0x1EEE94
s32 FUN_00220c90(struct PlayState* play, struct Player* self, s32 arg2); // 0x220C90: mm's func_80850734
s32 FUN_00230e44(struct PlayState* play, struct Player* self);           // 0x230E44: mm's func_808482E0
void FUN_0022f6d4(struct PlayState* play, struct Player* self);          // 0x22F6D4: mm's func_80848250
s32 FUN_0022bdb8(struct PlayState* play, struct Player* self, s32 arg2); // 0x22BDB8
void FUN_001ee910(struct PlayState* play, struct Player* self, s32 anim, f32 speed,
                  u32 sfxId);                                                       // 0x1EE910: mm's func_80834D50
s32 FUN_001ea950(struct PlayState* play, struct Player* self, f32 arg2, s32 scale); // 0x1EA950: mm's func_80837730
void FUN_0021fad8(struct Player* self,
                  struct PlayState* play); // 0x21FAD8: stands for mm's Player_AnimSfx_PlayFloorLand
s32 FUN_0022b518(struct PlayState* play, Actor* csActor, u8 csAction); // 0x22B518: stands for mm's Player_TryCsAction
void FUN_0021ba40(struct Player* self, struct PlayState* play);        // 0x21BA40, an action function not read yet

// 0x221488, mm's func_80839CD8
void FUN_00221488(struct Player* self, struct PlayState* play);
void FUN_0023ac3c(struct Player* self, struct PlayState* play);  // 0x23AC3C: mm's Player_Action_85
void FUN_0023af14(struct PlayState* play, Vec3f* pos, s16 arg2); // 0x23AF14: mm's EffectSsStick_Spawn
void FUN_0020347c(Vec3f* pos, u32 sfxId, s32 arg2, f32 arg3);    // 0x20347C
void Play_SaveAtStatue(struct PlayState* play, u16 entrance);
void FUN_002240e8(void* model, f32 x, f32 y, f32 z);                       // 0x2240E8: sets a model's translation
void FUN_0022df90(struct Player* self, struct PlayState* play);            // 0x22DF90, where mm calls func_8083A794
void FUN_00235048(struct Player* self, f32 speed, struct PlayState* play); // 0x235048
void FUN_00235c3c(struct Player* self, struct PlayState* play);            // 0x235C3C, where mm sets Player_Action_16
void FUN_00236874(struct Player* self, s16 yaw, struct PlayState* play);   // 0x236874: mm's func_8083AF8C
void FUN_001de070(struct Player* self, struct PlayState* play);            // 0x1DE070: mm's func_80836A5C
void FUN_005a1410(struct ItemScreen* self);                                // 0x5A1410: empty
void FUN_005a15a8(struct ItemScreen* self);                                // 0x5A15A8: clears cursorsShown
struct Unk63B5E0* FUN_005d8da4(void* block);                               // 0x5D8DA4: builds one in block
void FUN_005e4f24(struct Unk63BBB4* self, u32 mode);                       // 0x5E4F24
void FUN_005e5c64(struct Unk63C030Child* self);                            // 0x5E5C64: sets unk_007
void FUN_005e8324(void* self, void* part, void* arg2, s32 level);          // 0x5E8324
void FUN_005e840c(void* self, void* arg1, void* arg2, s32 level);          // 0x5E840C
void FUN_005e84e0(void* self, void* arg1, void* arg2, s32 level);          // 0x5E84E0
void FUN_005eac24(struct Unk63BCE4* self, u32 mode);                       // 0x5EAC24
void FUN_0059c0c0(struct Player* player, s32 flags);                       // 0x59C0C0
void FUN_0041245c(struct PlayState* play, void* model, MtxF* mtx);         // 0x41245C: draws the model with the matrix
void FUN_005018c8(void** arg0, void** arg1, void** arg2);                  // 0x5018C8: frees the two of each
void FUN_00182468(void* arg0, s32 arg1);                                   // 0x182468: not read yet
void FUN_0013c6ac(OsCriticalSection* cs);                                  // 0x13C6AC: initialises the critical section
void Audio_SetVolumeSetting(s32 volume);                                   // 0x14EB84
void FUN_005d0df8(void);                                                   // 0x5D0DF8
s32 FUN_0013d300(void);                    // 0x13D300: runs FUN_00161fa4 under a lock; 0 or an error code
void FUN_001421c8(void* self);             // 0x1421C8: not read yet
void FUN_001486cc(u32 amount);             // 0x1486CC: adds to a global
void FUN_00151b44(struct Unk5C718C* self); // 0x151B44: not read yet
void FUN_00160b9c(struct Unk160B9C* self, struct Unk160B9CDst* dst); // 0x160B9C: allocates dst's buffer
char* FUN_00199584(struct Unk199584* file);            // 0x199584: the data of the file, from the offset at +4
void FUN_0016239c(struct Unk16239C* self);             // 0x16239C: releases and clears the pointer at +0x18
void FUN_00162ec0(struct Unk162EC0* self, s32 value);  // 0x162EC0: stores value, kept to 2 or 3
void FUN_00162ee4(void* arg0, s32 value);              // 0x162EE4: does not read arg0
s32 FUN_0016a3f8(struct Unk198DE0* self);              // 0x16A3F8: the word found for the key at +0x14, or -1
void FUN_0017e218(struct Unk17E218* self);             // 0x17E218: clears two bytes
void FUN_00193e10(struct Unk193F34* self, void* arg1); // 0x193E10: clears unk_18; does not read arg1
u32 FUN_001c6798(struct Unk1C6798* self);              // 0x1C6798: the word found for the key at +0x4, or 0
void FUN_001cb960(struct Unk19347C* self, s32 i);      // 0x1CB960: clears a pair of words
void FUN_001081d4(void);                               // 0x1081D4: probably libctru's __sync_init
void FUN_00154fac(void** list, u8* link);              // 0x154FAC: takes the link off the list
struct Unk1D6F7C* FUN_001d6f7c(void);                  // 0x1D6F7C: D_006A3A48.unk_04
s32 FUN_001d9984(struct Unk1D9984* self);              // 0x1D9984: a halfword of the current slot, or -1
void FUN_00237624(struct PlayState* play, Vec3f* pos, u32 arg2); // 0x237624: not read yet
void FUN_00237958(struct PlayState* play, Vec3f* pos, u32 arg2); // 0x237958: not read yet
void FUN_00370a8c(SkelAnime* skelAnime, struct PlayState* play); // 0x370A8C: does not read play
void FUN_003d56d0(struct Actor* thisx, struct PlayState* play);  // 0x3D56D0: an actor's draw
void FUN_004ec774(struct PlayState* play);              // 0x4EC774: this and the next five set D_006890F4.flags bits
void FUN_00507a54(void);                                // 0x507A54
void FUN_00507a8c(struct PlayState* play);              // 0x507A8C
void FUN_00507abc(void);                                // 0x507ABC
void FUN_00507af4(void);                                // 0x507AF4
void FUN_0050c85c(void);                                // 0x50C85C
void FUN_00511728(void** model);                        // 0x511728: frees the model and clears the pointer
f32 FUN_00511e4c(f32 v0, f32 v1, f32 t);                // 0x511E4C: from v0 towards v1 by t
struct Unk5C713C* FUN_005c713c(struct Unk5C713C* self); // 0x5C713C: closes the handle at +0
/* Limb callbacks that do nothing: five override callbacks and a SkelAnimePostLimbDrawMtx. */
uint32_t FUN_0026b50c(void);                                                  // 0x26B50C
uint32_t FUN_002f0560(void);                                                  // 0x2F0560
uint32_t FUN_002f0b68(void);                                                  // 0x2F0B68
uint32_t FUN_002f0bec(void);                                                  // 0x2F0BEC
uint32_t FUN_003cf534(void);                                                  // 0x3CF534
void FUN_002bca38(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* actor); // 0x2BCA38
/* Called from several of Grezzo's classes in include/grezzo/. */
UiAnimPlayer* UiLayout_FindPlayer(UiLayout* layout, const char* name);                         // 0x151270
UiAnim* UiLayout_FindAnim(UiLayout* layout, const char* name);                                 // 0x169CF4
void UiAnimPlayer_Play(struct UiAnimPlayer* player, struct UiAnim* anim, s32 mode, f32 frame); // 0x191EAC
void UiAnimPlayer_SetAnim(struct UiAnimPlayer* player, struct UiAnim* anim);                   // 0x1C1154
void UiAnimPlayer_SetFrame(struct UiAnimPlayer* player, f32 frame);                            // 0x192984
void FUN_00161958(struct UiAnimPlayer* player); // 0x161958: clears playing
f32 FUN_00224454(f32 x, f32 y);                 // 0x224454: the remainder of x over y, as fmodf (UiAnimPlayer_SetFrame)
// 0x169170: sets a text widget's message, or hides it for -1; false when it did not fit
bool UiWidget_SetMessage(UiLayout* self, UiWidget* widget, s32 messageId, s32 color, s32 a, s32 b, s32 alignment);

struct Player* FUN_002f3c4c(struct PlayState* play); // 0x2F3C4C
s32 FUN_001c12b0(void);
void FUN_0026991c(u32 seqId);
s32 FUN_0011ea34(void);
s32 FUN_0011ee4c(void);
s32 FUN_0011e700(void);
s32 FUN_0011ed3c(void);
s32 FUN_0011e720(void);
s32 FUN_0011e88c(void);
u16 FUN_00233274(s32 a, s32 b, s32 c); // 0x233274: packs three numbers of 7, 5 and 4 bits
void FUN_0046bfb8(void);
void EffectSsSolderSrchBall_Update(struct PlayState* play, u32 index, struct EffectSs* self);
void FUN_004f3a48(struct PlayState* play, u32 index, struct EffectSs* self); // 0x4F3A48
void FUN_004f3d60(struct PlayState* play, u32 index, struct EffectSs* self); // 0x4F3D60
void FUN_00500e44(void);
void FUN_0052dea0(void);
void FUN_00124688(u32 arg0, u32 arg1);
void AnimPlayerList_Update(void* list);
struct Unk198784;
void FUN_00198784(struct Unk198784* self, s32 arg);
void FUN_0018a728(u16 muteMask); // 0x18A728: where mm calls AudioSfx_MuteBanks
void FUN_004cb21c(struct Actor* thisx, struct PlayState* play);
void FUN_002b8038(void);
void FUN_004ff040(void* owner, s32 count, void** slots);
bool FUN_0017697c(void);
void FUN_00486fdc(Vec3f* pos, s32 arg1);
void FUN_00311bc8(void);
void FUN_00540f5c(void);
void FUN_004c4840(void);
void FUN_001f17d0(struct Actor* thisx, struct PlayState* play);
void FUN_004951a0(struct Actor* thisx, struct PlayState* play);
void FUN_00502bc8(struct PlayState* play);
void FUN_00311394(void* self, struct PlayState* play);
struct Unk16A300;
s32 FUN_0016a300(struct Unk16A300* self, void* arg);
struct Unk1807B8;
s32 FUN_001807b8(struct Unk1807B8* self, void* arg);
u32 FUN_004de2d8(CollisionContext* colCtx, u32 mask);
s32 FUN_0060ca2c(void* self, void* arg);
struct Unk199900;
u32 FUN_00199900(struct Unk199900* self);
char* FUN_001b466c(void);
void FUN_001629d4(char* self);
s32 Camera_CheckValidMode(Camera* camera, s16 mode);
void FUN_0014d774(struct Unk14D774* self, u8* data); // 0x14D774
void Actor_SetSpeeds(struct Actor* actor, f32 speed);
struct Unk25839C;
void FUN_0057fc40(struct Unk25839C* self, struct PlayState* play); // 0x57FC40
struct Boss05;
void FUN_00281d48(struct Boss05* self, struct PlayState* play); // 0x281D48
struct EnPoSisters;
void FUN_0024f320(struct EnPoSisters* self, struct PlayState* play); // 0x24F320: mm's EnPoSisters_Investigating
void FUN_0053c7f8(struct EnPoSisters* self, struct PlayState* play); // 0x53C7F8: mm's EnPoSisters_AimlessIdleFlying
void FUN_0021d250(MtxF* mtx, s32 mode, f32 x, f32 y, f32 z);
struct Unk2F2380;
void FUN_0054cd08(struct Unk2F2380* self, struct PlayState* play);
void FUN_002b9dd8(void); // 0x2B9DD8
void FUN_00268d40(void); // 0x268D40
void FUN_002d0a50(void); // 0x2D0A50
struct Unk4D28F0;
void FUN_004d28f0(struct Unk4D28F0* self, struct PlayState* play); // 0x4D28F0
struct EnKnight;
void FUN_002f77e4(struct EnKnight* self, struct PlayState* play);
struct Boss07;
void FUN_0026fa2c(struct Boss07* self, struct PlayState* play);
struct EnBigslime;
void FUN_0027b74c(struct EnBigslime* self, struct PlayState* play);
void FUN_0032d9e8(s32 arg0);
struct EnFsn;
void FUN_002dd394(struct EnFsn* self, struct PlayState* play);
void FUN_0017e63c(uint8_t value);
s32 FUN_0015e674(struct PlayState* play);                          // 0x15E674
void FUN_004a5900(struct PlayState* play);                         // 0x4A5900
void FUN_00177bb4(s32* value, s32 target, s32 scale, s32 maxStep); // 0x177BB4
uint32_t FUN_0015a3dc(class SfxPlayMgr* self);                     // 0x15A3DC
void FUN_00174264(void);                                           // 0x174264
void FUN_0018e9f0(struct PlayState* play, s32 room, s32 arg2);     // 0x18E9F0, where mm calls MapDisp_SwapRooms
void FUN_0018eb1c(struct Actor* actor);    // 0x18EB1C: clears the third sub-camera's focal actor when it is the actor
void FUN_0018efb0(struct Actor* actor);    // 0x18EFB0: the same for the focal actor at sCutsceneMgr.play's +0x98C
s32 FUN_001775cc(struct PlayState* play);  // 0x1775CC
s32 FUN_00175ae0(struct PlayState* play);  // 0x175AE0
bool FUN_00177940(struct PlayState* play); // 0x177940: doesn't read play, which 0x160ECC passes (0x160FD0)
s32 FUN_001909a4(s32 hasPos, s32 index, u8 floor, f32 x, f32 z);                  // 0x1909A4
s32 Room_RequestNewRoom(struct PlayState* play, s8* roomNum, s32 room, s32 arg3); // 0x1F5120
void FUN_0014d638(struct PlayState* play, s8* roomNum);            // 0x14D638: the end of mm's Room_SetupFirstRoom
void FUN_001ae848(struct PlayState* play);                         // 0x1AE848, where mm calls MapDisp_Update
s32 FUN_001b2548(void);                                            // 0x1B2548, where mm calls MapDisp_GetPlayerStorey
void Map_InitRoomData(struct PlayState* play, s16 room, s32 arg2); // 0x2248B8
void Map_Update(struct PlayState* play);                           // 0x183634
void FUN_0014f3e4(void* data, u32 size, void* arg);                // 0x14F3E4: stores the scene info file and its size
void FUN_0014f3fc(void* data, u32 size, void* arg);                // 0x14F3FC: stores the scene archive and its size
void FUN_0014f0b4(struct PlayState* play);                         // 0x14F0B4
void FUN_0014efe4(struct Unk157D20* loader, struct PlayState* play, void* envCtx,
                  s32 arg3); // 0x14EFE4: requests rom:/kankyo/common.gar.lzs
void FUN_0014de64(struct Unk157D20* loader, struct Unk198690* skyboxCtx,
                  bool upsideDown);                           // 0x14DE64: requests rom:/kankyo/sky.gar.lzs
s32 Environment_IsSceneUpsideDown(struct PlayState* play);    // 0x18DA5C
void FUN_00160a90(void* data, u32 size, void* arg);           // 0x160A90
void FUN_0021a184(void* obj, struct ModelMaterial* material); // 0x21A184: the material keeps obj
f32 FUN_0016689c(f32 turns);                                  // 0x16689C
f32 FUN_00166838(f32 value);                                  // 0x166838
f32 FUN_00166898(f32 value);                                  // 0x166898
f32 FUN_0016681c(f32 value);                                  // 0x16681C
f32 FUN_001667fc(f32 value);                                  // 0x1667FC: a random number, not from value
void FUN_00156100(void);                                      // 0x156100
uint8_t FUN_001b8398(void);                                   // 0x1B8398: what FUN_0017e63c set

// 0x4C0DB8, where mm calls BgCheck_FindWaterBox
s32 FUN_004c0db8(PlayState* play, CollisionContext* colCtx, Vec3f* pos, f32 surfaceCheckDist, WaterBox** outWaterBox,
                 s32* outBgId);
struct Unk3E8170;
void FUN_002fca7c(struct Unk3E8170* self, struct PlayState* play);
struct Unk345FEC;
void FUN_00345f2c(struct Unk345FEC* self, struct PlayState* play);
void FUN_00411fbc(struct Unk345FEC* self, struct PlayState* play);
void FUN_0027a3c0(struct EnPoSisters* self, struct PlayState* play); // 0x27A3C0: mm's EnPoSisters_DamageFlinch
struct Boss02;
void FUN_003e8a74(struct Boss02* self, struct PlayState* play);
void FUN_0046cd90(struct Boss02* self, struct PlayState* play);
struct EnInvadepoh;
void FUN_00491bf8(struct EnInvadepoh* self);
void FUN_003bf7ac(struct EnInvadepoh* self, struct PlayState* play);
void FUN_004166a0(struct EnInvadepoh* self, struct PlayState* play);
void FUN_004c3180(void* arg0, s32 limbIndex, MtxF* mtx, Actor* self);
void FUN_004e2d64(struct Actor* thisx, struct PlayState* play);
void FUN_004e29b0(struct Unk3D3CB4* self, struct PlayState* play);
void FUN_003ea8b0(struct EnInvadepoh* self, struct PlayState* play);
void FUN_00191e88(struct UiAnimPlayer* player, struct UiAnim* anim, f32 frame);
struct EnSkb;
void FUN_003d5438(struct EnSkb* self, struct PlayState* play);
struct Unk2FDAC8;
void FUN_0055a12c(struct Unk2FDAC8* self, struct PlayState* play);
struct Unk17BFA4Entry* FUN_0017bfa4(struct Unk17BFA4* self, u32 handle);
void FUN_00130c10(struct Unk17BFA4Entry* self, f32 value);
void FUN_001c1f28(struct Unk17BFA4Entry* self, s32 frames); // 0x1C1F28
s32 FUN_004d1748(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk2F0150;
s32 FUN_002f0150(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk2F0150* self);
struct EnBombers;
void FUN_0056de74(struct EnBombers* self, struct PlayState* play); // 0x56DE74: mm's EnBombers_NpcBehavior
void FUN_001c1184(struct UiAnimPlayer* self);
struct Unk2FE044;
void FUN_0055b558(struct Unk2FE044* self, struct PlayState* play);
struct Unk3187A8;
void FUN_0052ab44(struct Unk3187A8* self, struct PlayState* play);
struct Unk32CC68;
void FUN_0052d220(struct Unk32CC68* self, struct PlayState* play);
bool FUN_004c2270(void* arg0, void* arg1, void** models);
void FUN_00248704(struct ObjUm* self, struct PlayState* play);
void FUN_005319bc(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk38C788;
s32 FUN_002eef60(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk38C788* self);
void FUN_002bba18(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk38F340;
s32 FUN_002ef130(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk38F340* self);
void FUN_002bba3c(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk39938C;
s32 FUN_002ef654(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk39938C* self);
void FUN_002bbda0(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_002bbe94(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
f32 FUN_001e4d68(f32 y, f32 x);                // 0x1E4D68, atan2f's arguments
void FUN_001835f8(const char* file, s32 line); // 0x1835F8, an assert's
void* FUN_0020b054(void* mgr, struct PlayState* play, s32 arg2, s32 arg3, s32 actorId, s32 arg5); // 0x20B054
// Stands where mm calls SubS_ActorPathing_Init.
void FUN_003b8bec(struct PlayState* play, Vec3f* worldPos, struct Actor* actor, struct ActorPathing* actorPath,
                  struct Path* paths, s32 pathIndex, s32 arg6, s32 arg7, s32 arg8, s32 arg9); // 0x3B8BEC
struct Path* SubS_GetDayDependentPath(struct PlayState* play, u8 pathIndex, u8 pathIndexNone,
                                      s32* startPointIndex); // 0x2BFDAC
s32 CollisionCheck_LineOCCheck(struct PlayState* play, struct CollisionCheckContext* colChkCtx, Vec3f* a, Vec3f* b,
                               struct Actor** exclusions, s32 numExclusions); // 0x4E171C
PosRot FUN_0016ea1c(struct Actor* actor);                                     // 0x16EA1C, mm's Actor_GetFocus
f32 FUN_0040ce5c(struct CollisionPoly* poly, Vec3f* point);                   // 0x40CE5C
void FUN_00246398(struct EnvironmentContext* envCtx, s32 lightSetting, s32 toSetting, f32 lerp); // 0x246398
void FUN_00502c14(struct PlayState* play);                                                       // 0x502C14
struct Unk63A514;
s32 FUN_005a9368(struct Unk63A514* skelAnime, f32 frame, f32 updateRate); // 0x5A9368
void FUN_004e9058(struct PlayState* play, struct Collider* collider,
                  Vec3f* pos);                                             // 0x4E9058, mm's CollisionCheck_GreenBlood
s32 Math3D_PointRelativeToCubeEdges(Vec3f* point, Vec3f* min, Vec3f* max); // 0x1D40D0
void EffectSsEnFire_SpawnVec3f(struct PlayState* play, struct Actor* actor, Vec3f* pos, s16 scale, s16 params,
                               s16 flags, s16 bodyPart);
struct Unk3A6A1C;
s32 FUN_00535ca0(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk3A6A1C* self);
void FUN_005345f0(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_003b67f0(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk39FF14;
s32 FUN_003250a4(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk39FF14* self);
void FUN_00325250(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_002c0dd8(struct SkelAnime* skelAnime, s8 materialIndex, s32 constantIndex, struct Color_RGBAf* color,
                  s32 arg4);
struct Unk3CD220;
void FUN_003cd220(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk3CD220* self);
struct Unk3F7CC0;
s32 FUN_00395ba0(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk3F7CC0* self);
s32 FUN_00411ae4(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_003e263c(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
u32 FUN_005357b4(void);
void FUN_00533650(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk2F0E74;
s32 FUN_002f0e74(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk2F0E74* self);
void FUN_002bd5c8(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_00536e60(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk44D95C;
void FUN_0024c920(struct Unk44D95C* self, struct PlayState* play);
s32 FUN_003ed100(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_003ed1cc(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_00419fe0(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
s32 FUN_0043fd08(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct EnKame* self);
struct Unk4CD03C;
s32 FUN_002f0bf4(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk4CD03C* self);
void FUN_002bd4d4(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk4D1C10;
void FUN_0043fc68(struct Unk4D1C10* self, struct PlayState* play);
s32 FUN_004c31c4(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct EnInvadepoh* self);
struct Unk2BC998;
void FUN_004acd0c(void* arg0, s32 limbIndex, MtxF* mtx, struct Unk2BC998* self);
s32 FUN_004c328c(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct EnInvadepoh* self);
void FUN_004acd30(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk503994;
void FUN_004ffa2c(struct Unk503994* self, struct PlayState* play);
struct Unk5485CC;
s32 FUN_002d6bc0(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk5485CC* self);
void FUN_002d6838(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk35DF54;
s32 FUN_002efdb8(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk35DF54* self);
void FUN_002bc70c(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk2EFFD0;
s32 FUN_002effd0(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk2EFFD0* self);
void FUN_002bc998(void* arg0, s32 limbIndex, MtxF* mtx, struct Unk2BC998* self);
struct Unk3631D4;
s32 FUN_00535a48(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk3631D4* self);
void FUN_005341b8(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk2BC4A4;
void FUN_002bc4a4(void* arg0, s32 limbIndex, MtxF* mtx, struct Unk2BC4A4* self);
struct Unk39ADD0;
s32 FUN_002efb68(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk39ADD0* self);
struct Unk396470;
s32 FUN_005354f4(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk396470* self);
struct Unk47DB60;
s32 FUN_004274a4(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk47DB60* self);
void FUN_0054603c(struct Actor* thisx, struct PlayState* play);
struct Unk3BEEDC;
void FUN_002ab834(struct Unk3BEEDC* self, struct PlayState* play);
struct EnBigslime;
void FUN_003e6c58(struct EnBigslime* self, struct PlayState* play);
void FUN_00474f74(struct Actor* thisx, struct PlayState* play);
struct Unk2D138C;
void FUN_002d1ba8(struct Unk2D138C* self, struct PlayState* play);
void FUN_00531d20(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_00532150(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk354FF0;
s32 FUN_0031f05c(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk354FF0* self);
void FUN_00536b68(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk38FE54;
s32 FUN_00452490(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk38FE54* self);
void FUN_00452720(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
s32 FUN_002ef854(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx); // 0x2EF854
s32 FUN_002ef3e8(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx); // 0x2EF3E8
s32 FUN_002f0084(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx); // 0x2F0084
void FUN_002bbf18(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk42EB84;
s32 FUN_002f08a4(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk42EB84* self);
void FUN_002bcff4(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk432EAC;
s32 FUN_002b28cc(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk432EAC* self);
void FUN_002b23c0(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk4DAB74;
s32 FUN_004bbbdc(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk4DAB74* self);
void FUN_004ccd10(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk3B9E44;
s32 FUN_0053603c(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk3B9E44* self);
void FUN_00534804(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
s32 FUN_002f026c(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk2BC998;
void FUN_002bcc60(void* arg0, s32 limbIndex, MtxF* mtx, struct Unk2BC998* self);
s32 FUN_002f075c(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_002bcf68(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_00425a58(struct EnFsn* self, struct PlayState* play);
void FUN_0057200c(struct EnStoneheishi* self, struct PlayState* play);
struct Unk3EB540;
void FUN_00382138(struct Unk3EB540* self, struct PlayState* play);
void FUN_00355f28(struct EnFsn* self, struct PlayState* play);
struct Unk5F5204;
struct Unk5F5370;
struct Unk5F7EAC;
bool FUN_005f5370(struct Unk5F5370* self);
void FUN_005f5290(struct Unk5F5204* self);
void FUN_005f5620(struct Unk5F5204* self);
void FUN_005f7eac(struct Unk5F7EAC* self);
void FUN_005f7f38(struct Unk5F7EAC* self);
struct Unk1B6BA0;
struct Unk5A1CF0;
struct Unk610CC8;
void FUN_001b6ba0(struct Unk1B6BA0* self, s32 arg1);
void FUN_001b6be4(struct Unk1B6BA0* self, s32 arg1);
void FUN_001b6c2c(struct Unk1B6BA0* self); // 0x1B6C2C: shows its second animation's last frame
void FUN_005a1c1c(struct Unk5A1CF0* self, s32 index);
bool FUN_00611208(struct Unk610CC8* self);
f32 FUN_004fd7a0(void); // 0x4FD7A0: D_006890F4's two floats at +0x2C and +0x30
f32 FUN_004fd7b0(void); // 0x4FD7B0
f32 FUN_0050ac74(void);
f32 FUN_0050acb8(void);
f32 FUN_0050acfc(void); // 0x50ACFC: the map x at the middle of the bottom screen
f32 FUN_0050ad40(void); // 0x50AD40: the map y there
bool FUN_005f7ff8(struct Unk5F7FF8* self);
bool FUN_005f8074(struct Unk5F8074* self);
void EnSob1_Idle(struct EnSob1* self, struct PlayState* play);
s32 FUN_002ef9e8(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_002bc1b8(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct Unk63B5F4;
s32 FUN_00146004(struct Unk63B5F4* self);
void FUN_002661cc(struct EnFsn* self, struct PlayState* play);
void FUN_003200fc(struct EnFsn* self, struct PlayState* play);
void FUN_00559838(struct EnKnight* self, struct PlayState* play);
void FUN_00515fc4(struct Actor* thisx, struct PlayState* play);
void FUN_00510dc4(struct Actor* thisx, struct PlayState* play);
struct Unk3793C0;
void FUN_0026f858(struct Unk3793C0* self, struct PlayState* play);
void FUN_00443fdc(struct EnEgol* self, struct PlayState* play);
void FUN_00478754(struct EnBigpamet* self, struct PlayState* play);
void FUN_0055e6f0(struct EnWf* self, struct PlayState* play);
void FUN_003422c8(struct DmStk* self, struct PlayState* play);
s32 FUN_004ac700(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
s32 FUN_0028f310(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_0028f380(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_002a3b70(struct EnKnight* self, struct PlayState* play);
struct Unk35930C;
void FUN_00266768(struct Unk35930C* self, struct PlayState* play);
void FUN_0058abc8(void);
struct Unk3C3D8C;
void FUN_0058b768(struct Unk3C3D8C* self, struct PlayState* play);
void FUN_0058c1a4(struct Unk3C3D8C* self, struct PlayState* play);
void FUN_00451534(struct Actor* thisx, struct PlayState* play);
struct Unk43FB78;
void Sram_ActivateOwl(u8 owlWarpId);
s32 FUN_0040fe44(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_0040fff4(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
void FUN_004131f0(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct ZARInfo* FUN_001e8010(s16 objectId, struct PlayState* play);
void func_800BC620(Vec3f* pos, Vec3f* scale, u8 alpha, struct PlayState* play);
s32 FUN_004d1784(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);
struct BgF40Switch;
void FUN_0058da2c(struct BgF40Switch* self, struct PlayState* play);
s32 Actor_TrackNone(Vec3s* headRot, Vec3s* torsoRot);
s32 Actor_TrackPoint(struct Actor* actor, Vec3f* target, Vec3s* headRot, Vec3s* torsoRot); // 0x331A5C
s32 FUN_001b2650(void); // 0x1B2650: read where mm reads gDbgCamEnabled
struct Unk4AEF90;
void FUN_003e973c(struct Unk4AEF90* self, struct PlayState* play);
struct Unk4B4AA0;
void FUN_00555e70(struct Unk4B4AA0* self, struct PlayState* play);
struct Unk4C3D18;
void FUN_0028999c(struct Unk4C3D18* self, struct PlayState* play);
struct Unk2A89D8;
void FUN_002a89d8(struct Unk2A89D8* self, struct PlayState* play);
struct Unk57BBE8;
void FUN_00587078(struct Unk57BBE8* self, struct PlayState* play);
void FUN_002cfbf8(struct Unk57BBE8* self, struct PlayState* play); // 0x2CFBF8
void FUN_003d49ac(struct EnRd* self, struct PlayState* play);
struct Unk4C8100;
void FUN_00528848(struct Unk4C8100* self, struct PlayState* play);
void FUN_00556fb8(struct EnThiefbird* self, struct PlayState* play);
void EnFirefly_DisturbDiveAttack(struct EnFirefly* self, struct PlayState* play);
s32 PTMU_GetStepHistory();
s32 FUN_0017b2d8(u8 rotation);
s32 FUN_0017b314(u32 handle, s32 arg1, s32 arg2, s16 arg3, s16 arg4);
s32 FUN_0017b370(u32 handle, s32 arg1, s32 arg2, s16 arg3, s16 arg4);
s32 FUN_0017b3cc(u32 handle, s32 arg1, s32 arg2, s16 arg3, s16 arg4);
s32 FUN_0017b428(u32 handle, s32 arg1, s32 arg2, s16 arg3, s16 arg4);
s32 FUN_0017b484(u16 lines);
s32 FUN_0017b4c0(u8 format);
s32 FUN_0017b4fc();
s32 FUN_0017b52c(u8 format);
s32 Y2RU_IsBusyConversion(s8* out);
s32 FUN_0017b5d4(u8 alignment);
s32 FUN_0017b610(u16 width);
s32 Y2RU_GetTransferEndEvent(u32* out);
s32 FUN_0017b688(u8 coefficient);
s32 FUN_0017b6c4(bool enable);
s32 FUN_0017b700(u16 alpha);
void FUN_0013caf0(s32 result, u32 pc);
void FUN_00192e1c(s32 result, u32 pc); // 0x192E1C: a fatal error report, through 0x121BFC
void FUN_0013f6f4(void);
u32 FUN_0013f458(void);
void FUN_0013f74c(void);
s32 APT_ReplySleepNotificationComplete(u32);
s32 APT_ReplySleepQuery(u32 appId, s32 reply);
s32 APT_NotifyToWait(u32);
s32 APT_IsRegistered(s32, s8* out);
s8 APT_IsRegistered_Locked(s32 arg0);
s32 CFGU_GetConfigInfoBlk2(void* out, u32 size, u32 id);
s32 Y2RU_DriverFinalize(void);
s32 FUN_0012ecb8(void);
void y2rExit(u32* handle);
void FUN_001622ec(void);                                       // 0x1622EC
void Input_ReadTouch(struct TouchInput* self);                 // 0x11618C
bool FUN_00122650(void* reader, struct TouchPanelStatus* out); // 0x122650
struct Unk1149F0;
struct Unk1149F0Sample;
s32 FUN_00122a84(void);
void FUN_001227b4(struct Unk1149F0* self);                                                        // 0x1227B4
void FUN_0012285c(struct Unk1149F0* self, struct Unk1149F0Sample* out, s32* count, s32 maxCount); // 0x12285C
s32 FUN_00151730(void);                                                                           // 0x151730
s32 FUN_001c1254(void* self); // 0x1C1254: unmaps shared memory and closes its handle
s32 FUN_001c1af8(void);       // 0x1C1AF8
struct Unk5DFEB0;
void FUN_002041d8(void* model);                                 // 0x2041D8
void FUN_001b3074(void* model, s32 arg1);                       // 0x1B3074
void FUN_0057d6e0(struct Actor* thisx, struct PlayState* play); // 0x57D6E0
s32 FUN_0013f384(void);                                         // 0x13F384
s32 FUN_001d9918(void);                                         // 0x1D9918
void FUN_005dfeb0(struct Unk5DFEB0* self, void* item);          // 0x5DFEB0
void FUN_001fbeb8(void* owner, ...);                            // 0x1FBEB8: the models, up to NULL
void FUN_004e1938(EffectBlure* self);                           // 0x4E1938
struct Unk5DFDDC;
s32 FUN_005dfddc(struct Unk5DFDDC* self, MtxF* mtx); // 0x5DFDDC
u32 FUN_005dc82c(u32 size, u32 count);               // 0x5DC82C: (size + 1) * count
#ifdef __cplusplus
class Unk5DC840;
void FUN_005dc840(Unk5DC840* self); // 0x5DC840
#endif
void FUN_00501df4(struct Actor* thisx, struct PlayState* play); // 0x501DF4
struct Unk61232C;
void FUN_006030a0(struct Unk61232C* self, u32 frame);           // 0x6030A0
void FUN_00417ebc(struct Actor* thisx, struct PlayState* play); // 0x417EBC
struct ItemScreen;
struct UiScreenContext;
void FUN_005a1358(struct ItemScreen* self, struct UiScreenContext* context); // 0x5A1358
s32 FUN_0018eab8(s32 seqPlayerIndex);                                        // 0x18EAB8: mm's AudioSeq_GetActiveSeqId
void FUN_004196cc(struct EnPoSisters* self, struct PlayState* play);         // 0x4196CC
void FUN_00270570(struct EnPoSisters* self, struct PlayState* play);         // 0x270570: mm's SpinBackToVisible
void FUN_004ba8b8(struct Actor* thisx, struct PlayState* play);              // 0x4BA8B8, a draw function
void FUN_005726d8(void);                                                     // 0x5726D8, not read yet

// 0x4DE8B4
s32 FUN_004de8b4(struct Actor* actor, struct PlayState* play, Model** models, struct Unk63BADC** arg3,
                 struct Unk63BADC** arg4);

void FUN_005d43b4(struct Unk5D43B4* self, s32 n); // 0x5D43B4: sets a decay rate from its number
s32 FUN_0026b51c(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx); // 0x26B51C
void FUN_00247944(void);                   // 0x247944, a PostLimbDraw, not read yet
void FUN_0014554c(struct Unk63D460* self); // 0x14554C: clears its four words
void FUN_003e2d88(void* model);            // 0x3E2D88: frees a model given directly
s32 FUN_003c2d50(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx); // 0x3C2D50
void FUN_003c2e1c(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);            // 0x3C2E1C
void FUN_00516e9c(struct PlayState* play, Vec3f* v, Vec3f* pos);                         // 0x516E9C
void FUN_005171ec(struct PlayState* play, Vec3f* v, Vec3f* pos);                         // 0x5171EC
void FUN_002bc9bc(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);            // 0x2BC9BC, a PostLimbDraw
void FUN_002ac1b4(void);                                                                 // 0x2AC1B4: empty
void EffectSsDust_Spawn(struct PlayState* play, u16 drawFlags, Vec3f* pos, Vec3f* velocity, Vec3f* accel,
                        Color_RGBA8* primColor, Color_RGBA8* envColor, s16 scale, s16 scaleStep, s16 life,
                        u8 updateMode);                            // 0x209434
void FUN_002b5ccc(struct Actor* thisx, struct PlayState* play);    // 0x2B5CCC: a horse's update, not read yet
void FUN_004e2bf0(struct Actor* thisx, struct PlayState* play);    // 0x4E2BF0: FUN_00510cc4's update, not read yet
void FUN_004e2980(struct Unk3D3CB4* self, struct PlayState* play); // 0x4E2980: draws a skeleton
void FUN_00506804(struct Actor* thisx, struct PlayState* play);    // 0x506804: FUN_00515828's update
void FUN_005067d8(struct Actor* thisx, struct PlayState* play);    // 0x5067D8: FUN_00515828's draw, not read yet
u32 FUN_00144b70(struct Unk1262E0* self, u32 value, u32 arg2);     // 0x144B70
void FUN_0015b4c4(s32 type, void* obj);                            // 0x15B4C4
void FUN_00157270(void* arg0, s32 arg1, u32 cullFace);             // 0x157270
void FUN_00157118(void* arg0, u32 cullFace, u16 arg2);             // 0x157118
void FUN_0018bb78(struct PlayState* play);                         // 0x18BB78: the game over's lights fade in
void FUN_0017b07c(void* arg0, s32 value);                          // 0x17B07C
u32 FUN_001804e0(void* self);                                      // 0x1804E0
struct UiElement* FUN_001b87fc(struct UiWidget* widget);           // 0x1B87FC: a widget's element of types 4 to 7
void FUN_001dace8(void* heap, void* ptr);                          // 0x1DACE8
s32 FUN_0014fb38(s32 count, s32 max);                              // 0x14FB38: ITEM_ICON_COUNT_* for a count
void FUN_00188354(struct PlayState* play);                         // 0x188354
void FUN_004cde68(u16 arg0, u16 arg1);                             // 0x4CDE68: D_006890F4's unk_4C and unk_4E
void FUN_004deab4(u16 value);                                      // 0x4DEAB4
u16 FUN_004dba28(void);                                            // 0x4DBA28: D_006890F4's unk_4C
u16 FUN_004e47cc(void);                                            // 0x4E47CC: D_006890F4's unk_4E
void FUN_004dba48(uint8_t value);                                  // 0x4DBA48
s32 Play_ClockStopped(struct PlayState* play);                     // 0x613E68: whether it is one of the moon's scenes
f32 FUN_001c667c(struct UiAnimPlayer* player);                     // 0x1C667C: its animation's last frame, or 0
void FUN_003c1e7c(struct Unk3C1E7C* self, s32 index);              // 0x3C1E7C
void FUN_00407310(s32 arg);                                        // 0x407310
// The GPU's number for an OpenGL enum of the texture combiner (FUN_00141d58).
u32 FUN_00156e64(u32 value);                                       // 0x156E64: a scale
u32 FUN_00156e8c(u32 value);                                       // 0x156E8C: a source
s32 FUN_00157908(u32 value);                                       // 0x157908: a color combine mode
s32 FUN_001579a0(u32 value);                                       // 0x1579A0: an alpha combine mode
s32 FUN_00157a38(u32 value);                                       // 0x157A38: a color operand
s32 FUN_00157b08(s32 value);                                       // 0x157B08: whether it is not 0x8579
s32 FUN_00157b18(u32 value);                                       // 0x157B18: an alpha operand
void FUN_00415f8c(struct Unk4C4D64* self, struct PlayState* play); // 0x415F8C: the action FUN_004c4d64 sets
void FUN_0024c368(struct Unk4DA8CC* self, struct PlayState* play); // 0x24C368: the action FUN_004da8cc sets
s32 FUN_0060d2ec(struct Unk1B5E04* self, s32 index);               // 0x60D2EC: one of a voice's variables
struct UiAnimPlayer;
void FUN_00179e40(struct UiAnimPlayer* player); // 0x179E40: sets it up, with no animation, at frame 0 and speed 1
s32 FUN_001ee25c(void);                         // 0x1EE25C: the class of FUN_0017a7e8's byte, 0 to 2
struct Unk610CC8;
bool FUN_00610cc8(struct Unk610CC8* self);           // 0x610CC8
bool FUN_00610c9c(struct Unk610CC8* self);           // 0x610C9C
void MainScreen_DrawMinimap(struct PlayState* play); // 0x2A3120
void FUN_00183634(struct PlayState* play);           // 0x183634
void FUN_005f35b0(void* self, s32 a);                // 0x5F35B0
void FUN_005f84d4(void* self, f32 value, f32 max);   // 0x5F84D4: places a gauge's bar and sets its length
bool FUN_001bd8d8(
    struct UiLayout* layout); // 0x1BD8D8: the gear screen's pictograph's state, which its slot 11 waits for
bool FUN_001c4b6c(struct UiLayout* layout); // 0x1C4B6C: whether the Telop layout shows the time
bool FUN_005f17fc(struct UiLayout* layout); // 0x5F17FC: the Map screen's page's, as FUN_005f8934 for a title bar
bool FUN_005f3894(struct UiLayout* layout); // 0x5F3894: its info's
void FUN_0016209c(OsLightEvent* event);     // 0x16209C: clears it
void FUN_0017a7f8(OsLightEvent* event, bool sticky);          // 0x17A7F8: sets it up, cleared
void FUN_0017a82c(OsLightEvent* event);                       // 0x17A82C: waits for it
void FUN_0017a900(OsLightEvent* event);                       // 0x17A900: signals it
void FUN_00140804(OsCriticalSection* cs);                     // 0x140804: FUN_00192c40
void FUN_00388814(Vec3s* dest, Vec3f* src);                   // 0x388814: mm's Math_Vec3f_ToVec3s
u32 FUN_001246b8(void);                                       // 0x1246B8
s32 FUN_0012384c(void);                                       // 0x12384C
void FUN_00124784(void* arg);                                 // 0x124784
void FUN_00192bdc(void* arg);                                 // 0x192BDC
void FUN_001c12c0(s32* year, s32* month, s32* day, s32 days); // 0x1C12C0
s32 FUN_00141818(s32 size, u32 type);                         // 0x141818
u32 FUN_00136240(struct Unk136240* self);                     // 0x136240
void nngxBindCmdlist(u32 list);                               // 0x1369F4
void nngxRunCmdlist(void);
void FUN_0010f0c8(u32 name);  // 0x10F0C8
void FUN_001175e8(u32 cap);   // 0x1175E8: given GL_DEPTH_TEST and GL_CULL_FACE
void FUN_0010eea0(u32 func);  // 0x10EEA0: given GL_LESS
void FUN_0010f000(u32 mode);  // 0x10F000: given GL_CCW
void FUN_0010edd8(u32 mode);  // 0x10EDD8: given GL_BACK
void FUN_00132b1c(u32 value); // 0x132B1C
struct Unk12593C;
void FUN_00156acc(struct Unk12593C* self); // 0x156ACC
void FUN_00136c28(u32 id, u32* out);       // 0x136C28
s32 FUN_00193ce4(void* self, struct Unk193F34** handle, s32 arg2,
                 void* arg3);                                                // 0x193CE4: starts a sound into the handle
u8 FUN_001c030c(struct Unk1C0280* self, s32 id, u32 flags, void* arg3);      // 0x1C030C
s32 FUN_0017bf64(void* self, struct Unk193F34** handle, s32 arg2, s32 arg3); // 0x17BF64: starts a sound into the handle
s32 FUN_0016a2b0(void* arg, struct Unk15A91CInfo* out);                      // 0x16A2B0
s32 FUN_0017bda0(void* arg0, s32 arg1);                                      // 0x17BDA0
s32 FUN_00166a14(struct Unk1669F0* self);                                    // 0x166A14
void FUN_0017bcfc(void* arg0, s32 arg1);                                     // 0x17BCFC
s32 FUN_0017f3b0(void* self, s32 arg1, s32 arg2, s32 arg3);                  // 0x17F3B0
s32 FUN_0017f264(void* self);                                                // 0x17F264
void FUN_001b4e08(void* mgr, void* arg1);                                    // 0x1B4E08
void FUN_001d6854(void* self, s8 value);                                     // 0x1D6854
s32 FUN_001d5d98(u32* event);
s32 FUN_001d95d0(u32* event);
s32 FUN_001d9648(u32* event);
void FUN_001da174(void* self, s32 arg1);             // 0x1DA174
uint32_t FUN_0022af58(struct Player* self);          // 0x22AF58
void FUN_001d2ec8(void* a, void* b, void* c, int d); // 0x1D2EC8
// Callbacks passed to FUN_001d2ec8.
void FUN_0022a97c(void);                                            // 0x22A97C, where mm sets Player_Action_Talk
void Player_Action_95(struct Player* self, struct PlayState* play); // 0x200764
void FUN_001e9e2c(struct Player* self, struct PlayState* play);     // 0x1E9E2C, where mm sets Player_Action_93
s32 FUN_001f54f0(struct CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x1F54F0
void FUN_001dd828(void);                                                          // 0x1DD828
void FUN_001e821c(struct Player* self, struct PlayState* play);                   // 0x1E821C: mm's func_80839E74
bool Player_ItemIsInUse(struct Player* self, s32 item);                           // 0x21E2BC
void FUN_001fc924(void);                                                          // 0x1FC924
void FUN_00203500(void);                                                          // 0x203500
void FUN_0012a3b4(struct Model* model, s16 value);                                // 0x12A3B4
s32 FUN_002bdf58(void* a, void* b, void* c);                                      // 0x2BDF58
void FUN_002f6dcc(void* self, s32 index);                                         // 0x2F6DCC
void FUN_0020b8b8(char* mgr, void* model);                                        // 0x20B8B8
void FUN_005ef200(void* self, s32 objectId, s32 index, struct PlayState* play);   // 0x5EF200
void FUN_005ef2bc(void* self);                                                    // 0x5EF2BC
uint32_t FUN_001df8b8(void);                                                      // 0x1DF8B8
void FUN_001b6574(s32 arg0, void* arg1);                                          // 0x1B6574
void FUN_0040e820(struct PlayState* play, struct Player* player, s32 arg2);       // 0x40E820
s32 FUN_00448140(void* self);                                                     // 0x448140
u8 FUN_00595e70(struct PlayState* play, s32 scene);                               // 0x595E70
void FUN_00502948(void);                                                          // 0x502948
void FUN_0051104c(f32 x, f32 y);                                                  // 0x51104C
void FUN_005d69cc(void* self);                                                    // 0x5D69CC
void FUN_005ffe98(struct Unk5FFE98* self, s32 arg);                               // 0x5FFE98
void FUN_005ffea8(void* self, s32 arg);                                           // 0x5FFEA8
void FUN_005ff8f0(struct Unk5FF8F0* self);                                        // 0x5FF8F0
void FUN_005ff9b0(struct Unk5FF8F0* self);                                        // 0x5FF9B0
void FUN_005ff830(struct Unk5FF8F0* self, u8 arg1, s32 sound);                    // 0x5FF830
void FUN_0011aee8(s32 count, u32* names);                                         // 0x11AEE8
void FUN_001294b8(void);                                                          // 0x1294B8
void FUN_0014887c(u32 screens);                                                   // 0x14887C
void GSPGPU_SetLcdForceBlack_WithSession(void);                                   // 0x154020
void FUN_00137634(u32 screen);                 // 0x137634: waits for a frame (0x400, 0x401, 0x402)
void FUN_0011ae00(s32 size, s32 requestCount); // 0x11AE00: storage for the bound command list
void FUN_0011b050(s32 count, u32* lists);      // 0x11B050: makes count command lists
// nngx's display buffers and command lists (FUN_00129390 is in nngx_state.cpp).
void FUN_001297d8(s32 n, u32* names);                                    // 0x1297D8: makes n buffer names
void FUN_00129288(u32 name);                                             // 0x129288: binds the buffer of that name
void FUN_00129390(u32 format, s32 width, s32 height, u32 location);      // 0x129390
void FUN_00129910(u32 pname, u32* out);                                  // 0x129910: reads the bound buffer
void FUN_001285a4(u32 program, u32 index, const char* name);             // 0x1285A4: names a vertex attribute
s32 FUN_00132afc(void);                                                  // 0x132AFC
u32 FUN_00132b0c(void);                                                  // 0x132B0C
void FUN_0012961c(void);                                                 // 0x12961C: splits the bound command list
void FUN_00129a44(void);                                                 // 0x129A44
void FUN_00129ad0(u32* a, s32* used, u32* b, u32* c);                    // 0x129AD0
void FUN_00136e00(u32 flags);                                            // 0x136E00
void FUN_001366cc(const u32* data, s32 size, u8 copy);                   // 0x1366CC
void FUN_001367ac(const u32* data, s32 size);                            // 0x1367AC
void FUN_00136e30(u32 list, u32 a, s32 used, u32 b, u32 c, u32 d, u8 e); // 0x136E30
void FUN_0013735c(u32 list, u32 a, s32 used, u32 b, u32 c, u32 d);       // 0x13735C
// Queues a GPU copy of a texture.
void FUN_001368b4(const void* input, s32 inWidth, s32 inGap, void* output, s32 outWidth, s32 outGap,
                  s32 size); // 0x1368B4
struct Unk1361BC;
void* FUN_0013618c(struct Unk1361BC* self, u32 attachment); // 0x13618C
void FUN_00124914(void* listener, const void* mtx);         // 0x124914: moves the listener to the matrix
struct PlayState;
s32 FUN_0011e5a0(struct PlayState* play); // 0x11E5A0
void FUN_0013921c(void);                  // 0x13921C
s32 FUN_001356bc(void);                   // 0x1356BC: the number of the text language
void FUN_00148ab0(GxCmdlist* list, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j,
                  s32 k);                                                                   // 0x148AB0
void FUN_00148d58(GxCmdlist* list, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h); // 0x148D58
void FUN_001c4514(void* self);                                                              // 0x1C4514
void FUN_001720e8(void* self);                                                              // 0x1720E8
void RemovedCall(void* arg); // stands for a call the linker made a NOP, whose callee is not known (symbols/removed.csv)
void FUN_001c449c(void* self);                                                                 // 0x1C449C
struct MoviePlayer* FUN_00158ae0(void);                                                        // 0x158AE0
char* FUN_0017b7d8(void* a, void* b, const void* c, s32 d, s32 e, s32 f);                      // 0x17B7D8
u32 FUN_001807d8(void* p);                                                                     // 0x1807D8
char* FUN_001f1398(void);                                                                      // 0x1F1398
s32 FUN_00492a50(void* self);                                                                  // 0x492A50
s32 FUN_0043b0a4(void* self);                                                                  // 0x43B0A4
void FUN_0013e958(s32 arg0);                                                                   // 0x13E958
s32 FUN_00435cac(void* tri, Vec3f* a, Vec3f* b, Vec3f* out1, Vec3f* out2);                     // 0x435CAC
s32 FUN_00507c94(void* sphere, void* line);                                                    // 0x507C94
void FUN_005ecf30(struct Unk5ECF30* self, const void* data);                                   // 0x5ECF30
void FUN_001d6ef4(void* mgr, void* voice);                                                     // 0x1D6EF4
void FUN_00239c2c(struct Player* player, struct PlayState* play);                              // 0x239C2C
void FUN_0022c284(struct PlayState* play, struct Player* player, s32 anim);                    // 0x22C284
void FUN_00160e94(struct Unk639D78* self);                                                     // 0x160E94
void FUN_0012b214(struct Unk639D78* self);                                                     // 0x12B214
void FUN_005ed700(void* self);                                                                 // 0x5ED700
void FUN_005ed380(void* self);                                                                 // 0x5ED380
void FUN_005e52e8(struct Unk5E52E8* self, u32 size);                                           // 0x5E52E8
void FUN_005f350c(void* self, s32 a, s32 b);                                                   // 0x5F350C
s32 FUN_00162258(void);                                                                        // 0x162258
s32 FUN_00162278(void* self, u32 size);                                                        // 0x162278
void FUN_00161294(void* entry);                                                                // 0x161294
void FUN_001983f8(struct Unk169AEC* self, ZARInfo* zarInfo, s32 i, u8 a, s32 b, s32 c);        // 0x1983F8
void FUN_004e9c44(void* self, void* a, void* b, void* c, void* d, u32 e, f32 x, f32 y, f32 z); // 0x4E9C44
struct EnWeatherTag;
// mm's func_80966608
s32 FUN_00444b50(struct EnWeatherTag* self, struct PlayState* play, s32 a, s32 b, u8 lightConfig,
                 u8 changeLightNextConfig, u16 changeDuration, u8 weatherMode);                         // 0x444B50
void FUN_0012b8c8(void* self, s32 a);                                                                   // 0x12B8C8
void FUN_0012c6a8(struct Unk63A44C* self, u32 queue);                                                   // 0x12C6A8
void FUN_001ca37c(void* self);                                                                          // 0x1CA37C
void FUN_001ca3e4(class OcarinaMgr* self);                                                              // 0x1CA3E4
void FUN_001ca0dc(void* self, u32 volume);                                                              // 0x1CA0DC
struct Actor* FUN_00172414(struct ActorContext* actorCtx, struct Actor* actor, struct PlayState* play); // 0x172414
void FUN_00191238(struct Actor* actor, struct PlayState* play);                                         // 0x191238
void CollisionCheck_ClearContext(struct PlayState* play, struct CollisionCheckContext* colChkCtx);      // 0x1743CC
void func_800BA798(struct PlayState* play, struct ActorContext* actorCtx);                              // 0x23E924
void FUN_005f0c34(void* self, s32 index);                                                               // 0x5F0C34
s32 FUN_001cdb04(struct Unk639D78* self);                                                               // 0x1CDB04
void FUN_0016b9b8(void* p, u32 size);                                                                   // 0x16B9B8
void FUN_00180aec(u32 b, u32 a, u32 c); // 0x180AEC: adds a request to copy c bytes from a to b to the command list
s32 GSPGPU_FlushDataCache_WithSession(void* p, u32 size); // 0x12F5C8: returns the result code
u32 FUN_0013ef14(u32 addr);                               // 0x13EF14: a virtual address's physical one
uint32_t FUN_001bd8b8(char* self);                        // 0x1BD8B8: a texture's height
uint32_t FUN_001bd8c8(char* self);                        // 0x1BD8C8: a texture's width
void FUN_001b8b3c(struct Unk1B8B3C* out, s32 width, s32 height, s32 down1, s32 across1, s32 down2,
                  s32 across2);                                                    // 0x1B8B3C
s64 FUN_00180158(const s64* n, s64 magic, s32 shift);                              // 0x180158
u32 FUN_0013ef10(u32 addr);                                                        // 0x13EF10: calls it
u32 FUN_00148678(u32 addr);                                                        // 0x148678: calls it
void FUN_001b8e1c(void* self, s32 id, s32 a, void* fn);                            // 0x1B8E1C
void FUN_001b8dcc(void);                                                           // 0x1B8DCC
void FUN_001b8fc8(void);                                                           // 0x1B8FC8
void FUN_001b8d7c(void);                                                           // 0x1B8D7C
struct Unk1B8F74* FUN_001b8f74(struct Unk1B8F74Owner* self, u32 id);               // 0x1B8F74
void FUN_00226e64(struct PlayState* play, struct Player* player, s32 anim, f32 a); // 0x226E64
s32 Player_GetIdleAnim(struct Player* self);
void FUN_001f8e28(struct Actor* thisx, struct PlayState* play);   // 0x1F8E28: mm's Player_Draw
void FUN_0032d0f0(void* self, struct CsCmdActorCue* cue);         // 0x32D0F0
void FUN_0054f770(void);                                          // 0x54F770
s32 FUN_004e45b8(void* self, void* play, s32 worn, f32 dist);     // 0x4E45B8
void FUN_0012d64c(s32 a);                                         // 0x12D64C
void FUN_0012947c(s32 index);                                     // 0x12947C
void FUN_001299ec(u32 value);                                     // 0x1299EC
void* FUN_00198dac(void* self);                                   // 0x198DAC
struct Unk198DE0Ref FUN_00198de0(struct Unk1BD4CC* info, u32 id); // 0x198DE0
void* FUN_005d5ae0(void* self);                                   // 0x5D5AE0
void FUN_0022b650(struct PlayState* play, Vec3f* pos, f32 scale); // 0x22B650
void* FUN_001cca4c(void);                                         // 0x1CCA4C
void FUN_0014952c(void* a, void* b, s32 size);                    // 0x14952C
void FUN_0012f7d0(void);                                          // 0x12F7D0
void FUN_0012f7e0(void);                                          // 0x12F7E0
void FUN_00148fac(void);                                          // 0x148FAC
void FUN_001d688c(void* wave, s32 a);                             // 0x1D688C
// The next animation task of the list (include/unk_229128.h), or NULL when it is full.
struct AnimTask* FUN_00232168(void* list, void* owner);                                               // 0x232168
void FUN_00232144(struct AnimTask* task, u8 vecCount, struct SkelJoint* dest, struct SkelJoint* src); // 0x232144
// mm's AnimTaskQueue_AddInterp; MM3D passes the skeleton and reads its limbCount.
void AnimTaskQueue_AddInterp(struct PlayState* play, struct SkelAnime* skelAnime, struct SkelJoint* base,
                             struct SkelJoint* mod, f32 weight);                     // 0x2290E8
void FUN_003b52f0(void);                                                             // 0x3B52F0
void FUN_003dc818(void* self, struct PlayState* play);                               // 0x3DC818
u32 FUN_001f8e18(struct Player* player);                                             // 0x1F8E18
void FUN_001dd0e0(struct PlayState* play, struct Player* player, s32 arg2);          // 0x1DD0E0
void FUN_001e4388(s32 both, f32 value);                                              // 0x1E4388
void FUN_001e4518(s32 both, f32 value);                                              // 0x1E4518
void FUN_005f325c(struct Unk5F325C* self);                                           // 0x5F325C
u32 FUN_0017ea60(struct Unk17EA60* self);                                            // 0x17EA60
struct UiElement* FUN_0017e938(struct UiWidget* widget);                             // 0x17E938
void FUN_005fd8c0(void* arg0, const char* text, s32 arg2);                           // 0x5FD8C0
void FUN_001674cc(void* p, s32 reg, s32 count, s32 inc, u32 mask, const void* data); // 0x1674CC
void FUN_00133b24(void* self, s32 hour, s32 minute);                                 // 0x133B24
void FUN_001486e4(void);                                                             // 0x1486E4
u32 FUN_001366b4(void);                                                              // 0x1366B4
void FUN_00148a14(void);                                                             // 0x148A14
void FUN_00136b5c(void);                                                             // 0x136B5C
void FUN_00159408(void* p);                                                          // 0x159408
void FUN_0017f85c(struct Unk169AEC* self);                                           // 0x17F85C
struct Unk169AEC* FUN_00169b30(struct Unk169AEC* self);                              // 0x169B30
void FUN_001e456c(void* p);                                                          // 0x1E456C
void FUN_00161570(void* p);                                                          // 0x161570
void FUN_00194528(void* t, s32 a);                                                   // 0x194528
u32 FUN_00194720(void); // 0x194720: the next random number, 16 bits
void FUN_00198838(struct Unk198838* self, struct UiLayout* layout, f32 frame);                             // 0x198838
void FUN_001fdb54(void* arg);                                                                              // 0x1FDB54
void FUN_001e62f0(struct Actor* a, struct PlayState* play, f32 speed);                                     // 0x1E62F0
void FUN_001ef444(struct Actor* a, struct PlayState* play);                                                // 0x1EF444
void FUN_0011f3a0(struct Unk139824* heap, void* ptr);                                                      // 0x11F3A0
s32 FUN_00160a08(void* p, void* e, s32 id);                                                                // 0x160A08
s32 FUN_0015d274(s16 csId);                                                                                // 0x15D274
s32 FUN_001c677c(struct Unk17C7AC* self, struct Unk1CDC6C* out);                                           // 0x1C677C
void FUN_001ff064(struct Model* model, s8 materialIndex, s32 constantIndex, Color_RGBAf* color, s32 arg4); // 0x1FF064
void FUN_001b311c(void* self);                                                                             // 0x1B311C
void FUN_00309e28(void* self, struct PlayState* play, s32 a, s32 b);                                       // 0x309E28
void LightContext_RemoveLight(struct PlayState* play, LightContext* lightCtx, LightNode* light);
void FUN_0059c0d4(struct Player* player, struct ModelMaterial* material, Vec3f* pos, f32 radius); // 0x59C0D4
// Decodes sampleCount samples of one frame. Read only as far as its arguments (308 bytes).
void FUN_005c753c(const u8* frame, s16* out, s16* history, const s16* coefs, s32 sampleCount); // 0x5C753C
void FUN_005c7760(void* voice, s32 mode);                                                      // 0x5C7760
void FUN_001d9928(struct UnkVoices* voices, u8 id);                                            // 0x1D9928
void FUN_001d9a30(struct UnkVoices* voices, u8 id);                                            // 0x1D9A30
void FUN_00224794(Vec3f* pos, u32 sfxId, f32 arg2, f32 arg3);                                  // 0x224794
s32 Math3D_LineVsSph(Spheref* sphere, Linef* line);
u32 FUN_00198b5c(struct Unk19416C* self);                                            // 0x198B5C
char* FUN_0014867c(s32 area);                                                        // 0x14867C
void* FUN_0017d650(void);                                                            // 0x17D650
u32* FUN_00154264(void);                                                             // 0x154264
void* FUN_001efc7c(LightContext* lightCtx, struct PlayUnk100* arg1, s32 arg2);       // 0x1EFC7C
struct Unk168600* FUN_00168600(struct Unk168600* self);                              // 0x168600
void FUN_001682a8(struct Unk168600* self, struct PlayState* play);                   // 0x1682A8
void FUN_00168400(struct Unk168600* self, s32 id);                                   // 0x168400: adds an entry for id
void FUN_00168050(struct Unk168050* self, struct PlayState* play);                   // 0x168050
const char* FUN_001d1eb8(const void* file);                                          // 0x1D1EB8
struct Unk182288Entry* FUN_00199ec8(void* self, u32 index);                          // 0x199EC8
void* FUN_00199ea8(void* self);                                                      // 0x199EA8
void FUN_001b62a4(MtxF* m, Vec3f* a, Vec3f* b, Vec3f* c);                            // 0x1B62A4
void FUN_001e0064(MtxF* dest, MtxF* src);                                            // 0x1E0064
void FUN_005b4b4c(struct Unk16FB84* self, const MtxF* view);                         // 0x5B4B4C
void FUN_00123414(MtxF* viewMtx, Vec3f* position, Vec3f* axes);                      // 0x123414: a view matrix's camera
void FUN_00170514(void* value);                                                      // 0x170514
void FUN_001f1a94(struct Unk79CEC0* s);                                              // 0x1F1A94
void FUN_0017d9c4(struct Unk79CEC0* s);                                              // 0x17D9C4
void FUN_002112a0(struct Player* p);                                                 // 0x2112A0
void FUN_0021f044(struct PlayState* play, struct Player* p);                         // 0x21F044
void func_808577E0(struct Player* self);                                             // 0x227D18
void func_8084748C(struct Player* self, f32* speed, s16 yawTarget, f32 speedTarget); // 0x22A4E4
void FUN_00229128(struct AnimTask* task, u8 vecCount, struct SkelJoint* base, struct SkelJoint* mod,
                  f32 weight);                                                                           // 0x229128
void FUN_001736ac(struct PlayState* play);                                                               // 0x1736AC
s32 FUN_0036da10(struct PlayState* play);                                                                // 0x36DA10
void FUN_005efcec(struct ModelPair* pair);                                                               // 0x5EFCEC
s32 FUN_00236bb0(void* a, void* b);                                                                      // 0x236BB0
void FUN_001f15a0(struct PlayState* play, struct Player* player, PlayerUpperActionFunc upperActionFunc); // 0x1F15A0
s32 FUN_0022c024(struct Player* player, struct PlayState* play);                                         // 0x22C024
s32 FUN_0023121c(struct Player* self, struct PlayState* play);                                           // 0x23121C
void FUN_002bfa58(void* self, struct PlayState* play);                                                   // 0x2BFA58
void FUN_003f3708(struct PlayState* play, Vec3f* pos, s32 arg2, s32 arg3);                               // 0x3F3708
void EffectSsHitmark_SpawnFixedScale(struct PlayState* play, s32 type, Vec3f* pos);
void FUN_004f9374(struct PlayState* play, s32 type, s32 kind, s32 scale, Vec3f* pos); // 0x4F9374
void FUN_005e5354(void* s);                                                           // 0x5E5354
void FUN_005e5454(void* s);                                                           // 0x5E5454
struct Unk5E2FB8* FUN_005e2fb8(void);                                                 // 0x5E2FB8
void FUN_005ec778(void* b, s32 a, u32 size, s32 c);                                   // 0x5EC778
s32 FUN_006104a4(const char* a, const char* b);                                       // 0x6104A4
s32 FUN_001299a4(s32 kind);                                                           // 0x1299A4
void FUN_0011f35c(struct Unk139824* r, char* p, s32 size);                            // 0x11F35C
void ScheduleData_Link(struct ScheduleData* self);
void ScheduleData_Load(struct ScheduleData* self, const char* path, s32 async); // 0x5B4E24
void SaveFile_Load(struct SaveWriter* writer);                                  // 0x346A78
s32 FUN_00221fe0(u16 entrance);                                                 // 0x221FE0
s32 FUN_00231ba0(u16 entrance);                                                 // 0x231BA0
void* FUN_00177c74(void* dst, const void* src, size_t n);                       // 0x177C74: memcpy
void FUN_001910b8(struct Actor* actor, struct PlayState* play, s32 arg2);       // 0x1910B8, where mm calls Actor_Init
void SaveFile_StartWrite(struct SaveWriter* writer);                            // 0x18D8F4
void SaveFile_StartWriteSlot(struct SaveWriter* writer, s32 slot);              // 0x43E970
void FUN_0016af44(u32 t, u32 b);                                                // 0x16AF44
void FUN_00147fc8(s32 count, u32* ids);                                         // 0x147FC8
void FUN_00147750(u32 target, u32 size, const void* data, u32 usage);           // 0x147750
void FUN_00148234(s32 target, s32 name, s32* out);                              // 0x148234
void FUN_001bde88(u32 t, u32 off, s32 n, const void* d);                        // 0x1BDE88
void FUN_003b8094(struct Unk2FB994* self, struct PlayState* play);              // 0x3B8094
void FUN_002fb054(void);                                                        // 0x2FB054
void FUN_001e7244(void* lights, LightNode* listHead, Vec3f* refPos, struct PlayState* play, s32 arg4,
                  f32 arg5);                                                                       // 0x1E7244
void FUN_001e996c(void* lights, void* a, s32 b);                                                   // 0x1E996C
void FUN_001eeaa8(void* lights, void* a, s32 arg2, s32 arg3);                                      // 0x1EEAA8
void FUN_001b171c(s32 arg0, s32 arg1, f32 r, f32 g, f32 b, f32 a);                                 // 0x1B171C
void FUN_00190d2c(s32 arg0, s32 arg1, f32 r, f32 g, f32 b, f32 a);                                 // 0x190D2C
void FUN_005fd7c0(UiLayout* layout, const char** names, struct UiAnimPlayer** players, s32 count); // 0x5FD7C0
void FUN_002240f8(struct Model* self, f32 x, f32 y, f32 z);                                        // 0x2240F8
void FUN_0017def4(struct Model* self, struct CsabResource* anim);                                  // 0x17DEF4
s32 FUN_0026b748(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* thisx);           // 0x26B748
void FUN_0024aacc(struct PlayState* play, s32 a, MtxF* m, void* p);                                // 0x24AACC
void FUN_001c25fc(void* m, void* p);                                                               // 0x1C25FC
void FUN_005ebf4c(void* s, char* tex);                                                             // 0x5EBF4C
s32 FUN_00195028(s32 value);                                                                       // 0x195028
s32 FUN_001950c8(s32 value);                                                                       // 0x1950C8
u8 FUN_00180520(struct Unk198DE0* self);                                                           // 0x180520
u8 FUN_00180544(struct Unk198DE0* self);                                                           // 0x180544
u8 FUN_001805c0(struct Unk198DE0* self);                                                           // 0x1805C0
u8 FUN_00180594(struct Unk198DE0* self);                                                           // 0x180594
bool FUN_00180570(struct Unk198DE0* self);                                                         // 0x180570
void* FUN_00161234(void);                                                                          // 0x161234
void FUN_00191824(struct Unk191824* self);                                                         // 0x191824
void FUN_0017c69c(struct UnkWeakRef* out, struct SeqPlayerHandle* handle);                         // 0x17C69C
void FUN_0017c668(struct UnkWeakRef* r);                                                           // 0x17C668
const char* FUN_001d1e4c(const void* f);                                                           // 0x1D1E4C
void* FUN_0021b430(void* self, s32 index);                                                         // 0x21B430
const void* FUN_001d1f8c(const void* file);                                                        // 0x1D1F8C
struct Unk17DE10* FUN_0017de10(struct Unk17DE10* self);          // 0x17DE10: clears its two words
struct Unk17DE10* FUN_00194e44(struct Unk17DE10* self);          // 0x194E44
void FUN_0021a278(struct Unk17DE10* self, void* model);          // 0x21A278
void FUN_00228f54(void* a, struct PlayState* p, s32 item);       // 0x228F54
s32 FUN_00240a58(struct Player* self, struct PlayState* play);   // 0x240A58
bool func_80831010(struct Player* self, struct PlayState* play); // 0x23BCA0
s32 Player_TryActionInterrupt(struct PlayState* play, struct Player* self, SkelAnime* skelAnime,
                              f32 frameRange);                         // 0x227E24
s32 Player_StartCsAction(struct PlayState* play, struct Player* self); // 0x1D2098
s32 func_8083E404(struct Player* self, f32 arg1, s16 arg2);            // 0x235A0C
void Player_OverrideBlureColors(struct PlayState* play, struct Player* self, s32 colorType,
                                s32 elemDuration); // 0x224D98
s32 Player_GetMovementSpeedAndYaw(struct Player* self, f32* outSpeedTarget, s16* outYawTarget, f32 speedMode,
                                  struct PlayState* play); // 0x2319FC
s32 FUN_001dde28(struct PlayState* play, struct Player* self, s8* actionHandlerList,
                 s32 updateUpperBody);                          // 0x1DDE28: mm's Player_TryActionHandlerList
s32 FUN_0023a4a8(struct Player* self, s32 arg1);                // 0x23A4A8: mm's func_8083C62C
void FUN_0020d75c(struct Player* self, struct PlayState* play); // 0x20D75C: mm's Player_Action_CsAction
void Player_CsAction_End(struct PlayState* play, struct Player* self, struct CsCmdActorCue* cue); // 0x20CBEC
void Player_CsAction_9(struct PlayState* play, struct Player* self, struct CsCmdActorCue* cue);   // 0x4E6F5C
void FUN_004ac530(struct PlayState* play, struct Player* self,
                  struct CsCmdActorCue* cue); // 0x4AC530: mm's Player_CsAction_40
void FUN_00371f38(struct Player* self);       // 0x371F38: called where mm calls Player_Anim_ZeroModelYaw
void FUN_0023d798(struct Player* self, struct PlayState* play); // 0x23D798: mm's Player_Action_39
void FUN_001dec28(struct PlayState* play, struct Player* self, struct CsCmdActorCue* cue,
                  struct PlayerCsActionEntry* entry);                            // 0x1DEC28: mm's func_8085AC9C
void FUN_00231adc(struct Player* self, struct PlayState* play, f32 morphFrames); // 0x231ADC: mm's func_8083B23C
s32 func_8083FCF0(struct PlayState* play, struct Player* self, f32 arg2, f32 arg3, f32 arg4); // 0x21FBD8
void Player_AnimSfx_PlayVoice(struct Player* self, u32 sfxId);                                // 0x2269AC
void FUN_002316ec(struct Player* self, struct AnimSfxEntry* entry); // 0x2316EC: mm's Player_PlayAnimSfx
void FUN_001f44a4(struct Player* self, struct PlayState* play);     // 0x1F44A4: mm's Player_Action_72
void FUN_001f0548(struct PlayState* play, struct Player* player);   // 0x1F0548: mm's func_80848640
void FUN_001f1664(struct PlayState* play, struct Player* player);   // 0x1F1664: mm's func_808309CC
s32 FUN_001f01f4(struct PlayState* play, struct Player* self);      // 0x1F01F4: called where mm calls func_80847880
void Audio_RestorePrevBgm(struct PlayState* play);                  // 0x412618
void Interface_UpdateButtonAlphasByStatus(struct PlayState* play, s16 risingAlpha);           // 0x1AE450
void Interface_UpdateButtonAlphas(struct PlayState* play, s16 dimmingAlpha, s16 risingAlpha); // 0x1AE364
void Interface_SetTatlCall(struct PlayState* play, u16 tatlCallState);                        // 0x21F548
void Environment_DisableUnderwaterLights(struct PlayState* play);                             // 0x172340
void FUN_001aef64(struct PlayState* play);                                                    // 0x1AEF64
void FUN_00219a34(struct Player* self, s32 part, const s32* parts, u32 count);                // 0x219A34
void FUN_0020aa38(struct Player* self, s32 part);                                             // 0x20AA38
void FUN_0020cc84(SkelAnime* skelAnime, s8 materialIndex, s32 constantIndex, f32 r, f32 g, f32 b, f32 a,
                  s32 arg4); // 0x20CC84: a material's constant colour
s32 FUN_00209614(struct PlayState* play, s32 limbIndex, MtxF* mtx, struct Actor* actor); // 0x209614
void FUN_0020bea8(struct PlayState* play, struct Player* player);                        // 0x20BEA8: mm's func_8082DD2C
void FUN_00211734(struct PlayState* play, struct Player* player); // 0x211734: mm's Player_DetachHeldActor
void FUN_00200ab4(struct PlayState* play, struct Player* player); // 0x200AB4: mm's func_808353DC
void FUN_001d8850(struct Player* self, struct PlayState* play);   // 0x1D8850: mm's Player_Action_64
void FUN_001efd08(struct Player* self, struct PlayState* play);   // 0x1EFD08: where mm has Player_Action_11
void FUN_001e5b1c(struct Player* self, struct PlayState* play);   // 0x1E5B1C: where mm has Player_Action_12
void FUN_001fe9bc(struct Player* self, struct PlayState* play);   // 0x1FE9BC: mm's func_80839ED0
s32 FUN_0022a6b4(struct Player* self, struct PlayState* play);    // 0x22A6B4: mm's Player_ActionHandler_Talk
s32 FUN_0022ef94(struct Player* self, struct PlayState* play);    // 0x22EF94: mm's Player_ActionHandler_2
void FUN_0022ad20(struct Player* self);                           // 0x22AD20: mm's Player_Anim_ResetMove
s32 FUN_0022db94(struct Player* self);                            // 0x22DB94
s32 FUN_001e2e88(struct Player* self, struct PlayState* play);    // 0x1E2E88: mm's Player_ActionHandler_13
void FUN_0022ac64(struct PlayState* play, struct Player* self, struct Input* input,
                  f32 speedXZ);                                 // 0x22AC64: mm's func_808477D0
void FUN_001fad04(struct Player* self, struct PlayState* play); // 0x1FAD04: mm's Player_Action_35
bool func_8083249C(struct Player* self);                        // 0x22B4AC
s32 FUN_001df294(struct Player* self, struct PlayState* play);  // 0x1DF294: mm's Player_UpdateUpperBody
void FUN_0022a96c(struct PlayState* play, struct Player* self); // 0x22A96C: mm's func_80837BF8
s32 FUN_00200c00(struct Player* self, struct PlayState* play);  // 0x200C00: mm's Player_UpperAction_3
void FUN_00230d7c(struct Player* self);                         // 0x230D7C: mm's Player_SetModelsForHoldingShield
void FUN_002265d0(struct Player* self, struct PlayState* play); // 0x2265D0: mm's func_80836988
// mm's func_8082DE50. FUN_002082ec (0x2082EC) calls it, and so does func_808313A8.
static inline void func_8082DE50(struct PlayState* play, struct Player* self) {
    FUN_0020bea8(play, self);
    FUN_00211734(play, self);
}
// mm's func_808313A8. FUN_0025f1d8 (0x25F31C) and FUN_00541cf0 (0x541DD4) both drop the held actor when none is held.
static inline s32 func_808313A8(struct PlayState* play, struct Player* self, struct Actor* actor) {
    if (actor == NULL) {
        func_8082DE50(play, self);
        FUN_002265d0(self, play);
        return true;
    }
    return false;
}
void func_80123140(struct PlayState* play, struct Player* player); // 0x1F0F18
s32 FUN_001efa70(struct PlayState* play, struct Player* self, struct CsCmdActorCue* cue, f32 arg3, s16 arg4,
                 s32 arg5);                                               // 0x1EFA70, mm's func_80840F90
void FUN_00231990(struct PlayState* play, struct Player* self, s32 anim); // 0x231990: mm's Player_Anim_PlayLoop
void FUN_0022c1cc(struct Player* self, s32 anim, struct PlayState* play); // 0x22C1CC: mm's func_80836A98
void FUN_002395a0(struct PlayState* play, struct Player* self, s32 arg2, f32 speed, f32 velocityY, s16 arg5,
                  s32 invincibilityTimer, s32 arg7);                                // 0x2395A0: mm's func_80833B18
void FUN_00220014(struct PlayState* play, struct Player* self, f32 arg2, s32 arg3); // 0x220014: mm's func_80836B3C
void FUN_002389a0(SkelAnime* skelAnime, struct PlayState* play, s32 anim);          // 0x2389A0
void FUN_0021f63c(MtxF* mtx, s32 mode, f32 x, f32 y, f32 z);                        // 0x21F63C
void FUN_0023af40(s16 seconds, s16 timerId); // 0x23AF40: mm's Interface_StartBottleTimer
void* FUN_001fc258(void);                    // 0x1FC258: the manager FUN_00229e0c spawns an effect on
void FUN_00229e0c(void* manager, struct PlayState* play, struct Actor* actor, MtxF* mtx, Vec3f* pos, s32 arg5, s32 type,
                  s32 bodyPart, f32 scale, f32 arg9, f32 alpha); // 0x229E0C
void FUN_00417334(struct Player* self, struct PlayState* play);  // 0x417334: mm's Player_Action_WaitForCutscene
void Player_Action_StartWarpSongArrive(struct Player* self, struct PlayState* play); // 0x49199C
void FUN_0023fe44(struct Player* self, struct PlayState* play);                      // 0x23FE44
void FUN_002229bc(struct PlayState* play, s32 arg1);                                 // 0x2229BC
struct WeaponInfo;
s32 func_80126440(struct PlayState* play, ColliderQuad* collider, struct WeaponInfo* weaponInfo, Vec3f* newTip,
                  Vec3f* newBase); // 0x216328
s32 FUN_002222c4(struct PlayState* play, ColliderQuad* collider, ColliderQuad* collider2, struct WeaponInfo* weaponInfo,
                 Vec3f* newTip, Vec3f* newBase);                                   // 0x2222C4
void FUN_00503698(SkelAnime* s, void* t, s32 i);                                   // 0x503698
void FUN_0035930c(struct Unk35930C* self, struct PlayState* play);                 // 0x35930C
void FUN_002c0df0(void* model, s32 arg2, s32 arg3, f32 r, f32 g, f32 b, f32 a);    // 0x2C0DF0
s32 FUN_002ef588(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);       // 0x2EF588
void FUN_002bbd5c(void);                                                           // 0x2BBD5C
void EnFsn_HandleConversationBackroom(struct EnFsn* self, struct PlayState* play); // 0x333A50
void FUN_003208fc(struct EnFsn* self, struct PlayState* play);                     // 0x3208FC, not read yet
void FUN_00299b94(void* s, struct PlayState* play, s32 a);                         // 0x299B94
void FUN_0020d8ec(struct Player* player, MtxF* mtx, Vec3f* dest); // 0x20D8EC: mm's func_80126AB4; dest is three points
void FUN_001594a4(void* m);                                       // 0x1594A4
s32 FUN_00144454(struct MoviePlayer* m, u32 a, u32 b, u32 c);     // 0x144454
void FUN_002292e4(void* j, s32 a, void* out, s32 b, f32 f);       // 0x2292E4
void FUN_002ea760(void* p);                                       // 0x2EA760
void FUN_00464968(void* p, void* d);                              // 0x464968
void FUN_0032d658(void* p, void* d);                              // 0x32D658
void FUN_002246a0(struct Player* p, s32 id);                      // 0x2246A0
void FUN_00208db4(struct PlayState* play, struct Player* p, s32 anim, f32 speed); // 0x208DB4
s32 FUN_006042b8(void* s, s32 i);                                                 // 0x6042B8
s32 FUN_00607284(void* s, s32 a);                                                 // 0x607284
s32 FUN_0060476c(void* s);                                                        // 0x60476C
s32 FUN_0060410c(void* s);                                                        // 0x60410C
const void* FUN_001d1f20(const void* f);                                          // 0x1D1F20
void svcSleepThread(s64 nanoseconds);                                             // 0x10FE28
void FUN_0014e9d4(void);                           // 0x14E9D4: what the game's loops do while they wait
s16 Camera_SetFinishedFlag(struct Camera* camera); // 0x22A3AC
void FUN_00486f04(Vec3f* pos, u32 sfxId);          // 0x486F04
void FUN_00183de0(struct PlayState* play, struct View* view,
                  struct PlayUnk100* gfxCtx);                 // 0x183DE0: mm's Environment_DrawRainImpl
void FUN_0015e914(void);                                      // 0x15E914
void FUN_0015dbd4(struct PlayState* play);                    // 0x15DBD4
void FUN_0015e8c8(void);                                      // 0x15E8C8
u16 FUN_00176460(struct PlayState* play);                     // 0x176460
s32 FUN_00177a40(ObjectContext* objectCtx);                   // 0x177A40
s32 FUN_0016092c(struct PlayState* play);                     // 0x16092C
s32 FUN_00160ab4(ObjectContext* objectCtx);                   // 0x160AB4
void FUN_00169bcc(void* roomCtx, ObjectContext* objectCtx);   // 0x169BCC
void Play_Update(struct PlayState* play);                     // 0x15F4FC
void Play_Draw(struct PlayState* play);                       // 0x15E9EC
void FUN_00192c18(void* heap, void* block, const char* name); // 0x192C18: names a heap's block

// 0x1939F4: formats into the buffer
void FUN_001939f4(char* buffer, u32 size, const char* fmt, ...);

// EnPoh calls it too (mm's func_80B2DDF8).
void EnBigpo_AdjustPoAlpha(void* self, s32 alphaDiff); // 0x2AF040
// MM3D's: a second form of Cutscene_ActorTranslateAndYaw (0x296A54), not byte-identical to it. DemoGetitem calls it
// where mm calls Cutscene_ActorTranslate.
void FUN_003f1b20(struct Actor* actor, struct PlayState* play, s32 cueChannel); // 0x3F1B20
u32 FUN_0010048a(const u16* str);            // 0x10048A (Thumb): a u16 string's length
void FUN_001515dc(void* obj);                // 0x1515DC: calls slot 12 of obj's vtable when obj is not NULL
s16 Play_GetOriginalSceneId(s16 sceneId);    // 0x1908F8
void FUN_0011bea4(void* self, u32 a, u32 b); // 0x11BEA4
void FUN_0012fe90(void);                     // 0x12FE90
void FUN_0014efd0(void);                     // 0x14EFD0
void Actor_ContinueText(struct PlayState* play, struct Actor* actor, u16 textId);      // 0x2A3204
u8 CFGU_GetSystemLanguage(void);                                                       // 0x13C784
void EffectSsEnIce_Update(struct PlayState* play, u32 index, struct EffectSs* self);   // 0x4F3984
void FUN_001082bc(void);                                                               // 0x1082BC
void FUN_001082d0(void);                                                               // 0x1082D0
void FUN_001082e4(void);                                                               // 0x1082E4
void FUN_0012f878(u8 value);                                                           // 0x12F878
bool FUN_0012f8f4(void);                                                               // 0x12F8F4
void FUN_0012f940(void* value);                                                        // 0x12F940
s32 FUN_001303c0(void);                                                                // 0x1303C0
void FUN_0013470c(struct Unk63C7D4* self, u32 a, u32 b, struct Unk63C7E4* arg, u32 c); // 0x13470C
void FUN_0013653c(u32* out);                                                           // 0x13653C: stores 1
void FUN_0013c774(void* self);                                                         // 0x13C774
u32 FUN_0013f438(void);                                                                // 0x13F438
void FUN_00156b38(struct Unk156B38* self, u32 arg1, u32 arg2, u32 arg3, u32 arg4);     // 0x156B38
void FUN_001637f4(bool enable);                                                        // 0x1637F4
s32 FUN_00166c7c(struct Unk166C7C* self);                                              // 0x166C7C
void FUN_0016ae80(void);                                                               // 0x16AE80
u32 FUN_0017a7e8(void);                                                                // 0x17A7E8
void FUN_001b4654(struct Unk1B4654* self, s32 index, s32* a, s32* b);                  // 0x1B4654
s32 FUN_0036cb04(struct PlayState* play);                                              // 0x36CB04
void FUN_0043f670(void* arg0, s32 limbIndex, MtxF* mtx, struct Actor* thisx);          // 0x43F670
void FUN_0046f518(void);                                                               // 0x46F518
void FUN_0056eddc(struct Unk4A5810* self, struct PlayState* play);                     // 0x56EDDC
void FUN_005a08c8(void);                                                               // 0x5A08C8
void* FUN_005a1bfc(void);                                                              // 0x5A1BFC
void FUN_005a9430(struct Unk63A3B8* skelAnime);                                        // 0x5A9430
void FUN_005d5eac(char* self);                                                         // 0x5D5EAC
void* FUN_005d811c(void* block);                                                       // 0x5D811C
void FUN_005eaec0(void);                                                               // 0x5EAEC0
void* FUN_005ec1c4(void* model);                                                       // 0x5EC1C4
void FUN_005ed1a4(struct Unk5ED1A4* self, s32 size);                                   // 0x5ED1A4
void FUN_00609e2c(void);                                                               // 0x609E2C
void FUN_00609e5c(void);                                                               // 0x609E5C
s32 Map_GetDungeonSceneIndex(struct PlayState* play);                                  // 0x18EFE8
void Y2RU_GetTransferEndEvent_ToEvent(u32* handle);                                    // 0x163798
u16 SurfaceType_GetSfxOffset(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x2095E8
s32 SurfaceType_GetWallFlags(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x209574
void FUN_0026f724(struct Actor* actor, struct PlayState* play, u32 mask, f32 arg3);    // 0x26F724: arg3 is not read
s32 FUN_0023a764(struct ActorContext* actorCtx, struct Actor* actor, s32 category);    // 0x23A764
// The player code (src/game/z_player.cpp and others).
s32 Player_InflictDamage(struct PlayState* play, s32 damage);                       // 0x20F744
s32 FUN_0021e314(struct PlayState* play, s16 healthChange);                         // 0x21E314: mm's Health_ChangeBy
void Player_SetupTurnInPlace(struct PlayState* play, struct Player* self, s16 yaw); // 0x22A418
void FUN_00228a98(struct Player* self, struct PlayState* play);                     // 0x228A98
s32 Player_UpperAction_5(struct Player* self, struct PlayState* play);              // 0x22BD10
s32 Player_UpperAction_16(struct Player* self, struct PlayState* play);             // 0x23DA58
s32 FUN_00224718(struct Player* self, struct PlayState* play);                      // 0x224718
s32 FUN_001ef548(struct Player* self, struct PlayState* play); // 0x1EF548: mm's Player_UpperAction_CarryActor
void Player_Action_ExitGrotto(struct Player* self, struct PlayState* play);   // 0x3425F0
s32 SaveFile_UpdateWrite(struct SaveWriter* writer);                          // 0x18ABE8
s32 FUN_00494680(struct PlayState* play, struct Player* self, f32 arg2);      // 0x494680
void Player_StartMode_D(struct PlayState* play, struct Player* self);         // 0x4947C4
void Player_StartMode_Telescope(struct PlayState* play, struct Player* self); // 0x3EFED8
void FUN_002218c8(struct Actor* thisx, struct PlayState* play);               // 0x2218C8: the telescope's update
void FUN_00234cd8(struct Player* self, struct PlayState* play);               // 0x234CD8
void FUN_0022f83c(struct Player* self, struct PlayState* play);               // 0x22F83C

// 0x41A2DC
void FUN_0041a2dc(struct PlayState* play, struct Player* self);

// 0x4DE99C
void FUN_004de99c(struct PlayState* play, struct Player* self, s32 animIndex);

// 0x46AEBC
void FUN_0046aebc(struct PlayState* play, struct Player* self, struct CsCmdActorCue* cue);

// 0x48BBF0
void FUN_0048bbf0(struct PlayState* play, struct Player* self, struct CsCmdActorCue* cue);

void FUN_0020af60(struct Unk20AF60* self, s32 index, const Color_RGBAf* color);     // 0x20AF60
void FUN_0020af68(void* self, s32 index, const Color_RGBAf* color);                 // 0x20AF68
void FUN_002310a0(struct Unk2310A0* self);                                          // 0x2310A0
void FUN_003c1da4(struct PlayState* play);                                          // 0x3C1DA4
s32 FUN_00406420(void);                                                             // 0x406420
s64 FUN_0043a8e4(struct Unk4688CC* self);                                           // 0x43A8E4
void FUN_0044a32c(void* owner, struct Unk5EF134* self);                             // 0x44A32C
void FUN_00493d24(struct PlayState* play);                                          // 0x493D24
void FUN_00493d4c(void* owner, struct Unk5EF0FC* self);                             // 0x493D4C
void FUN_00493e88(void* owner, struct Unk4192F4* obj);                              // 0x493E88
void FUN_00493ee8(void* owner, struct Unk4192F4* obj);                              // 0x493EE8
void FUN_005ef0f0(void* owner, struct Unk5EF0FC* self);                             // 0x5EF0F0
void FUN_005ef0fc(struct Unk5EF0FC* self, s32 arg);                                 // 0x5EF0FC
void FUN_005ef134(struct Unk5EF134* self);                                          // 0x5EF134
s32 FUN_0048b9d8(PlayState* play, u16 event);                                       // 0x48B9D8
struct Unk168600* FUN_002371a4(void);                                               // 0x2371A4
void FUN_00239334(struct Unk168600* self, MtxF* mtx, s32 id, f32 scale, f32 frame); // 0x239334
s32 FUN_005bfb38(PlayState* play); // 0x5BFB38: the map's chests whose switch is not set

// 0x420A2C
void EffectSsExtra_Update(struct PlayState* play, u32 index, struct EffectSs* self);

// 0x42095C
void FUN_0042095c(struct PlayState* play, u32 index, struct EffectSs* self);

#ifdef __cplusplus
}

// A Vec3f passed by value the way the game passes one to Actor_TrackPlayer: every caller (34 call sites) copies
// it to its stack through core registers and passes the copy's address. armcc passes a class with a destructor
// that way (the C++ ABI for the ARM architecture), where a plain Vec3f goes in s0-s2; a function taking a class
// parameter needs C++ linkage, as armcc b82 stops with an internal fault on one declared extern "C"
// (docs/compiler.md, Vec3f by value).
struct Vec3fArg : Vec3f {
    Vec3fArg(const Vec3f& v) {
        CopyF32(&x, &v.x);
        CopyF32(&y, &v.y);
        CopyF32(&z, &v.z);
    }
    Vec3fArg(const Vec3fArg& v) { // word by word too (0x4E55F8 to 0x4E5614)
        CopyF32(&x, &v.x);
        CopyF32(&y, &v.y);
        CopyF32(&z, &v.z);
    }
    ~Vec3fArg() {
    }
};

s32 Actor_TrackPlayer(struct PlayState* play, struct Actor* actor, Vec3s* headRot, Vec3s* torsoRot,
                      Vec3fArg focusPos); // 0x54AA94
#endif

// Helpers the game inlines and keeps no copy of, under mm's names. Each is used by more than one file.
static inline bool Player_IsGoronOrDeku(Player* player) {
    return (player->transformation == PLAYER_FORM_GORON) || (player->transformation == PLAYER_FORM_DEKU);
}

static inline s32 Player_DecelerateToZero(Player* self) {
    return Math_StepToF(&self->speedXZ, 0.0f, R_DECELERATE_RATE / 100.0f);
}

static inline void Player_AnimSfx_PlayFloor(Player* self, u32 sfxId) {
    Player_PlaySfx(self, sfxId + self->unk_11EDC);
}

static inline void func_8082DC64(PlayState* play, Player* self) {
    if ((self->subCamId != CAM_ID_NONE) && (play->cameraPtrs[self->subCamId] != NULL)) {
        self->subCamId = CAM_ID_NONE;
    }

    self->stateFlags2 &= ~(PLAYER_STATE2_400 | PLAYER_STATE2_800);
}

static inline void func_8082DC38(Player* self) {
    self->stateFlags2 &= ~PLAYER_STATE2_20000;
    self->meleeWeaponState = PLAYER_MELEE_WEAPON_STATE_0;
    self->meleeWeaponInfo[2].active = false;
    self->meleeWeaponInfo[1].active = false;
    self->meleeWeaponInfo[0].active = false;
}

// MM3D's sound ids are words.
static inline void func_8082E1F0(Player* self, u32 sfxId) {
    Player_PlaySfx(self, sfxId);
    self->stateFlags2 |= PLAYER_STATE2_8;
}

static inline u32 Player_GetFloorSfxByAge(Player* self, u32 sfxId) {
    return sfxId + self->unk_11EDC + self->ageProperties->surfaceSfxIdOffset;
}

static inline void Player_AnimSfx_PlayFloorJump(Player* self) {
    u32 sfxId = 0x100001E;

    if (self->currentBoots != PLAYER_BOOTS_ZORA_UNDERWATER) {
        sfxId = Player_GetFloorSfxByAge(self, 0x1000011);
        if ((self->currentMask != PLAYER_MASK_GIANT) && FUN_0020ba34(self)) {
            Player_PlaySfx(self, 0x10001CC);
        }
    }
    Player_PlaySfx(self, sfxId);
}

// Here the skeleton's virtual change.
static inline void PlayerAnimation_Change(PlayState* play, SkelAnime* skelAnime, s32 animIndex, f32 playSpeed,
                                          f32 startFrame, f32 endFrame, u8 mode, f32 morphFrames) {
    skelAnime->vfunc_1C(play, animIndex, mode, playSpeed, startFrame, endFrame, morphFrames);
}

static inline f32 Camera_fabsf(f32 f) {
    return ABS(f);
}

static inline void Environment_LerpRGB8(u8* from, Color_RGB8* to, f32 lerp, s16* dst) {
    Color_RGB8 result;

    Color_RGB8_Lerp((Color_RGB8*)from, to, lerp, &result);

    dst[0] = result.r - from[0];
    dst[1] = result.g - from[1];
    dst[2] = result.b - from[2];
}

static inline s32 CollisionCheck_IsElementNotAT(ColliderElement* elem) {
    if (!(elem->atElemFlags & ATELEM_ON)) {
        return true;
    }
    return false;
}

static inline s32 CollisionCheck_IsElementNotAC(ColliderElement* elem) {
    if (!(elem->acElemFlags & ACELEM_ON)) {
        return true;
    }
    return false;
}

static inline s32 CollisionCheck_NoSharedFlags(ColliderElement* atElem, ColliderElement* acElem) {
    if (!(atElem->atDmgInfo.dmgFlags & acElem->acDmgInfo.dmgFlags)) {
        return true;
    }
    return false;
}

static inline void Collider_ResetACBase(PlayState* play, Collider* col) {
    col->acFlags &= ~(AC_HIT | AC_BOUNCED);
    col->ac = NULL;
}

static inline void Collider_ResetACElement(PlayState* play, ColliderElement* elem) {
    elem->acElemFlags &= ~ACELEM_HIT;
    elem->acElemFlags &= ~ACELEM_DRAW_HITMARK;
    elem->acHit = NULL;
    elem->acHitElem = NULL;
    elem->acDmgInfo.hitPos.x = elem->acDmgInfo.hitPos.y = elem->acDmgInfo.hitPos.z = 0;
}

static inline void Matrix_MultZero(MtxF* mtx, Vec3f* dest) {
    CopyF32(&dest->x, &mtx->mf[0][3]);
    CopyF32(&dest->y, &mtx->mf[1][3]);
    CopyF32(&dest->z, &mtx->mf[2][3]);
}

#endif

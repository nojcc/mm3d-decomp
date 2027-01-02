// Actors, their collision info, skeletons and material animations (docs/actors.md).
#ifndef MM3D_Z3DACTOR_H
#define MM3D_Z3DACTOR_H

#include "types.h"
#include "color.h"
#include "z3Dmath.h"

struct CollisionPoly;

struct Actor;
struct Lights;
struct PlayState;
typedef void (*ActorShadowFunc)(struct Actor*, struct Lights*, struct PlayState*);

// How an actor's model is placed (docs/actors.md); the N64 game's ActorShape. The layout from
// +0x06 is from zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997, include/z3Dactor.hpp; ActorShape_Init
// compiles to the same bytes in both games.
typedef struct ActorShape {
    /* 0x00 */ Vec3s rot; // the model's rotation; the player's yaw follows world.rot's
    /* 0x06 */ int16_t face;
    /* 0x08 */ float yOffset; // model y offset, in model space units
    /* 0x0C */ ActorShadowFunc shadowDraw;
    /* 0x10 */ float shadowScale;
    /* 0x14 */ uint8_t shadowAlpha; // 255 by default
    /* 0x15 */ uint8_t feetFloorFlags;
    /* 0x18 */ Vec3f feetPos[2];
} ActorShape; // size = 0x30

// An actor's damage table: one byte per kind of hit. From zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997,
// include/z3Dactor.hpp. MM3D's entries are signed: CollisionCheck_SetATvsAC takes the effect
// as (entry >> 4) & 0xF of a signed byte (lsl #24, lsr #28).
typedef struct DamageTable {
    int8_t table[32];
} DamageTable; // size = 0x20

// One damage table entry; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h.
#define DMG_ENTRY(damage, effect) ((damage) | ((effect) << 4))

// An actor's collision properties. This and the two Init structs are from
// zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997, include/z3Dactor.hpp; CollisionCheck_SetInfo and
// CollisionCheck_SetInfo2 compile to the same bytes in both games.
typedef struct CollisionCheckInfo {
    /* 0x00 */ DamageTable* damageTable;
    /* 0x04 */ Vec3f displacement;
    /* 0x10 */ int16_t cylRadius;
    /* 0x12 */ int16_t cylHeight;
    /* 0x14 */ int16_t cylYShift;
    /* 0x16 */ uint8_t mass;
    /* 0x17 */ uint8_t health;
    /* 0x18 */ uint8_t damage;
    /* 0x19 */ uint8_t damageEffect;
    /* 0x1A */ uint8_t atHitEffect;
    /* 0x1B */ uint8_t acHitEffect;
} CollisionCheckInfo; // size = 0x1C

typedef struct CollisionCheckInfoInit {
    /* 0x00 */ uint8_t health;
    /* 0x02 */ int16_t cylRadius;
    /* 0x04 */ int16_t cylHeight;
    /* 0x06 */ uint8_t mass;
} CollisionCheckInfoInit; // size = 0x8

typedef struct CollisionCheckInfoInit2 {
    /* 0x00 */ uint8_t health;
    /* 0x02 */ int16_t cylRadius;
    /* 0x04 */ int16_t cylHeight;
    /* 0x06 */ int16_t cylYShift;
    /* 0x08 */ uint8_t mass;
} CollisionCheckInfoInit2; // size = 0xA

// One entry of an actor's init chain (Actor_ProcessInitChain). From zeldaret/oot3d (CC0-1.0),
// commit 3a4fc4f9f997, include/ichain.hpp.
typedef struct InitChainEntry {
    uint32_t cont : 1;
    uint32_t type : 4;
    uint32_t offset : 11;
    int32_t value : 16;
} InitChainEntry; // size = 0x4

typedef enum InitChainType {
    /* 0x0 */ ICHAINTYPE_U8,
    /* 0x1 */ ICHAINTYPE_S8,
    /* 0x2 */ ICHAINTYPE_U16,
    /* 0x3 */ ICHAINTYPE_S16,
    /* 0x4 */ ICHAINTYPE_U32,
    /* 0x5 */ ICHAINTYPE_S32,
    /* 0x6 */ ICHAINTYPE_F32,
    /* 0x7 */ ICHAINTYPE_F32_DIV1000,
    /* 0x8 */ ICHAINTYPE_VEC3F,
    /* 0x9 */ ICHAINTYPE_VEC3F_DIV1000,
    /* 0xA */ ICHAINTYPE_VEC3S
} InitChainType;

// From zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997, include/ichain.hpp.
#define ICHAIN(type, member, value, cont) { cont, type, OFFSETOF(Actor, member), value }
#define ICHAIN_U8(member, val, cont) ICHAIN(ICHAINTYPE_U8, member, val, cont)
#define ICHAIN_S8(member, val, cont) ICHAIN(ICHAINTYPE_S8, member, val, cont)
#define ICHAIN_U16(member, val, cont) ICHAIN(ICHAINTYPE_U16, member, val, cont)
#define ICHAIN_S16(member, val, cont) ICHAIN(ICHAINTYPE_S16, member, val, cont)
#define ICHAIN_U32(member, val, cont) ICHAIN(ICHAINTYPE_U32, member, val, cont)
#define ICHAIN_S32(member, val, cont) ICHAIN(ICHAINTYPE_S32, member, val, cont)
#define ICHAIN_F32(member, val, cont) ICHAIN(ICHAINTYPE_F32, member, val, cont)
#define ICHAIN_F32_DIV1000(member, val, cont) ICHAIN(ICHAINTYPE_F32_DIV1000, member, val, cont)
#define ICHAIN_VEC3F(member, val, cont) ICHAIN(ICHAINTYPE_VEC3F, member, val, cont)
#define ICHAIN_VEC3F_DIV1000(member, val, cont) ICHAIN(ICHAINTYPE_VEC3F_DIV1000, member, val, cont)
#define ICHAIN_VEC3S(member, val, cont) ICHAIN(ICHAINTYPE_VEC3S, member, val, cont)
#define ICHAIN_CONTINUE 1
#define ICHAIN_STOP 0

// Applies one init chain entry to an actor; sIChainHandlers is indexed by InitChainEntry.type.
typedef void (*IChainHandler)(struct Actor* actor, InitChainEntry* chain);
extern IChainHandler sIChainHandlers[]; // 0x006890A0

typedef void (*ActorFunc)(struct Actor* actor, struct PlayState* play);

// The start of every actor (docs/actors.md); the names are the N64 game's. Offsets from 0x96 to
// 0xC0 and 0x140/0x144 are read from the OoT3D functions that compile to MM3D's bytes with them
// (docs/oot3d_shared.md): 4 bytes later than OoT3D's from yawTowardsPlayer on. The size is 0xB4
// more than the N64 game's 0x144: an actor's own fields follow at their N64 offset + 0xB4 (ObjMure2's,
// with which ObjMure2_WaitForPlayerOutOfRange compiles to MM3D's bytes), and an actor's SkelAnime,
// which the N64 game's actors put first, is at +0x1F8.
typedef struct Actor {
    /* 0x000 */ int16_t id;       // 0 is the player
    /* 0x002 */ uint8_t category; // ACTORCAT_*
    /* 0x003 */ int8_t room;
    /* 0x004 */ uint32_t flags;
    /* 0x008 */ PosRot home;
    /* 0x01C */ int16_t params;        // what the spawner asks of this actor; each actor reads it its own way
    /* 0x01E */ int8_t objectSlot;     // its object's slot in the ObjectContext
    /* 0x01F */ s8 attentionRangeType; // ATTENTION_RANGE_*; signed: Attention_ShouldReleaseLockOn reads it with ldrsb
    /* 0x020 */ char unk_020[0x2];
    /* 0x022 */ s16 halfDaysBits; // mm's, at 0x20 there and u16; passed on to the actors it spawns
    /* 0x024 */ PosRot world;
    /* 0x038 */ s8 csId;       // CutsceneEntry index, or CS_ID_NONE (SubS_FillCutscenesList)
    /* 0x039 */ u8 audioFlags; // ACTOR_AUDIO_FLAG_*
    /* 0x03A */ char unk_03A[0x2];
    /* 0x03C */ PosRot focus;
    /* 0x050 */ u32 sfxId;             // Actor_PlaySfx_FlaggedTimer's channel data; mm's is a u16
    /* 0x054 */ f32 lockOnArrowOffset; // EnInvadepohDemo_Alien_Init's init chain
    /* 0x058 */ Vec3f scale;
    /* 0x064 */ Vec3f velocity;
    /* 0x070 */ float speed;
    /* 0x074 */ float gravity;
    /* 0x078 */ float terminalVelocity;
    /* 0x07C */ struct CollisionPoly* wallPoly;
    /* 0x080 */ struct CollisionPoly* floorPoly; // the floor below the actor
    /* 0x084 */ uint8_t wallBgId;
    /* 0x085 */ uint8_t floorBgId;
    /* 0x086 */ int16_t wallYaw;   // the wall's facing, set with BGCHECKFLAG_WALL
    /* 0x088 */ float floorHeight; // the floor's y below the actor
    /* 0x08C */ float depthInWater;
    /* 0x090 */ char unk_090[0x4];
    /* 0x094 */ uint16_t bgCheckFlags; // BGCHECKFLAG_*: 4 bytes later than the N64 game's
    /* 0x096 */ int16_t yawTowardsPlayer;
    /* 0x098 */ f32 xyzDistToPlayerSq;
    /* 0x09C */ float xzDistToPlayer;  // set by Actor_UpdateAll before the update
    /* 0x0A0 */ float playerHeightRel; // the player's height above this actor, likewise
    /* 0x0A4 */ CollisionCheckInfo colChkInfo;
    /* 0x0C0 */ ActorShape shape;
    /* 0x0F0 */ Vec3f projectedPos; // the position in projected space
    /* 0x0FC */ f32 projectedW;
    /* 0x100 */ f32 cullingVolumeDistance; // ObjMure3_Init's init chain: mm's three, 4 bytes later
    /* 0x104 */ f32 cullingVolumeScale;
    /* 0x108 */ f32 cullingVolumeDownward;
    /* 0x10C */ Vec3f prevPos; // world.pos before this frame's update
    /* 0x118 */ u8 isLockedOn; // Actor_OtherIsTargeted
    /* 0x119 */ char unk_119[0x1];
    /* 0x11A */ uint16_t textId; // the message a check or a talk opens
    /* 0x11C */ s16 freezeTimer;
    /* 0x11E */ uint16_t colorFilterTimer;  // the N64 game's +0x10E
    /* 0x120 */ uint32_t colorFilterParams; // the N64 game's +0x110 (u16); its 0xC000 is 0xC00000 here
    /* 0x124 */ char unk_124[0x1];
    /* 0x125 */ u8 isDrawn;           // mm's; func_800BA798 deletes the actor at once when it is 0
    /* 0x126 */ uint8_t dropFlag;     // DROPFLAG_*: what Item_DropCollectibleRandom drops; the N64 game's +0x11E
    /* 0x127 */ uint8_t hintId;       // TATL_HINT_ID_*; the N64 game's +0x11F
    /* 0x128 */ struct Actor* parent; // set if spawned as a child
    /* 0x12C */ struct Actor* child;  // the actor it spawned or holds (MsgEvent_FocusToChild)
    /* 0x130 */ struct Actor* prev;   // in its category's list
    /* 0x134 */ struct Actor* next;   // in its category's list
    /* 0x138 */ ActorFunc init;       // cleared once it has run (Horse_IsActive)
    /* 0x13C */ ActorFunc destroy;
    /* 0x140 */ ActorFunc update; // Actor_Kill clears update and draw
    /* 0x144 */ ActorFunc draw;
    /* 0x148 */ struct ActorOverlay* overlayEntry;
    /* 0x14C */ MtxF modelMtx;             // MM3D's: the actor's model matrix (ObjFlowerpot_Init, EnIshi's draws)
    /* 0x17C */ void* unk_17C;             // MM3D's; EnKusa_Init passes it to FUN_001b654c, a ModelMaterial
    /* 0x180 */ struct Model* unk_180[20]; // MM3D's: models FUN_00191238 deletes (FUN_001ee4b4)
    /* 0x1D0 */ struct Model* unk_1D0;     // MM3D's: one more such model
    /* 0x1D4 */ u8 unk_1D4;                // MM3D's: FUN_00191238 sets 3
    /* 0x1D5 */ char unk_1D5[0x1];
    /* 0x1D6 */ u8 unk_1D6; // MM3D's: FUN_001f4fec sets it when it makes the actor's models
    /* 0x1D7 */ u8 unk_1D7; // MM3D's: EnBigokuta_Update sets 2 each frame and 1 on an arrow hit
    /* 0x1D8 */ u8 unk_1D8; // MM3D's: FUN_004a781c sets the shape up only while it is 0
    /* 0x1D9 */ char unk_1D9[0x15];
    /* 0x1EE */ u8 unk_1EE; // MM3D's: FUN_003e2dc8 returns it over unk_1EF
    /* 0x1EF */ u8 unk_1EF; // MM3D's: 0 counts as 10 (FUN_003e2dc8)
    /* 0x1F0 */ char unk_1F0[0x4];
    /* 0x1F4 */ f32 unk_1F4; // MM3D's: Actor_SpawnAsChildAndCutscene sets 1
} Actor;                     // size = 0x1F8

// mm's ActorProfile (include/z64actor.h).
typedef struct ActorProfile {
    /* 0x00 */ s16 id;
    /* 0x02 */ u8 type; // ACTORCAT_*
    /* 0x04 */ u32 flags;
    /* 0x08 */ s16 objectId;
    /* 0x0C */ u32 instanceSize;
    /* 0x10 */ ActorFunc init;
    /* 0x14 */ ActorFunc destroy;
    /* 0x18 */ ActorFunc update;
    /* 0x1C */ ActorFunc draw;
} ActorProfile; // size = 0x20

#define ALLOCTYPE_ABSOLUTE (1 << 0) // mm's
#define ALLOCTYPE_PERMANENT (1 << 1)

// mm's ActorOverlay (include/z64actor.h).
typedef struct ActorOverlay {
    /* 0x00 */ char file[0x8];
    /* 0x08 */ void* vramStart;
    /* 0x0C */ void* vramEnd;
    /* 0x10 */ void* loadedRamAddr;
    /* 0x14 */ ActorProfile* profile;
    /* 0x18 */ char* name;
    /* 0x1C */ u16 allocType; // ALLOCTYPE_*
    /* 0x1E */ s8 numLoaded;
} ActorOverlay; // size = 0x20

#ifdef __cplusplus
extern "C" {
#endif
extern ActorOverlay D_00657768[]; // mm's gActorOverlayTable
#ifdef __cplusplus
}
#endif

// One actor category's list (docs/actors.md).
typedef struct ActorListEntry {
    /* 0x0 */ int32_t length;
    /* 0x4 */ struct Actor* head;
    /* 0x8 */ int32_t categoryChanged; // an actor changed category and must move to another list
} ActorListEntry;                      // size = 0xC

// One limb's pose relative to its parent, as the update leaves it (docs/actors.md "Skeletons").
typedef struct SkelJoint {
    /* 0x00 */ float mtx[3][4];
    /* 0x30 */ uint32_t unk_30;
} SkelJoint; // size = 0x34

// A loaded CSAB, a skeleton's animation, as far as its players read it: SkelAnime's slot 6 finds it by index and
// Unk63BF7C (include/grezzo/anim_player_factories.h) plays it. The file holds, at the offset in its word at +0x20, the
// frame count and a loop flag.
typedef struct CsabAnim {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ int32_t frameCount;
    /* 0x14 */ uint8_t loop;
} CsabAnim;

typedef struct CsabHeader {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ uint32_t animOffset;
} CsabHeader;

typedef struct CsabResource {
    /* 0x0 */ void* vtable;
    /* 0x4 */ CsabHeader* file;
    /* 0x8 */ uint8_t kind; // Unk63BF7C's Update: 0 poses the joints from it, 1 gives their matrices
} CsabResource;

// What SkelAnime plays, its object at +0x3C: SkelAnime's update (0x238518) and its steps keep this address in a
// register and read the fields from it. The field names are mm's SkelAnime's; mm has them in SkelAnime itself.
typedef struct SkelAnimeUnk3C {
    // MM3D passes an index into the skeleton's animation list, where mm passes a pointer.
    /* 0x00 */ s32 animation;     // the playing animation
    /* 0x04 */ float morphWeight; // 1 when a morph starts; the update takes morphRate off it
    /* 0x08 */ float morphRate;   // 1 / morphFrames
    /* 0x0C */ float curFrame;
    /* 0x10 */ float playSpeed;  // EnNeoReeba_SetupSink's 2.0f
    /* 0x14 */ float startFrame; // what func_808CC820 (EnVm) sets curFrame back to, as mm's sets it to startFrame
    /* 0x18 */ float endFrame; // the frame EnSyatekiOkuta_Hide asks FUN_004cfac0 about, as mm reads skelAnime.endFrame
    /* 0x1C */ float animLength; // oot3d's name, after endFrame; FUN_004ab850 wraps a negative frame by it
    /* 0x20 */ int8_t taper;     // what a tapered morph was given (Animation_ChangeImpl's argument)
    /* 0x21 */ uint8_t unk_21;   // slots 2 and 4 store an argument
    /* 0x22 */ uint8_t unk_22;   // flags: with 4 set, 1 is for the root's x and z and 2 for its y (0x22D3B4)
    /* 0x23 */ char unk_23[0x3];
    /* 0x26 */ uint8_t mode;   // the ANIMMODE_* it was started with
    /* 0x27 */ uint8_t update; // which update slot 8 runs, where mm keeps a function pointer

    // The names are ours. The game has a function of its own for each field. The play speed's is one load, which the
    // linker put in place of the call at 0x30AB4C (func_808D108C; symbols/removed.csv). The frame's are FUN_004d19ec
    // (0x4D19EC) and FUN_004ab850 (0x4AB850), which also add animLength to a negative frame. No copy of one that only
    // returns the frame was found, but EnKaizoku_Advance, EnKaizoku_Circle and EnKaizoku_SpinDodge all need it.
    float GetCurFrame() const {
        return curFrame;
    }
    float GetPlaySpeed() const {
        return playSpeed;
    }
} SkelAnimeUnk3C; // size = 0x28

// An actor's skeleton (docs/actors.md "Skeletons"); the player's is at +0x334. A C++ class with the vtable pointer at
// +0x00; its vtable's address point is 0x63A1D8 and its constructor is 0x22904C. Its size is the step between
// the ten skeletons EnWiz_ChangeAnim (0x2F6428) walks.
typedef struct SkelAnime {
    SkelAnime();             // 0x22904C
    virtual void vfunc_00(); // [0] 0x5A476C: puts every field back to what the constructor sets
    virtual void vfunc_04(); // [1] 0 in the vtable: --vfe removed it
    // [2] to [4] make the model and, where a table is NULL, the joint tables: [2] 0x228C84 starts an animation through
    // slot 7, [3] 0x5A45AC through FUN_0046bf8c (none for -1), [4] 0x228E00 has no CMB manager to keep.
    virtual void vfunc_08(struct ZARInfo* zarInfo, struct PlayState* play, void* cmb, void* arg3, s32 animation,
                          uint8_t arg5, SkelJoint* jointTable, SkelJoint* morphTable);
    virtual void vfunc_0C(struct ZARInfo* zarInfo, struct PlayState* play, void* cmb, void* arg3, s32 animation,
                          SkelJoint* jointTable, SkelJoint* morphTable, int32_t limbCount);
    virtual void vfunc_10(struct ZARInfo* zarInfo, struct PlayState* play, void* cmb, s32 animation, uint8_t arg4,
                          SkelJoint* jointTable, SkelJoint* morphTable);
    virtual void vfunc_14();                              // [5] 0x1FD148 (FUN_001fd148): frees it
    virtual struct CsabResource* vfunc_18(s32 animation); // [6] 0x60A678: the animation by index
    virtual void vfunc_1C(struct PlayState* play, s32 animation, uint8_t mode, float playSpeed, float startFrame,
                          float endFrame, float morphFrames); // [7] 0x1FD1DC: changes the animation
    virtual int32_t vfunc_20(struct PlayState* play); // [8] 0x238518: the update; whether the animation has ended
    virtual SkelJoint* vfunc_24();                    // [9] 0x5A4754: jointTable
    virtual SkelJoint* vfunc_28();                    // [10] 0x5A475C: jointTable
    virtual SkelJoint* vfunc_2C();                    // [11] 0x5A4764: morphTable
    virtual void vfunc_30(s32 animation, uint8_t limbCount, SkelJoint* table); // [12] 0x5A4800

    /* 0x04 */ struct ZARInfo* zarInfo; // the skeleton's object's archive (SkelAnime_SetFaceAnimations)
    /* 0x08 */ void* cmb;               // the CMB manager its model is made from
    /* 0x0C */ char unk_0C[0x20];       // its limb callback object, a Unk63A7D4 (include/grezzo/class_0063a7d4.h)
    /* 0x2C */ struct Unk63BDE4* limbCallback; // the model's: the one above, or what FUN_002234c0 was given
    /* 0x30 */ char unk_30[0x4];
    /* 0x34 */ struct Model* model; // what SkelAnime_DrawOpa queues
    /* 0x38 */ int32_t unk_38;
    /* 0x3C */ SkelAnimeUnk3C unk_3C;
    /* 0x64 */ char unk_64[0x18];
    /* 0x7C */ uint8_t limbCount;
    /* 0x7D */ uint8_t unk_7D;
    /* 0x7E */ uint8_t unk_7E;
    /* 0x7F */ uint8_t unk_7F;        // 1 while it is counted in D_0064FB70's third word
    /* 0x80 */ SkelJoint* jointTable; // limbCount joints, posed in the update, read by the draw
    /* 0x84 */ SkelJoint* morphTable; // the second joint table, what a morph starts from
    /* 0x88 */ uint8_t unk_88;
    /* 0x89 */ uint8_t
        unk_89; // given to the pose of each frame (0x23D130); SubS_ChangeAnimationByInfoS's callers set it
    /* 0x8A */ uint8_t ownsTables; // the joint tables came from the heap, so slot 5 frees them
    /* 0x8B */ char unk_8B[0x1];
} SkelAnime; // size = 0x8C

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h.
typedef enum NpcTrackingMode {
    /* 0 */ NPC_TRACKING_PLAYER_AUTO_TURN,
    /* 1 */ NPC_TRACKING_NONE,
    /* 2 */ NPC_TRACKING_HEAD_AND_TORSO,
    /* 3 */ NPC_TRACKING_HEAD,
    /* 4 */ NPC_TRACKING_FULL_BODY
} NpcTrackingMode;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h; the same layout in MM3D (EnMaYto_Update).
typedef struct NpcInteractInfo {
    /* 0x00 */ s16 talkState;
    /* 0x02 */ s16 trackingMode;
    /* 0x04 */ s16 autoTurnTimer;
    /* 0x06 */ s16 autoTurnState;
    /* 0x08 */ Vec3s headRot;
    /* 0x0E */ Vec3s torsoRot;
    /* 0x14 */ f32 yOffset;
    /* 0x18 */ Vec3f trackPos;
    /* 0x24 */ char unk_24[0x4];
} NpcInteractInfo; // size = 0x28

// An NPC's face and blink timer; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/face_change.h.
typedef struct FaceChange {
    /* 0x0 */ s16 face;
    /* 0x2 */ s16 timer;
} FaceChange; // size = 0x4

// mm's: how an animation moves the actor (z64animation.h).
#define ANIM_FLAG_4 (1 << 2)
#define ANIM_FLAG_ENABLE_MOVEMENT (1 << 3)
#define ANIM_FLAG_NOMOVE (1 << 4)
#define ANIM_FLAG_80 (1 << 7)

// How an animation plays (Animation_ChangeImpl); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64animation.h.
typedef enum AnimationMode {
    /* 0 */ ANIMMODE_LOOP,
    /* 1 */ ANIMMODE_LOOP_INTERP,
    /* 2 */ ANIMMODE_ONCE,
    /* 3 */ ANIMMODE_ONCE_INTERP,
    /* 4 */ ANIMMODE_LOOP_PARTIAL,
    /* 5 */ ANIMMODE_LOOP_PARTIAL_INTERP
} AnimationMode;

typedef enum AnimationTaper {
    /* -1 */ ANIMTAPER_DECEL = -1,
    /*  0 */ ANIMTAPER_NONE,
    /*  1 */ ANIMTAPER_ACCEL
} AnimationTaper;

// One entry of an actor's animation table for Actor_ChangeAnimationByInfo; from zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, include/z64animation.h. mm's mode is a u8. MM3D's is wider: the game cuts it to a byte when it passes
// it (0x2CD900 and 0x2CD90C, 0x2F4A78 and 0x2F4A84). An s32 gives that code; an enum of the same size isn't ruled out.
typedef struct AnimationInfo {
    /* 0x00 */ s32 animation;
    /* 0x04 */ f32 playSpeed;
    /* 0x08 */ f32 startFrame;
    /* 0x0C */ f32 frameCount;
    /* 0x10 */ s32 mode;
    /* 0x14 */ f32 morphFrames;
} AnimationInfo; // size = 0x18

// The short form of AnimationInfo, for SubS_ChangeAnimationByInfoS and FUN_00315444; from zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64animation.h.
typedef struct AnimationInfoS {
    /* 0x00 */ s32 animation;
    /* 0x04 */ f32 playSpeed;
    /* 0x08 */ s16 startFrame;
    /* 0x0A */ s16 endFrame;
    /* 0x0C */ u8 mode;
    /* 0x0E */ s16 morphFrames;
} AnimationInfoS; // size = 0x10

// An animation table entry for SubS_ChangeAnimationBySpeedInfo; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64animation.h.
typedef struct AnimationSpeedInfo {
    /* 0x0 */ s32 animation;
    /* 0x4 */ f32 playSpeed;
    /* 0x8 */ u8 mode;
    /* 0xC */ f32 morphFrames;
} AnimationSpeedInfo; // size = 0x10

// The calls that queue a skeleton's model (r1 the SkelAnime), from the start of SkelAnime_DrawOpa
// and of SkelAnime_DrawOpaEx, which takes one more word from its caller.
#define SKELANIME_DRAW_OPA_QUEUE_CALL 0x48
#define SKELANIME_DRAW_OPA_EX_QUEUE_CALL 0x40

// Actor.flags bits, the N64 game's names.
// Actor.bgCheckFlags bits, the N64 game's names.
// Actor damage-effect draw types; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h, as far as used.
// Actor_SetColorFilter's colorFlag and bufFlag; MM3D's color flags are mm's shifted 8 bits up.
#define COLORFILTER_COLORFLAG_GRAY 0x800000
#define COLORFILTER_COLORFLAG_RED 0x400000
#define COLORFILTER_COLORFLAG_BLUE 0x000000
#define COLORFILTER_BUFFLAG_OPA 0x0000
#define COLORFILTER_INTENSITY_FLAG 0x8000

#define ACTOR_DRAW_DMGEFF_FIRE 0
#define ACTOR_DRAW_DMGEFF_BLUE_FIRE 1
#define ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX 10
#define ACTOR_DRAW_DMGEFF_FROZEN_SFX 11
#define ACTOR_DRAW_DMGEFF_LIGHT_ORBS 20
#define ACTOR_DRAW_DMGEFF_BLUE_LIGHT_ORBS 21
#define ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_SMALL 30
#define ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_MEDIUM 31
#define ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_LARGE 32

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h: a limb with no body part.
#define BODYPART_NONE -1

#define BGCHECKFLAG_GROUND (1 << 0)       // standing on the ground
#define BGCHECKFLAG_GROUND_TOUCH (1 << 1) // landed this frame
#define BGCHECKFLAG_WALL (1 << 3)         // touching a wall
#define BGCHECKFLAG_CEILING (1 << 4)      // touching a ceiling
#define BGCHECKFLAG_WATER (1 << 5)        // in water
#define BGCHECKFLAG_WATER_TOUCH (1 << 6)  // entered water this frame
#define BGCHECKFLAG_PLAYER_400 (1 << 10)  // the player is the thing to shadow; func_800B4AEC runs first

// Actor.dropFlag values, the N64 game's names.
#define DROPFLAG_NONE (0)
#define DROPFLAG_1 (1 << 0)
#define DROPFLAG_2 (1 << 1)
#define DROPFLAG_20 (1 << 5)

#define ACTOR_FLAG_ATTENTION_ENABLED (1 << 0)
#define ACTOR_FLAG_HOSTILE (1 << 2)
#define ACTOR_FLAG_FRIENDLY (1 << 3)
#define MASS_IMMOVABLE 0xFF                         // CollisionCheckInfo.mass: never pushed
#define MASS_HEAVY 0xFE                             // CollisionCheckInfo.mass: pushed by MASS_IMMOVABLE only
#define ACTOR_FLAG_UPDATE_CULLING_DISABLED (1 << 4) // updates even when off screen
#define ACTOR_FLAG_DRAW_CULLING_DISABLED (1 << 5)   // draws even when off screen
#define ACTOR_FLAG_INSIDE_CULLING_VOLUME (1 << 6)
#define ACTOR_FLAG_REACT_TO_LENS (1 << 7)
#define ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR (1 << 9)
#define ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER (1 << 10)
#define ACTOR_FLAG_HOOKSHOT_ATTACHED (1 << 13)
#define ACTOR_FLAG_ATTACHED_TO_ARROW (1 << 15)
#define ACTOR_FLAG_IGNORE_QUAKE (1 << 12)
#define ACTOR_FLAG_TALK (1 << 8) // talking
#define ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED (1 << 16)
#define ACTOR_FLAG_CAN_PRESS_HEAVY_SWITCHES (1 << 17)
#define ACTOR_FLAG_TALK_WITH_C_UP (1 << 18) // Tatl's C-up hint
#define ACTOR_FLAG_FREEZE_EXCEPTION (1 << 20)
#define ACTOR_FLAG_SFX_FOR_PLAYER_BODY_HIT (1 << 24)
#define ACTOR_FLAG_UPDATE_DURING_OCARINA (1 << 25)
#define ACTOR_FLAG_CAN_PRESS_SWITCHES (1 << 26)
#define ACTOR_FLAG_OCARINA_INTERACTION (1 << 29) // an ocarina interaction is already offered
#define ACTOR_FLAG_MINIMAP_ICON_ENABLED (1 << 31)
// MM3D's actor ids, as far as the C compares them (func_800BC444); mm's names, MM3D's numbers (docs/actors.md, "Actor
// numbers").
#define ACTOR_EN_HAKUROCK 0x17A // mm's 0x1EA (EnHakurock_Stalactite_StuckInGround's test)
#define ACTOR_EN_MARUTA 0x188   // mm's 0x1F8 (EnKendoJs_SpawnLog)
#define ACTOR_EN_BOM 0x9
#define ACTOR_EN_NIW 0x11
#define ACTOR_EN_BOX 0x6 // its profile (0x671CE8)
#define ACTOR_EN_OKUTA 0x8
#define ACTOR_EN_FISH 0x16       // its profile (0x682AA0)
#define ACTOR_EN_HORSE 0xD       // func_80938AD8's search (ObjBean)
#define ACTOR_EN_FU_KAGO 0x148   // MM3D's id (BgFuMizu's search)
#define ACTOR_BG_FU_KAITEN 0x143 // MM3D's id (EnFu_Init's search)
#define ACTOR_EN_FU_MATO 0x147   // MM3D's id (EnFu_Init)
#define ACTOR_BG_FU_MIZU 0x150   // MM3D's id (EnFu_Init)
#define ACTOR_OBJ_OSHIHIKI 0x54  // mm's 0x7A
#define ACTOR_EN_HONOTRAP 0x61   // mm's 0x8C
#define ACTOR_EN_SOB1 0xD4       // mm's 0x135 (EnBaba_FindBombShopkeeper)
#define ACTOR_EN_AN 0x192        // mm's 0x202 (DmTag's search)
#define ACTOR_EN_GK 0x191        // mm's 0x201 (EnSGoro_FindGoronChild)
#define ACTOR_EN_OT 0x194        // mm's 0x205 (BgSinkaiKabe_Init's seahorse)
#define ACTOR_EN_DRAGON 0x195    // mm's 0x206 (BgSinkaiKabe_Init's Deep Python)
#define ACTOR_EN_AH 0x1E2        // mm's 0x253
#define ACTOR_EN_BOMBF 0x27
#define ACTOR_EN_BOM_CHU 0x4F
#define ACTOR_EN_ITEM00 0xE
#define ACTOR_DM_HINA 0xDC      // mm's 0x140 (func_808B9B30)
#define ACTOR_EN_RD 0x3C        // EnRd_UpdateParentForOtherRedeads's search
#define ACTOR_EN_MINIDEATH 0x37 // mm's 0x44 (EnMinideath_SwarmFollower)
#define ACTOR_EN_HGO 0x1E0      // mm's 0x251 (func_80C06D90's search)
#define ACTOR_EN_ELF 0x10
#define ACTOR_EN_ARROW 0xF
#define ACTOR_EN_BOOM 0x1E          // mm's 0x20 (func_800BC270)
#define ACTOR_ARMS_HOOK 0x32        // mm's 0x3D (func_800BC270)
#define ACTOR_EN_BOM_BOWL_MAN 0xC1  // EnBombers_Init's spawn
#define ACTOR_EN_WATER_EFFECT 0x109 // FUN_0054d2dc's spawn (Boss_03)
#define ACTOR_EN_GRASSHOPPER 0xB1   // EnGrasshopper_Init
#define ACTOR_ITEM_ETCETERA 0x5A    // mm's 0x80
#define ACTOR_EN_SW 0x40            // mm's 0x50
#define ACTOR_EN_KNIGHT 0xBA        // mm's 0x115
#define ACTOR_EN_MKK 0xFF           // mm's 0x164
#define ACTOR_EFF_CHANGE 0xFB       // mm's 0x160
#define ACTOR_EN_TORCH2 0x1F        // mm's 0x21
#define ACTOR_EN_BAT 0xF6           // mm's 0x15B
#define ACTOR_EN_FU 0x80            // mm's 0x0B5
#define ACTOR_EN_GM 0x74            // mm's 0xA4
#define ACTOR_OBJ_ETCETERA 0x11B    // mm's 0x183
#define ACTOR_EN_CLEAR_TAG 0x73     // mm's 0xA2
#define ACTOR_BG_GORON_OYU 0x18E    // MM3D's id (ObjGhaka_Init)
#define ACTOR_BG_INGATE 0x77        // mm's 0xA7 (EnBigokuta_IsNearSwampBoat)
#define ACTOR_EN_TEST3 0xF4         // mm's 0x1A1
#define ACTOR_EN_TEST 0x01          // mm's 0x01 (EnFall_MoonsTear_Fall's spawn)
#define ACTOR_EN_ELFORG 0x145       // mm's 0x1B0
#define ACTOR_EN_RAIL_SKB 0x1A1
#define ACTOR_BG_IKANA_DHARMA 0x202
#define ACTOR_OBJ_KINOKO 0x1CA    // mm's 0x23B
#define ACTOR_OBJ_KIBAKO 0x5B     // mm's 0x81
#define ACTOR_OBJ_ICE_POLY 0x63   // mm's 0x8E
#define ACTOR_OBJ_ICEBLOCK 0xDF   // mm's 0x143
#define ACTOR_EN_RACEDOG 0x17E    // mm's 0x1EE
#define ACTOR_EN_FSN 0x157        // mm's 0x1C4 (EnSuttari_GetActorById)
#define ACTOR_EN_BIGPO 0x197      // mm's 0x208
#define ACTOR_EN_MA_YTS 0x1AE     // MM3D's id (func_80B90E50)
#define ACTOR_DEMO_KANKYO 0x3A    // MM3D's id (ShotSun_TriggerFairy)
#define ACTOR_OBJ_NOZOKI 0x1C2    // MM3D's id (EnTest3_HandleTalk_LookAtPeephole)
#define ACTOR_EN_BSB 0x21E        // mm's 0x28F
#define ACTOR_EN_ESTONE 0x124     // mm's 0x18E (EnEgol_Slam)
#define ACTOR_EN_PEEHAT 0x13      // mm's 0x14 (func_80897390's larvae)
#define ACTOR_EN_SKB 0xA0         // mm's 0xED
#define ACTOR_EN_PST 0x182        // mm's 0x1F2 (EnTest3_ProcessSchedule_FindMailCarrier)
#define ACTOR_EN_SYATEKI_MAN 0xC2 // MM3D's id (EnSyatekiOkuta_AttachToShootingGalleryMan's search)
#define ACTOR_EN_MNK 0x133        // mm's 0x19E
#define ACTOR_EN_BIGOKUTA 0x13D   // mm's 0x1A8
#define ACTOR_EN_KAKASI 0x8A      // mm's 0xCA
#define ACTOR_EN_ZOV 0x1E1        // mm's 0x252
#define ACTOR_EN_BAL 0x10E        // mm's 0x176
#define ACTOR_EN_DNQ 0x104        // mm's 0x16A
#define ACTOR_EN_DG 0x98          // EnDg_CheckForBremenMaskMarch's search
#define ACTOR_EN_GE1 0x70         // mm's 0x9F
#define ACTOR_EN_GE3 0xA8         // mm's 0xFA
#define ACTOR_EN_KAIZOKU 0x1AC    // mm's 0x21D
#define ACTOR_EN_GE2 0x1AD        // mm's 0x21E
#define ACTOR_EN_PM 0x166         // mm's 0x1D5
#define ACTOR_EN_NB 0x1D2         // mm's 0x243
#define ACTOR_EN_IG 0x205         // mm's 0x276
#define ACTOR_EN_GIRLA 0x2        // EnOssan_InitShop spawns it
#define ACTOR_EN_PART 0x3
#define ACTOR_BOSS_05 0xCF
#define ACTOR_EN_DOOR 0x5       // SubS_FindScheduleDoor's search
#define ACTOR_BG_IKNV_OBJ 0x1EB // mm's 0x25C (EnTest3_SetupTalk_CutsceneCheck)
#define ACTOR_EN_COL_MAN 0x16A  // mm's 0x1D9 (EnJso2_BlowUp's bomb)
#define ACTOR_OBJ_HAKAISI 0x174 // func_80B70D24 (EnRailSkb) searches for it
#define ACTOR_EN_FISH2 0x181    // mm's 0x1F1 (FUN_003bd64c's search)
#define ACTOR_EN_BEE 0x193      // mm's 0x204 (func_8098D8C8's spawns)
#define ACTOR_EN_AL 0x1F1       // mm's 0x262 (func_80950DB8's search)

// Actor.audioFlags; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h.
#define ACTOR_AUDIO_FLAG_SFX_ACTOR_POS_1 (1 << 0)
#define ACTOR_AUDIO_FLAG_SFX_ACTOR_POS_2 (1 << 1)
#define ACTOR_AUDIO_FLAG_SFX_CENTERED_1 (1 << 2)
#define ACTOR_AUDIO_FLAG_SFX_CENTERED_2 (1 << 3)
#define ACTOR_AUDIO_FLAG_SFX_TIMER (1 << 4)
#define ACTOR_AUDIO_FLAG_SEQ_KAMARO_DANCE (1 << 5)
#define ACTOR_AUDIO_FLAG_SEQ_MUSIC_BOX_HOUSE (1 << 6)
#define ACTOR_AUDIO_FLAG_SFX_ALL 0x1F
#define ACTOR_FLAG_LOCK_ON_DISABLED (1 << 27) // cannot be locked onto

#define TATL_HINT_ID_DEEP_PYTHON 0x0E
#define TATL_HINT_ID_ARMOS 0x13
#define TATL_HINT_ID_IGOS_DU_IKANA 0x16
#define TATL_HINT_ID_LEEVER 0x47
#define TATL_HINT_ID_STALCHILD 0x55
#define TATL_HINT_ID_OCTOROK 0x42
#define TATL_HINT_ID_REDEAD 0x2A
#define TATL_HINT_ID_GIBDO 0x2D
#define TATL_HINT_ID_WALLMASTER 0x30
#define TATL_HINT_ID_SKULLFISH 0x5B
#define TATL_HINT_ID_NONE 0xFF

// An actor with dynamic collision (a platform, a block); the N64 game's DynaPolyActor, laid out as
// DynaPolyActor_Init writes it.
#define DYNA_TRANSFORM_POS (1 << 0)   // DynaPolyActor.transformFlags: carried actors move with it
#define DYNA_TRANSFORM_ROT_Y (1 << 1) // and turn with it

typedef struct DynaPolyActor {
    /* 0x000 */ struct Actor actor;
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ f32 pushForce;
    /* 0x200 */ f32 unk14C;
    /* 0x204 */ s16 yRotation;
    /* 0x206 */ u8 interactFlags; // DYNA_INTERACT_*
    /* 0x207 */ char unk_207[0x1];
    /* 0x208 */ u32 transformFlags; // DynaPolyActor_Init's second argument: DYNA_TRANSFORM_*
} DynaPolyActor;                    // size = 0x20C

// What is on or above a DynaPolyActor; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h.
#define DYNA_INTERACT_ACTOR_ON_TOP (1 << 0)
#define DYNA_INTERACT_PLAYER_ON_TOP (1 << 1)
#define DYNA_INTERACT_PLAYER_ABOVE (1 << 2)
#define DYNA_INTERACT_ACTOR_SWITCH_PRESSED (1 << 3)
#define DYNA_INTERACT_ACTOR_HEAVY_SWITCH_PRESSED (1 << 4)

// What Actor_UpdateBgCheckInfo checks; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h.
#define UPDBGCHECKINFO_FLAG_1 (1 << 0) // check wall
#define UPDBGCHECKINFO_FLAG_2 (1 << 1) // check ceiling
#define UPDBGCHECKINFO_FLAG_4 (1 << 2) // check floor and water
#define UPDBGCHECKINFO_FLAG_8 (1 << 3)
#define UPDBGCHECKINFO_FLAG_10 (1 << 4)
#define UPDBGCHECKINFO_FLAG_40 (1 << 6)
#define UPDBGCHECKINFO_FLAG_80 (1 << 7)

#define ACTOR_PLAYER 0 // the player's actor id

#define ROOM_TYPE_NORMAL 0  // mm's RoomType: a room whose bushes sway (EnKusa_Update)
#define ROOM_TYPE_INDOORS 2 // mm's RoomType (func_80123140)

#define ACTORCAT_BG 1
#define ACTORCAT_PLAYER 2
#define ACTORCAT_EXPLOSIVES 3
#define ACTORCAT_NPC 4
#define ACTORCAT_ENEMY 5
#define ACTORCAT_PROP 6
#define ACTORCAT_ITEMACTION 7
#define ACTORCAT_MISC 8
#define ACTORCAT_BOSS 9
#define ACTORCAT_DOOR 10
#define ACTORCAT_CHEST 11

// Actor.attentionRangeType: how far away the actor can be targeted or talked to; from zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64actor.h.
typedef enum AttentionRangeType {
    /* 0 */ ATTENTION_RANGE_0,
    /* 1 */ ATTENTION_RANGE_1,
    /* 2 */ ATTENTION_RANGE_2,
    /* 3 */ ATTENTION_RANGE_3,
    /* 4 */ ATTENTION_RANGE_4,
    /* 5 */ ATTENTION_RANGE_5,
    /* 6 */ ATTENTION_RANGE_6,
    /* 7 */ ATTENTION_RANGE_7,
    /* 8 */ ATTENTION_RANGE_8,
    /* 9 */ ATTENTION_RANGE_9,
    /* 10 */ ATTENTION_RANGE_10
} AttentionRangeType;

// An attention range: from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/code/z_actor.c.
typedef struct AttentionRangeParams {
    /* 0x0 */ f32 attentionRangeSq;
    /* 0x4 */ f32 lockOnLeashScale;
} AttentionRangeParams; // size = 0x8

#ifdef __cplusplus
extern "C" {
#endif
extern AttentionRangeParams gAttentionRanges[]; // 0x006574FC
#ifdef __cplusplus
}
#endif
#define ACTORCAT_COUNT 12

// A CMAB material animation's file (docs/frame.md "Material animations"): the animation's block at
// `animOffset` from its start.
typedef struct CmabHeader {
    /* 0x00 */ char magic[4]; // "cmab"
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ uint32_t animOffset;
} CmabHeader;

typedef struct CmabAnim {
    /* 0x0 */ int32_t unk_0;
    /* 0x4 */ int32_t frameCount; // AnimPlayer_Step wraps or holds the frame here
} CmabAnim;

// A loaded CMAB, as an AnimPlayer holds it.
typedef struct CmabResource {
    /* 0x0 */ void* vtable;
    /* 0x4 */ CmabHeader* file;
} CmabResource;

// What an AnimPlayer applies its frame to: AnimPlayer::Update calls slot 2 of each target with the
// model and the frame (docs/grezzo_classes.md). The other two slots are not read yet.
struct AnimTarget {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void Apply(void* model, float frame); // [2]
};

// The allocator Grezzo's model and layout classes are made and freed through: the pointer at 0x6A3A48 (D_006A3A48's
// first word, returned by FUN_001ccdb4). The class whose vtable address point is 0x63BB04; its constructor (0x105E54)
// clears the fields, and 0x103ED4 gives it 0x60 bytes. No assert string names it. The slots not listed are 0 in the
// vtable (--vfe); both allocating slots pass on to 0x13CB60.
// The heap an Unk63BB04 allocates from, built inline at its +0x04 by 0x105E54, which clears +0x04 to +0x18 and +0x54.
// 0x13CB60 allocates from it (and counts the blocks at +0x54) and 0x151CE4 frees into it.
struct Unk63AF88 {
    /* 0x00 */ void* vtable; // 0x63AF88
    /* 0x04 */ int32_t unk_04[6];
    /* 0x1C */ char unk_1C[0x38];
    /* 0x54 */ int32_t unk_54;
}; // size = 0x58

struct Unk63BB04 {
    virtual ~Unk63BB04();                                 // [0] and [1] 0
    virtual void* Alloc(uint32_t size);                   // [2] 0x5E2C1C: aligned to 4
    virtual void vfunc_0C();                              // [3] 0
    virtual void* vfunc_10(uint32_t size, int32_t align); // [4] 0x5E2BF4: Alloc with the alignment given
    virtual void vfunc_14();                              // [5] 0
    virtual void Free(void* ptr);                         // [6] 0x5E2BE0: nothing when ptr is NULL

    /* 0x04 */ Unk63AF88 heap; // the slots pass it on
    /* 0x5C */ char unk_5C[0x4];
}; // size = 0x60

// A material animation playing on a model (docs/frame.md "Material animations"; the class is worked
// through in docs/grezzo_classes.md). A C++ class with the vtable pointer at +0x00. Its vtable is
// 0x63BF18-0x63BF74: two header words (no RTTI) and 21 slots from 0x63BF20, three of them 0 (virtuals
// armlink removed, --vfe). AnimPlayer::Step adds `speed` to `frame`, wraps it at the animation's frame
// count when `loop` is set and holds it at the end otherwise; AnimPlayer::Update steps it when
// `autoStep` is set, then applies the frame to each target. The destructor is the key function:
// src/game/anim_player.cpp defines it, so that file emits the vtable. Slots 5, 18 and 20 are in
// symbols/vtable_zeros.csv.
struct AnimPlayer {
    AnimPlayer(); // 0x1F203C
    // [0] 0x1EE430 (complete) and [1] 0x5EC464 (deleting): give each target back to the allocator (Unk63BB04)
    virtual ~AnimPlayer();
    virtual void Step();                      // [2] 0x5EC308
    virtual void Update();                    // [3] 0x223F8C
    virtual void SetAnim(CmabResource* anim); // [4] 0x229B94: sets anim, the frame to 0 and done to false
    virtual void vfunc_14();                  // [5] 0 in the vtable: --vfe removed it
    virtual void SetModel(void* model);       // [6] 0x5EC410: stores `model`
    virtual void SetSpeed(float speed);       // [7] 0x5EC400: stores `speed`, which Step adds to the frame
    virtual void SetLoop(uint8_t loop);       // [8] 0x5EC450: stores `loop`
    virtual void Pause();                     // [9] 0x5EC444: sets `paused`
    virtual void Resume();                    // [10] 0x5EC458: clears `paused`
    virtual void SetGroup(uint8_t group);     // [11] 0x5EC408: stores `group`
    virtual uint8_t FUN_00610a44();           // [12] 0x610A44: returns `group`
    virtual int FUN_00610a18();               // [13] 0x610A18: whether `group`'s bit is set in the word at 0x6A3A18;
                                              // Step skips its step while it is nonzero
    virtual float FUN_00610a4c();             // [14] 0x610A4C: returns `frame`
    virtual void vfunc_3C(float frame);       // [15] 0x22401C: takes a frame in s0
    virtual float vfunc_40();                 // [16] 0x6109CC: returns `anim`'s frame count
    virtual char FUN_006109c4();              // [17] 0x6109C4: returns `done`, loaded signed
    virtual void vfunc_48();                  // [18] 0 in the vtable: --vfe removed it
    virtual CmabResource* FUN_006109bc();     // [19] 0x6109BC: returns `anim`
    virtual void vfunc_50();                  // [20] 0 in the vtable: --vfe removed it

    /* 0x04 */ int32_t unk_04; // the constructor sets 1
    /* 0x08 */ void* model;
    /* 0x0C */ CmabResource* anim;
    /* 0x10 */ float frame;
    /* 0x14 */ float speed;
    /* 0x18 */ uint8_t loop;
    /* 0x19 */ uint8_t paused; // no step while set, nor while its group's bit is in 0x6A3A18
    /* 0x1A */ uint8_t done;   // the frame reached the end
    /* 0x1B */ uint8_t autoStep;
    /* 0x1C */ uint8_t group;
    /* 0x1D */ char unk_1D[0x3];
    /* 0x20 */ AnimTarget* targets[32];
    /* 0xA0 */ int32_t targetCount;
}; // size = 0xA4

// zeldaret/oot3d's FaceAnimations (include/z3Danimation.hpp): an NPC's face material animations, which
// SkelAnime_SetFaceAnimations sets up from the skeleton's archive by index.
class FaceAnimations {
  public:
    void Destroy();                            // 0x1FDB54: destroys each present animation
    void FUN_0021b124(s32 index, s32 frame);   // 0x21B124: stops animation index at frame, unless paused
    void FUN_0021b098(struct PlayState* play); // 0x21B098: updates each present animation

    /* 0x00 */ uint8_t present[3];
    /* 0x03 */ uint8_t paused; // play's byte 0xAAC bit 0, taken at each update
    /* 0x04 */ AnimPlayer players[3];
}; // size = 0x1F0

// What FUN_001f26c8 returns for a model, and what an actor keeps at +0x17C, as far as the functions on it read it
// (EnSnowman_Melt fades a skeleton's model through it).
typedef struct ModelMaterial {
    /* 0x000 */ void* unk_000; // Actor_SpawnAsChildAndCutscene sets it from FUN_001da234
    /* 0x004 */ uint8_t flags; // FUN_001e4d54 sets bit index
    /* 0x005 */ char unk_005[0x1];
    /* 0x006 */ s8 unk_006; // FUN_001b6518 sets it
    /* 0x007 */ char unk_007[0x1];
    /* 0x008 */ Color_RGBAf colors[6]; // its constant colours: FUN_00610830 reads one, FUN_001e4a8c sets one
    /* 0x068 */ char unk_068[0x4];
    /* 0x06C */ uint8_t unk_06C; // four bits: FUN_001e884c sets one, FUN_001fd5e8 clears one, FUN_0061081c tests one
    /* 0x06D */ char unk_06D[0x485];
    /* 0x4F2 */ bool unk_4F2; // FUN_001e4a8c takes the alpha's effect on the drawing only while it is set
    /* 0x4F3 */ bool unk_4F3; // FUN_0059c1e0 keeps unk_4F2 here meanwhile
    /* 0x4F4 */ bool unk_4F4; // FUN_005e7db4 sets it, FUN_005e7dc0 clears it
    /* 0x4F5 */ char unk_4F5[0x1];
    /* 0x4F6 */ s8 unk_4F6; // FUN_001b654c sets it
    /* 0x4F7 */ char unk_4F7[0x3];
    /* 0x4FA */ u8 unk_4FA;  // bit 0: unk_006 or unk_4F6 has changed
    /* 0x4FC */ u32 unk_4FC; // FUN_005e7d24 sets it, and unk_540
    /* 0x500 */ char unk_500[0x40];
    /* 0x540 */ MtxF unk_540;
} ModelMaterial; // the start of the 0x59C-byte object Unk1D7194 (include/unk_17f1f4.h)

// Keeps unk_4F2 in unk_4F3 and sets it.
static inline void ModelMaterial_SetUnk4F2(ModelMaterial* material, bool value) {
    material->unk_4F3 = material->unk_4F2;
    material->unk_4F2 = value;
}

// A model's material animations, updated together by AnimPlayerList_Update.
struct AnimPlayerList {
    /* 0x0 */ uint16_t count;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ AnimPlayer* players; // `count` of them

    void Update(); // AnimPlayerList_Update (0x194B4C)
};

// AnimPlayerList_Update's call of each player's AnimPlayer_Update (r0 the player), from its start.
#define ANIM_PLAYER_LIST_UPDATE_CALL 0x30
// Model_Update's call of its material animation's update through the player's vtable (r0 the
// player at the model's +0x98, r1 the method: AnimPlayer_Update for an AnimPlayer), from its start.
#define MODEL_UPDATE_MATERIAL_CALL 0x58

// A model. A C++ class with the vtable pointer at +0x00; its vtable's address point is 0x63BED4 and its constructor is
// 0x1416D0, which FUN_001fd6f4 (0x1FD6F4) calls on 0xD4 bytes. It derives from the class at 0x63C094 (constructor
// 0x14207C), which Unk63C030 (include/grezzo/class_0063c030.h) derives from too, and that from Unk63C070. The parts are
// declared in include/grezzo/; FUN_001fd6f4 has the factories in Unk1097F4 make the first three.
struct Model {
    virtual ~Model(); // [0] 0x5EC220: deletes its parts; [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(struct Unk63C030Visitor* visitor); // [2] 0x5EC1AC: calls the visitor's slot 3 with the model
    virtual void vfunc_0C();           // [3] 0x5EC13C: buildScaled (0x5EED3C), then the world bounding sphere
    virtual void vfunc_10();           // [4] 0x610AD8
    virtual void vfunc_14();           // [5] 0
    virtual void vfunc_18();           // [6] 0x610AE0
    virtual void vfunc_1C(MtxF* mtx);  // [7] 0x5EED6C
    virtual void vfunc_20();           // [8] 0
    virtual void vfunc_24(Vec3f* pos); // [9] 0x2240E0: the position in unk_18
    virtual void vfunc_28(Vec3s* rot); // [10] 0x5EED94: the rotation in unk_18, then slot 9 with its position

    /* 0x04 */ void* unk_04;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ Vec3f scale; // 0x2240F8 sets it
    /* 0x18 */ MtxF unk_18; // the model's own matrix; 0x2240E8 sets its position
    /* 0x48 */ MtxF unk_48; // unk_18 with the scale (buildScaled), what the skeleton and the sphere are taken through
    /* 0x78 */ Vec3f unk_78;
    /* 0x84 */ Vec3f unk_84;
    /* 0x90 */ struct Unk63C018* skeleton;
    /* 0x94 */ struct Unk63BF7C* skelPlayer;  // its skeletal animation's player (Model_Update steps it)
    /* 0x98 */ AnimPlayer* materialAnim;      // its material animation (Model_Update steps it)
    /* 0x9C */ void* unk_9C;                  // what FUN_001ff064 and FUN_001e4adc set materials' constants in
    /* 0xA0 */ struct Unk63BCE4* unk_A0;      // what draws it: its joints, materials and resource
    /* 0xA4 */ struct Unk63BCE4* unk_A4;      // a second one, only when the maker's unk_2C is set
    /* 0xA8 */ struct Unk63BBB4Resource* res; // 0x14169C sets it, counting its users
    /* 0xAC */ int32_t unk_AC;
    /* 0xB0 */ Vec3f boundsCenter; // from its first material's box, halved
    /* 0xBC */ float boundsRadius;
    /* 0xC0 */ Vec3f worldBoundsCenter; // slot 3 takes it through unk_48
    /* 0xCC */ float worldBoundsRadius; // boundsRadius by the largest scale
    /* 0xD0 */ uint8_t unk_D0;          // the constructor sets 1
    /* 0xD1 */ char unk_D1[0x3];
}; // size = 0xD4

extern "C" MtxF* FUN_00239320(Model* model, s32 jointIndex); // 0x239320: a joint's matrix

// The current scene's flags (docs/oot3d_shared.md "Scene flags"); the N64 game's ActorContextSceneFlags, as
// far as the Flags_* functions show it.
#define SWITCH_FLAG_NONE -1

typedef struct ActorContextSceneFlags {
    /* 0x00 */ uint32_t switches[4];
    /* 0x10 */ uint32_t chest;
    /* 0x14 */ uint32_t clearedRoom;
    /* 0x18 */ uint32_t clearedRoomTemp;
    /* 0x1C */ uint32_t collectible[4];
} ActorContextSceneFlags; // size = 0x2C

// ActorContext.flags; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h, as far as it is used.
#define ACTORCTX_FLAG_0 (1 << 0)
#define ACTORCTX_FLAG_3 (1 << 3)
#define ACTORCTX_FLAG_4 (1 << 4)
#define ACTORCTX_FLAG_TELESCOPE_ON (1 << 1)
#define ACTORCTX_FLAG_2 (1 << 2)
#define ACTORCTX_FLAG_5 (1 << 5)
#define ACTORCTX_FLAG_6 (1 << 6)
#define ACTORCTX_FLAG_7 (1 << 7)

// An actor's entry in ActorContext's shared memory; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64actor.h.
typedef struct ActorSharedMemoryEntry {
    /* 0x0 */ s16 id;
    /* 0x2 */ s8 isDynamicallyInitialised;
    /* 0x4 */ void* ptr;
} ActorSharedMemoryEntry; // size = 0x8

// The player's last impact on the ground; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64actor.h.
typedef struct PlayerImpact {
    /* 0x00 */ u8 type; // PLAYER_IMPACT_*
    /* 0x01 */ u8 timer;
    /* 0x04 */ f32 dist;
    /* 0x08 */ Vec3f pos;
} PlayerImpact; // size = 0x14

#define PLAYER_IMPACT_GORON_GROUND_POUND 0
#define PLAYER_IMPACT_BONK 2
// Parameters and counts more than one actor uses, from mm's headers of the actor each is named for.
#define ATTACK_NIW_REGULAR 0 // spawned by EnNiw
#define BUBBLE_ANIM_DAMAGE 2 // an index
#define BUBBLE_ANIM_FLYING 0 // mm's gBubbleFlyingAnim, an index
#define BUBBLE_BODYPART_MAX 5
#define CLEAR_TAG_LARGE_EXPLOSION 1
#define CLEAR_TAG_LARGE_LIGHT_RAYS 4
#define CLEAR_TAG_PARAMS(type) (type)
#define DEKU_FLOWER_PARAMS(type) (((type) << 7) & 0xFF80)
#define DEKU_FLOWER_TYPE_PINK 0
#define DEKU_FLOWER_TYPE_PINK_WITH_INITIAL_BOUNCE 1
#define DOOR_GET_TRANSITION_ID(thisx) ((u16)(thisx)->params >> 10)
#define ENSW_GETS_3(params) ((params & 3) & 0xFF)
#define ENSW_GETS_3FC(params) ((params & 0xFC) >> 2) // mm reads 8 bits, MM3D 6
#define EN_S_GORO_GET_MAIN_TYPE(actor) ((actor)->params & 0xF)
#define OBJOSHIHIKI_GET_F(thisx) ((thisx)->params & 0xF)
#define OBJ_TSUBO_P001F(thisx) ((thisx)->params & 0x1F)
#define SPIDER_HOUSE_TOKENS_REQUIRED 30
#define STRAY_FAIRY_PARAMS(flag, nonDungeonArea, type) \
    ((((flag) & 0x7F) << 9) | (((nonDungeonArea) & 7) << 6) | ((type) & 0xF))
// mm's z_en_elf.h, with the type's & 0xF that mm's comments out.
#define FAIRY_PARAMS(type, boolParam, collectibleFlag) \
    (((type) & 0xF) | (((boolParam) & 0x1) << 8) | ((((collectibleFlag) & 0x7F) << 9) & 0xFE00))

typedef struct ActorContext {
    /* 0x000 */ uint8_t freezeFlashTimer; // mm's actorCtx.freezeFlashTimer (Enemy_StartFinishingBlow)
    /* 0x001 */ char unk_001[0x1];
    /* 0x002 */ uint8_t unk2;       // mm's actorCtx.unk2 (EnDinofos_Dodge)
    /* 0x003 */ uint8_t lensActive; // the Lens of Truth is on
    /* 0x004 */ s8 lensMaskSize;    // mm's actorCtx.lensMaskSize; LENS_MASK_ACTIVE_SIZE when the mask is drawn
    /* 0x005 */ uint8_t flags;      // ACTORCTX_FLAG_*
    /* 0x006 */ char unk_006[0x8];
    /* 0x00E */ u8 totalLoadedActors; // mm's actorCtx.totalLoadedActors
    /* 0x00F */ char unk_00F[0x1];
    /* 0x010 */ ActorListEntry actorLists[ACTORCAT_COUNT];
    /* 0x0A0 */ char unk_0A0[0x80];
    /* 0x120 */ char attention[0x38];  // mm's actorCtx.attention (Target_Draw)
    /* 0x158 */ Actor* tatlHoverActor; // mm's actorCtx.attention.tatlHoverActor
    /* 0x15C */ Actor* reticleActor;   // mm's actorCtx.attention.reticleActor
    /* 0x160 */ char unk_160[0xB];
    /* 0x16B */ u8 reticleSpinCounter; // mm's actorCtx.attention.reticleSpinCounter
    /* 0x16C */ char unk_16C[0xD8];
    /* 0x244 */ ActorContextSceneFlags sceneFlags;
    /* 0x270 */ char unk_270[0x14];
    /* 0x284 */ PlayerImpact playerImpact;
    /* 0x298 */ char unk_298[0x4];
    /* 0x29C */ ActorSharedMemoryEntry actorSharedMemory[8]; // Actor_FindSharedMemoryEntry
} ActorContext;                                              // size = 0x2DC

#endif

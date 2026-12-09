// Actor helpers shared by many actors (z_sub_s.cpp): following a path.
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64subs.h. MM3D's SubS_ActorPathing_*
// functions compile to the same bytes over this layout, which confirms each field they use.
#ifndef MM3D_Z3DSUBS_H
#define MM3D_Z3DSUBS_H

#include "z3Dmath.h"

struct Actor;
struct PlayState;
struct ActorPathing;

// A scene's path; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64path.h. SubS_CopyPointFromPathList
// steps through a list of them 8 bytes at a time and reads points at +4.
#define ADDITIONAL_PATH_INDEX_NONE 0xFF // Path.additionalPathIndex: no next path
#define PATH_INDEX_NONE -1              // an actor's path index: no path
#define SUBS_TIME_PATHING_ORDER 3       // mm's: the order of SubS_TimePathing's spline

typedef struct Path {
    /* 0x0 */ u8 count;
    /* 0x1 */ u8 additionalPathIndex;
    /* 0x2 */ s16 customValue;
    /* 0x4 */ Vec3s* points;
} Path; // size = 0x8

// How an actor offers a talk exchange (SubS_SetOfferMode).
typedef enum SubSOfferMode {
    /* 0 */ SUBS_OFFER_MODE_NONE,
    /* 1 */ SUBS_OFFER_MODE_GET_ITEM,
    /* 2 */ SUBS_OFFER_MODE_NEARBY,
    /* 3 */ SUBS_OFFER_MODE_ONSCREEN,
    /* 4 */ SUBS_OFFER_MODE_AUTO,
    /* 5 */ SUBS_OFFER_MODE_AUTO_TARGETED,
    /* 6 */ SUBS_OFFER_MODE_AUTO_NEARBY_ONSCREEN
} SubSOfferMode;

#define SUBS_OFFER_MODE_MASK                                                                               \
    (SUBS_OFFER_MODE_GET_ITEM | SUBS_OFFER_MODE_NEARBY | SUBS_OFFER_MODE_ONSCREEN | SUBS_OFFER_MODE_AUTO | \
     SUBS_OFFER_MODE_AUTO_TARGETED | SUBS_OFFER_MODE_AUTO_NEARBY_ONSCREEN)

// How SubS_StartCutscene starts a cutscene.
typedef enum SubSCutsceneType {
    /* 0 */ SUBS_CUTSCENE_WITH_PLAYER,
    /* 1 */ SUBS_CUTSCENE_NORMAL,
    /* 2 */ SUBS_CUTSCENE_WITH_PLAYER_SET_FLAG
} SubSCutsceneType;

#define ACTOR_PATHING_RETURN_TO_START (1 << 0)
#define ACTOR_PATHING_SWITCH_DIRECTION (1 << 1)
#define ACTOR_PATHING_MOVE_BACKWARDS (1 << 3)
#define ACTOR_PATHING_REACHED_POINT_PERMANENT (1 << 4)
#define ACTOR_PATHING_REACHED_END_PERMANENT (1 << 5)
#define ACTOR_PATHING_REACHED_POINT_TEMPORARY (1 << 6)
#define ACTOR_PATHING_REACHED_END_TEMPORARY (1 << 7)
#define ACTOR_PATHING_REACHED_POINT (ACTOR_PATHING_REACHED_POINT_PERMANENT | ACTOR_PATHING_REACHED_POINT_TEMPORARY)
#define ACTOR_PATHING_REACHED_END (ACTOR_PATHING_REACHED_END_PERMANENT | ACTOR_PATHING_REACHED_END_TEMPORARY)
#define ACTOR_PATHING_REACHED_TEMPORARY (ACTOR_PATHING_REACHED_POINT_TEMPORARY | ACTOR_PATHING_REACHED_END_TEMPORARY)

// How far and how fast SubS_TrackPoint turns a head or torso; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64subs.h.
typedef struct TrackOptions {
    /* 0x0 */ u16 rotMax;     // binary angles
    /* 0x2 */ u16 slowness;   // larger for slower rotation, cannot be 0
    /* 0x4 */ u16 rotStepMin; // degrees
    /* 0x6 */ u16 rotStepMax; // degrees
} TrackOptions;               // size = 0x8

typedef struct TrackOptionsSet {
    /* 0x00 */ TrackOptions headRotX;
    /* 0x08 */ TrackOptions headRotY;
    /* 0x10 */ TrackOptions torsoRotX;
    /* 0x18 */ TrackOptions torsoRotY;
} TrackOptionsSet; // size = 0x20

// SubS_FindActorCustom's check of a found actor; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64subs.h.
typedef s32 (*VerifyFindActorFunc)(struct PlayState* play, struct Actor* actor, struct Actor* otherActor,
                                   void* verifyData);

typedef void (*ActorPathingComputeFunc)(struct PlayState*, struct ActorPathing*);
typedef s32 (*ActorPathingUpdateFunc)(struct PlayState*, struct ActorPathing*);

typedef struct ActorPathing {
    /* 0x00 */ struct Path* setupPathList;
    /* 0x04 */ s32 pathIndex;
    /* 0x08 */ Vec3s* points;
    /* 0x0C */ s32 count;
    /* 0x10 */ s32 curPointIndex;
    /* 0x14 */ s32 begPointIndex;
    /* 0x18 */ s32 endPointIndex;
    /* 0x1C */ u8 flags;
    /* 0x1D */ u8 prevFlags;
    /* 0x20 */ Vec3f curPoint;
    /* 0x2C */ Vec3f pointOffset;
    /* 0x38 */ Vec3f prevPoint;
    /* 0x44 */ Vec3f* worldPos;
    /* 0x48 */ struct Actor* actor;
    /* 0x4C */ f32 distSqToCurPointXZ;
    /* 0x50 */ f32 distSqToCurPoint;
    /* 0x54 */ Vec3s rotToCurPoint;
    /* 0x5C */ ActorPathingComputeFunc computePointInfoFunc;
    /* 0x60 */ ActorPathingUpdateFunc updateActorInfoFunc; // true: set the next point; false: move forward
    /* 0x64 */ ActorPathingUpdateFunc moveFunc;            // true: compute and update again
    /* 0x68 */ ActorPathingUpdateFunc setNextPointFunc;    // true: compute and update again
} ActorPathing;                                            // size = 0x6C

#endif

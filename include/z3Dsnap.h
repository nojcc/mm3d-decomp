// The Pictograph Box's checks of what a picture shows (z_snap.cpp).
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64snap.h.
#ifndef MM3D_Z3DSNAP_H
#define MM3D_Z3DSNAP_H

#include "z3Dactor.h"
#include "z3Dmath.h"

struct PlayState;

typedef enum PictoValidFlag {
    // Used externally, set and read by actors
    /* 0x00 */ PICTO_VALID_0,
    /* 0x01 */ PICTO_VALID_IN_SWAMP,
    /* 0x02 */ PICTO_VALID_MONKEY,
    /* 0x03 */ PICTO_VALID_BIG_OCTO,
    /* 0x04 */ PICTO_VALID_LULU_HEAD,
    /* 0x05 */ PICTO_VALID_LULU_RIGHT_ARM,
    /* 0x06 */ PICTO_VALID_LULU_LEFT_ARM, // Need all three of these to qualify as a good picture
    /* 0x07 */ PICTO_VALID_SCARECROW,
    /* 0x08 */ PICTO_VALID_TINGLE,
    /* 0x09 */ PICTO_VALID_PIRATE_GOOD,
    /* 0x0A */ PICTO_VALID_DEKU_KING,
    /* 0x0B */ PICTO_VALID_PIRATE_TOO_FAR, // overlaps with PICTO_VALID_PIRATE_GOOD, but that is checked first

    // Used internally, test for failures of position, angle etc.
    /* 0x3B */ PICTO_VALID_BEHIND_COLLISION = 0x3B,
    /* 0x3C */ PICTO_VALID_BEHIND_BG,
    /* 0x3D */ PICTO_VALID_NOT_IN_VIEW,
    /* 0x3E */ PICTO_VALID_BAD_ANGLE,
    /* 0x3F */ PICTO_VALID_BAD_DISTANCE
} PictoValidFlag;

// How an actor came to be in the picture (Snap_RecordPictographedActors).
#define PICTO_SEEN_IN_SCENE 1
#define PICTO_SEEN_ANYWHERE 2

// What an actor that can be pictographed starts with.
typedef struct PictoActor {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s32 (*validationFunc)(struct PlayState* play, struct Actor* actor);
} PictoActor;

#ifdef __cplusplus
extern "C" {
#endif

s32 Snap_RecordPictographedActors(struct PlayState* play); // 0x1AD7EC

u32 Snap_CheckFlag(s32 flag); // 0x549B54

s32 Snap_ValidatePictograph(struct PlayState* play, struct Actor* actor, s32 flag, Vec3f* pos, Vec3s* rot,
                            f32 distanceMin, f32 distanceMax, s16 angleRange); // 0x545608

#ifdef __cplusplus
}
#endif

#endif

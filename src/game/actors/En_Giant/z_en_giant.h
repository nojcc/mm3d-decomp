// The Four Giants. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Giant/z_en_giant.h,
// as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GIANT_H
#define MM3D_Z_EN_GIANT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GIANT_TYPE(thisx) ((thisx)->params & 0xF)

typedef enum {
    /*  0 */ GIANT_TYPE_MOUNTAIN_TERMINA_FIELD,
    /*  1 */ GIANT_TYPE_CANYON_TERMINA_FIELD,
    /*  2 */ GIANT_TYPE_SWAMP_TERMINA_FIELD,
    /*  3 */ GIANT_TYPE_OCEAN_TERMINA_FIELD,
    /*  4 */ GIANT_TYPE_MOUNTAIN_CLOCK_TOWER_SUCCESS,
    /*  5 */ GIANT_TYPE_CANYON_CLOCK_TOWER_SUCCESS,
    /*  6 */ GIANT_TYPE_SWAMP_CLOCK_TOWER_SUCCESS,
    /*  7 */ GIANT_TYPE_OCEAN_CLOCK_TOWER_SUCCESS,
    /*  8 */ GIANT_TYPE_MOUNTAIN_GIANTS_CHAMBER_AND_ENDING,
    /*  9 */ GIANT_TYPE_CANYON_GIANTS_CHAMBER_AND_ENDING,
    /* 10 */ GIANT_TYPE_SWAMP_GIANTS_CHAMBER_AND_ENDING,
    /* 11 */ GIANT_TYPE_OCEAN_GIANTS_CHAMBER_AND_ENDING,
    /* 12 */ GIANT_TYPE_MOUNTAIN_CLOCK_TOWER_FAILURE,
    /* 13 */ GIANT_TYPE_CANYON_CLOCK_TOWER_FAILURE,
    /* 14 */ GIANT_TYPE_SWAMP_CLOCK_TOWER_FAILURE,
    /* 15 */ GIANT_TYPE_OCEAN_CLOCK_TOWER_FAILURE
} GiantType;

// mm's animations (ovl_En_Giant/z_en_giant.c); MM3D's own, from 15 up, have no names
#define GIANT_ANIM_LOOK_UP_START 0
#define GIANT_ANIM_FALLING_OVER 2
#define GIANT_ANIM_RAISED_ARMS_START 3
#define GIANT_ANIM_RAISED_ARMS_LOOP 4
#define GIANT_ANIM_STRUGGLE_START 5
#define GIANT_ANIM_IDLE_LOOP 7
#define GIANT_ANIM_WALKING_LOOP 8
#define GIANT_ANIM_BIG_CALL_START 9
#define GIANT_ANIM_BIG_CALL_LOOP 10
#define GIANT_ANIM_BIG_CALL_END 11
#define GIANT_ANIM_SMALL_CALL_START 12
#define GIANT_ANIM_SMALL_CALL_LOOP 13
#define GIANT_ANIM_SMALL_CALL_END 14

// mm's cutscene actor cue channels of the giants
#define CS_CMD_ACTOR_CUE_453 453
#define CS_CMD_ACTOR_CUE_454 454
#define CS_CMD_ACTOR_CUE_455 455
#define CS_CMD_ACTOR_CUE_456 456

// MM3D's ids: the N64 game's + 0xFFDA56, as NA_SE_EV_KYOJIN_GROAN's
#define NA_SE_EV_KYOJIN_WALK 0x10003A4
#define NA_SE_EV_KYOJIN_VOICE_FAIL 0x10003A3
#define NA_SE_EV_KYOJIN_SIGN 0x10003D6

// mm's GiantCueId; MM3D has more
#define GIANT_CUEID_IDLE 1
#define GIANT_CUEID_WALKING 2
#define GIANT_CUEID_LOOKING_UP 3
#define GIANT_CUEID_RAISING_ARMS 4
#define GIANT_CUEID_STRUGGLING 5
#define GIANT_CUEID_FALLING_OVER 6
#define GIANT_CUEID_IDLE_FADE_IN 7
#define GIANT_CUEID_TALKING 8
#define GIANT_CUEID_DONE_TALKING 9
#define GIANT_CUEID_TEACHING_OATH_TO_ORDER 10
#define GIANT_CUEID_PLAYER_LEARNED_OATH_TO_ORDER 11
#define GIANT_CUEID_UNKNOWN_12 12
#define GIANT_CUEID_UNKNOWN_13 13
#define GIANT_CUEID_UNKNOWN_14 14
#define GIANT_CUEID_HOLDING_UP_MOON_IN_CLOCK_TOWER 15

struct EnGiant;

typedef void (*EnGiantActionFunc)(struct EnGiant*, PlayState*);

typedef struct EnGiant {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x618]; // the joint tables
    /* 0x89C */ s16 animIndex;       // GIANT_ANIM_*, or one of MM3D's own
    /* 0x89E */ u16 cueType;
    /* 0x8A0 */ u16 cueId;
    /* 0x8A2 */ s16 alpha;
    /* 0x8A4 */ u32 sfxId; // mm's is u16; -1 is none (0x26DC7C)
    /* 0x8A8 */ s16 faceIndex;
    /* 0x8AA */ s16 blinkTimer;
    /* 0x8AC */ EnGiantActionFunc actionFunc;
} EnGiant;

void EnGiant_PerformCutsceneActions(EnGiant* self, PlayState* play); // 0x58ABCC
void FUN_004c633c(EnGiant* self, s16 animIndex);                     // 0x4C633C, mm's EnGiant_ChangeAnim
void EnGiant_ChangeAnimBasedOnCueId(EnGiant* self);                  // 0x4C6118
void EnGiant_PlaySound(EnGiant* self);                               // 0x26DB00
void EnGiant_PlayAndUpdateAnimation(EnGiant* self);                  // 0x33218C
void EnGiant_Draw(Actor* thisx, PlayState* play);                    // 0x3FAAC0
void EnGiant_Update(Actor* thisx, PlayState* play);                  // 0x3FAB94
void FUN_0039a7a0(Actor* thisx, PlayState* play);                    // 0x39A7A0, mm's EnGiant_Destroy

#ifdef __cplusplus
}
#endif

#endif

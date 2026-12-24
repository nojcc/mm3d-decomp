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

#define GIANT_CUEID_FALLING_OVER 6
#define GIANT_CUEID_UNKNOWN_14 14

struct EnGiant;

typedef void (*EnGiantActionFunc)(struct EnGiant*, PlayState*);

typedef struct EnGiant {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x618]; // the rest of skelAnime, the joint tables and animIndex
    /* 0x89C */ char unk_89C[0x2];
    /* 0x89E */ u16 cueType;
    /* 0x8A0 */ u16 cueId;
    /* 0x8A2 */ s16 alpha;
    /* 0x8A4 */ u16 sfxId;
    /* 0x8A6 */ char unk_8A6[0x2];
    /* 0x8A8 */ s16 faceIndex;
    /* 0x8AA */ s16 blinkTimer;
    /* 0x8AC */ EnGiantActionFunc actionFunc;
} EnGiant;

void EnGiant_PerformCutsceneActions(EnGiant* self, PlayState* play); // 0x58ABCC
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

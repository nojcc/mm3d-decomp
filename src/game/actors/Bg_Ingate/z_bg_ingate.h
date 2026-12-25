// The Southern Swamp tour boat. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ingate/z_bg_ingate.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_INGATE_H
#define MM3D_Z_BG_INGATE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIngate;

typedef void (*BgIngateActionFunc)(struct BgIngate*, PlayState*);

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64save.h: gSaveContext.eventInf's flags, packed as
// (byte << 4) | bit. EVENTINF_25 is set only by MM3D's func_809543D4.
#define EVENTINF_25 0x25
#define EVENTINF_35 0x35
#define EVENTINF_41 0x41
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))

#define ACTOR_BG_INGATE 0x77 // mm's 0xA7
#define BGINGATE_GET_PATH_INDEX(thisx) ((thisx)->params & 0xFF)

typedef struct BgIngate {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgIngateActionFunc actionFunc;
    /* 0x210 */ u16 unk160; // mm's name, after its offset there
    /* 0x212 */ char unk_212[0x2];
    /* 0x214 */ Path* timePath;
    /* 0x218 */ s16 timePathTimeSpeed;
    /* 0x21A */ s16 unk16A; // mm's name, after its offset there
    /* 0x21C */ s16 unk16C; // mm's name, after its offset there
    /* 0x21E */ s16 csId;
    /* 0x220 */ char unk_220[0x10];
    /* 0x230 */ s32 timePathTotalTime;
    /* 0x234 */ s32 timePathWaypointTime;
    /* 0x238 */ s32 timePathWaypoint;
    /* 0x23C */ f32 timePathElapsedTime; // MM3D's is a float (stored 0.0f); mm's an s32
    /* 0x240 */ void* model;             // MM3D's
} BgIngate;

void BgIngate_Init(Actor* thisx, PlayState* play);   // 0x3C3FE8
void func_80953F14(BgIngate* self, PlayState* play); // 0x26F2A8
void func_80953EA4(BgIngate* self, PlayState* play); // 0x26F3D0
void func_80953F9C(BgIngate* self, PlayState* play); // 0x52DA50
void func_809543D4(BgIngate* self, PlayState* play); // 0x52DEA4

#ifdef __cplusplus
}
#endif

#endif

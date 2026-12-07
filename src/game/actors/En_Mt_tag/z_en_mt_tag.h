// The Goron race manager. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MT_TAG_H
#define MM3D_Z_EN_MT_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMttag;

typedef void (*EnMttagActionFunc)(struct EnMttag*, PlayState*);

typedef struct EnMttag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMttagActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x12];
    /* 0x20E */ s16 timer;
    /* 0x210 */ char unk_210[0x8];
    /* 0x218 */ s32 shouldRestartRace;
} EnMttag;

void EnMttag_RaceStart(EnMttag* self, PlayState* play);                             // 0x52E8D4
void EnMttag_HandleCantWinChoice(EnMttag* self, PlayState* play);                   // 0x52E1A8
void EnMttag_ExitRace(PlayState* play, s32 transitionType, s32 nextTransitionType); // 0x520BCC
void EnMttag_PotentiallyRestartRace(EnMttag* self, PlayState* play);                // 0x52EB28
void EnMttag_Race(EnMttag* self, PlayState* play);                                  // 0x52E2FC

// The Goron race's weekEventReg and eventInf flags; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64save.h.
#define WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE PACK_WEEKEVENTREG_FLAG(33, 0x80)
#define EVENTINF_10 0x10
#define EVENTINF_11 0x11
#define EVENTINF_12 0x12
#define EVENTINF_13 0x13
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))
#define CLEAR_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] &= (u8) ~(1 << ((flag) & 0xF)))

#ifdef __cplusplus
}
#endif

#endif

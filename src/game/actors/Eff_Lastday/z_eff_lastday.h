// The fire wall of the moon crash cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Eff_Lastday/z_eff_lastday.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EFF_LASTDAY_H
#define MM3D_Z_EFF_LASTDAY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EffLastday;

typedef void (*EffLastdayActionFunc)(struct EffLastday*, PlayState*);

typedef struct EffLastday {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model; // MM3D's
    /* 0x1FC */ s16 step;    // mm's names from here on
    /* 0x1FE */ s16 alpha;
    /* 0x200 */ s16 cueType;
    /* 0x202 */ char unk_202[0x2];
    /* 0x204 */ EffLastdayActionFunc actionFunc;
} EffLastday; // size = 0x208

// mm's EffLastDayAction (z_eff_lastday.c), the cue ids.
typedef enum EffLastDayAction {
    /* 0 */ EFFLASTDAY_ACTION_NONE,
    /* 1 */ EFFLASTDAY_ACTION_1,
    /* 2 */ EFFLASTDAY_ACTION_2,
    /* 3 */ EFFLASTDAY_ACTION_3
} EffLastDayAction;

extern const char D_00623558[]; // "end_of_days.jdb"
extern const char D_00623578[]; // "end_of_days_kijin.jdb"

void FUN_0041f83c(Actor* thisx, PlayState* play); // 0x41F83C, mm's EffLastday_Destroy

#ifdef __cplusplus
}
#endif

#endif

// The Swordsman's School's teacher. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KENDO_JS_H
#define MM3D_Z_EN_KENDO_JS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WEEKEVENTREG_RECEIVED_SWORDSMANS_SCHOOL_HEART_PIECE PACK_WEEKEVENTREG_FLAG(63, 0x20)
#define WEEKEVENTREG_PLAYING_SWORDSMAN_MINIGAME PACK_WEEKEVENTREG_FLAG(82, 0x08)
#define ENKENDOJS_GET_LOCATION(thisx) ((thisx)->params & 0xFF)
#define ENKENDOJS_IN_BACK_ROOM 1
#define ACTOR_EN_KENDO_JS 0x17F // MM3D's id for the N64 game's ACTOR_EN_KENDO_JS (0x1EF)

struct EnKendoJs;

typedef void (*EnKendoJsActionFunc)(struct EnKendoJs*, PlayState*);

typedef struct EnKendoJs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnKendoJsActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0x478];
    /* 0x758 */ Vec3s* pathPoints;
    /* 0x75C */ Vec3s headRot;
    /* 0x762 */ Vec3s torsoRot;
    /* 0x768 */ s16 expertRound;
    /* 0x76A */ s16 unk_76A;
    /* 0x76C */ s16 curTextId;
    /* 0x76E */ char unk_76E[0x2];
    /* 0x770 */ s16 numLogs;
    /* 0x772 */ s16 isSlashingLog;
    /* 0x774 */ s16 timer;
    /* 0x776 */ u8 isPlayerLockedOn;
} EnKendoJs;

void EnKendoJs_SetupMessageStateHandler(EnKendoJs* self, PlayState* play);      // 0x4B9468
void EnKendoJs_HandleMessageState(EnKendoJs* self, PlayState* play);            // 0x3FDA84
void EnKendoJs_SpawnLog(EnKendoJs* self, PlayState* play, s32 position);        // 0x49E9A8
void EnKendoJs_MovePlayerToStartNoviceCourse(EnKendoJs* self, PlayState* play); // 0x50DD60
void EnKendoJs_ExpertCourse(EnKendoJs* self, PlayState* play);                  // 0x49E778
void EnKendoJs_MovePlayerToStartExpertCourse(EnKendoJs* self, PlayState* play); // 0x4E3100
void EnKendoJs_Update(EnKendoJs* self, PlayState* play);                        // 0x47F5F4
void EnKendoJs_AwaitFinalMessage(EnKendoJs* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif

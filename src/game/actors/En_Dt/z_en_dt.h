// Mayor Dotour. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dt/z_en_dt.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DT_H
#define MM3D_Z_EN_DT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDt;

typedef void (*EnDtActionFunc)(struct EnDt*, PlayState*);

#define EN_DT_CUTSCENE_COUNT 11

#define WEEKEVENTREG_RECEIVED_MAYOR_HEART_PIECE PACK_WEEKEVENTREG_FLAG(60, 0x10)
// MM3D's Bombers' Notebook ids: mm's event and person of these names, and an event of MM3D's own that
// EnDt_TriggerMeetingNotebookEvent queues between them.
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_MAYOR_HP 0x30
#define BOMBERS_NOTEBOOK_EVENT_42 0x42
#define BOMBERS_NOTEBOOK_PERSON_MAYOR_DOTOUR 7

typedef enum {
    /* 0 */ EN_DT_NPC_STATE_DEFAULT,
    /* 1 */ EN_DT_NPC_STATE_IDLE,
    /* 2 */ EN_DT_NPC_STATE_VIEWING_MEETING,
    /* 3 */ EN_DT_NPC_STATE_OFFERED_MEETING_REWARD,
    /* 4 */ EN_DT_NPC_STATE_WAIT_FINAL_NIGHT_TALK,
    /* 5 */ EN_DT_NPC_STATE_DONE_FINAL_NIGHT_TALK
} EnDtNpcState;

typedef enum {
    /* 0 */ EN_DT_EYE_TEXTURE_SHOCK,
    /* 1 */ EN_DT_EYE_TEXTURE_OPEN,
    /* 2 */ EN_DT_EYE_TEXTURE_CLOSED,
    /* 3 */ EN_DT_EYE_TEXTURE_LOOK_DOWN,
    /* 4 */ EN_DT_EYE_TEXTURE_SQUINT
} EnDtEyeTexture;

typedef struct EnDt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x7A0]; // MM3D's skeleton; mm's jointTable and morphTable
    /* 0xA24 */ EnDtActionFunc actionFunc;
    /* 0xA28 */ s32 showedCouplesMask; // mm's names, 0x7E8 after their offsets there; likewise below
    /* 0xA2C */ s16 timer;
    /* 0xA2E */ s16 animIndex;
    /* 0xA30 */ s16 disableBlinking;
    /* 0xA32 */ s16 blinkTimer;
    /* 0xA34 */ s16 eyeTexIndex;
    /* 0xA38 */ f32 animEndFrame;
    /* 0xA3C */ s16 state;
    /* 0xA3E */ s16 textIdIndex;
    /* 0xA40 */ s16 csIds[EN_DT_CUTSCENE_COUNT];
    /* 0xA56 */ s16 csIdIndex;
    /* 0xA58 */ s16 cutsceneState;
    /* 0xA5C */ Actor* npcEnMuto;
    /* 0xA60 */ Actor* npcEnBaisen;
    /* 0xA64 */ Actor* targetActor;
    /* 0xA68 */ s32 appearancePhase;
    /* 0xA6C */ Vec3s headRotValue;
    /* 0xA72 */ Vec3s headRotTarget;
    /* 0xA78 */ s32 meetingFinished;
    /* 0xA7C */ ColliderCylinder collider;
} EnDt; // size = 0xAD4

void EnDt_UpdateMeetingCutscene(EnDt* self, PlayState* play);       // 0x5677D0
void EnDt_SetupCutsceneNpcs(EnDt* self, PlayState* play);           // 0x37B104
void EnDt_SetupRegularState(EnDt* self, PlayState* play);           // 0x30B3DC
void FUN_0056b25c(EnDt* self, PlayState* play);                     // 0x56B25C: where mm has EnDt_OfferRegularTalk
void EnDt_UpdateAppearance(EnDt* self);                             // 0x46C3F8
void EnDt_FinishMeetingCutscene(EnDt* self, PlayState* play);       // 0x2C6368
void EnDt_TriggerMeetingRewardEvent(EnDt* self, PlayState* play);   // 0x2C4310
void EnDt_TriggerMeetingNotebookEvent(EnDt* self, PlayState* play); // 0x443B7C
void FUN_00442cb0(EnDt* self, PlayState* play);                     // 0x442CB0
void FUN_004d1c88(EnDt* self, PlayState* play);                     // 0x4D1C88

static inline void EnDt_UpdateHeadRotate(EnDt* self) {
    s32 yaw = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

    self->headRotTarget.y = 0;
    if (yaw < 0x4E20) {
        self->headRotTarget.y = BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y);

        if (self->headRotTarget.y > 0x2710) {
            self->headRotTarget.y = 0x2710;
        } else if (self->headRotTarget.y < -0x2710) {
            self->headRotTarget.y = -0x2710;
        }
    }
}

#ifdef __cplusplus
}
#endif

#endif

// Judo and Marilla, the Rosa sisters. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rz/z_en_rz.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RZ_H
#define MM3D_Z_EN_RZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRz;

typedef void (*EnRzActionFunc)(struct EnRz*, PlayState*);

typedef struct EnRz {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x758];
    /* 0x9DC */ ColliderCylinder collider;
    /* 0xA34 */ struct EnRz* sister;
    /* 0xA38 */ s16 eyeIndex;
    /* 0xA3A */ s16 blinkTimer;
    /* 0xA3C */ Vec3f shadowPos;
    /* 0xA48 */ u16 stateFlags;
    /* 0xA4A */ s16 animIndex;
    /* 0xA4C */ s16 timer;
    /* 0xA4E */ u16 cueType;
    /* 0xA50 */ u16 cueId;
    /* 0xA52 */ char unk_A52[0x2];
    /* 0xA54 */ s16 csIdList[2];
    /* 0xA58 */ EnRzActionFunc actionFunc;
} EnRz;

#define EN_RZ_GET_SISTER(thisx) ((thisx)->params & 0x8000)
#define EN_RZ_JUDO 0 // in red

#define EN_RZ_ANIM_THINKING 0
#define EN_RZ_ANIM_STANDING 1
#define EN_RZ_ANIM_WALKING 2
#define EN_RZ_ANIM_APPLAUDING 4
#define EN_RZ_ANIM_ON_KNEES 5
#define EN_RZ_ANIM_DANCE 6
#define EN_RZ_ANIM_LINK_NORMAL_WAIT_FREE 9
#define EN_RZ_ANIM_LINK_DANCE 10

#define BOMBERS_NOTEBOOK_EVENT_MET_ROSA_SISTERS 12
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_ROSA_SISTERS_HP 49 // MM3D's (mm's 0x27)
#define BOMBERS_NOTEBOOK_EVENT_4F 0x4F                     // MM3D's only, queued when the heart piece was had
#define WEEKEVENTREG_77_04 PACK_WEEKEVENTREG_FLAG(77, 0x04)
#define WEEKEVENTREG_RECEIVED_ROSA_SISTERS_HEART_PIECE PACK_WEEKEVENTREG_FLAG(75, 0x80)
#define NA_BGM_ROSA_SISTERS 0x100002A // MM3D's id, with the flag folded in

#define NA_SE_EV_CLAPPING_2P 0x10003EE // SFX_FLAG folded in

void EnRz_ChangeAnim(PlayState* play, EnRz* self, s16 animIndex, s32 animMode, f32 morphFrames); // 0x419424
s32 func_80BFBE70(EnRz* self, PlayState* play);                                                  // 0x54A280
s32 EnRz_CanTalk(EnRz* self, PlayState* play);                                                   // 0x2D44D0
void func_80BFC078(EnRz* self, PlayState* play);                                                 // 0x33FF30
void func_80BFC19C(EnRz* self, PlayState* play);                                                 // 0x30E478
void func_80BFC214(EnRz* self, PlayState* play);                                                 // 0x381D1C
void func_80BFC2F4(EnRz* self, PlayState* play);                                                 // 0x4159B4
void func_80BFC36C(EnRz* self, PlayState* play);                                                 // 0x33FCA4
void func_80BFC3F8(EnRz* self, PlayState* play);                                                 // 0x258DFC
void func_80BFC608(EnRz* self, PlayState* play);                                                 // 0x385328
void func_80BFC674(EnRz* self, PlayState* play);                                                 // 0x287F94
void func_80BFC728(EnRz* self, PlayState* play);                                                 // 0x3843F4
void func_80BFC7E0(EnRz* self, PlayState* play);                                                 // 0x285704
void EnRz_Walk(EnRz* self, PlayState* play);                                                     // 0x58E1D4

static inline s32 EnRz_UpdateSkelAnime(EnRz* self, PlayState* play) {
    if (self->animIndex < EN_RZ_ANIM_LINK_NORMAL_WAIT_FREE) {
        return SkelAnime_Update(&self->skelAnime);
    } else {
        return PlayerAnimation_Update(play, &self->skelAnime);
    }
}

static inline s32 func_80BFBFAC(EnRz* self, PlayState* play) {
    if (self->actor.csId == CS_ID_NONE) {
        Message_StartTextbox(play, 0x2925, &self->actor);
        self->actionFunc = func_80BFC078;
    } else if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->actor.csId, 1);
        return false;
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        return true;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
    return false;
}

#ifdef __cplusplus
}
#endif

#endif

// Toto, the Gorman troupe's manager. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Toto/z_en_toto.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TOTO_H
#define MM3D_Z_EN_TOTO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTotoSpeakData {
    /* 0x0 */ u8 talkActionIndex;
    /* 0x1 */ u8 arg; // Used for various functions, including as a timer
    /* 0x2 */ u16 textId;
} EnTotoSpeakData; // size = 0x4

typedef struct EnTotoSpotlight {
    /* 0x0 */ u16 promptTextId;
    /* 0x2 */ u16 wrongLightTextId;
    /* 0x4 */ u16 rightLightTextId;
    /* 0x6 */ Vec3s pos;
} EnTotoSpotlight; // size = 0xC

struct EnToto;

typedef s32 (*EnTotoTalkFunc)(struct EnToto*, PlayState*);

#define ENTOTO_HELPED_GORMAN \
    (CHECK_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_1) || CHECK_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_2))

#define ENTOTO_GET_ZORA_SPOKEN_FLAG(thisx) ((thisx)->params & 0x7F)
#define ENTOTO_GET_OTHER_SPOKEN_FLAG(thisx) (((thisx)->params >> 7) & 0x7F)
#define ENTOTO_ANIM_TALK_SITTING ((struct AnimationHeader*)5) // mm's gTotoTalkSittingAnim, by index
#define ENTOTO_TALK_NEXT_MESSAGE 4
#define ENTOTO_TALK_MOVE_PLAYER_TO_STAGE 6
#define ENTOTO_SPEAKDATA_SOUND_CHECK_REPLAY 0
#define ENTOTO_SPEAKDATA_WIND_FISH_PROMPT 13
#define BOMBERS_NOTEBOOK_EVENT_MET_TOTO 9

typedef struct EnToto {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x6EC];
    /* 0x970 */ s16 faceChangeFace; // mm's faceChange.face
    /* 0x972 */ char unk_972[0x5B];
    /* 0x9CD */ u8 timer;
    /* 0x9CE */ s8 csId;
    /* 0x9CF */ char unk_9CF[0x3];
    /* 0x9D2 */ u8 shouldCancelSoundCheck;
    /* 0x9D3 */ char unk_9D3[0x1];
    /* 0x9D4 */ EnTotoSpeakData* speakData;
    /* 0x9D8 */ PlayerOverrideInputEntry overrideInputEntry;
    /* 0x9E0 */ Actor* spotlights;
} EnToto;

extern EnTotoSpeakData sSoundCheckSpeakData[];
extern EnTotoSpotlight sSpotlightList[4];
extern u16 sOcarinaActionWindFishPrompts[];
extern EnTotoTalkFunc sTalkStateSetupFuncs[];

#ifdef __cplusplus
}
#endif

#endif

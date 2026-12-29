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
typedef void (*EnTotoActionFunc)(struct EnToto*, PlayState*);

#define WIND_FISH_PLAYED_HUMAN (1 << 0)
#define WIND_FISH_PLAYED_DEKU (1 << 1)
#define WIND_FISH_PLAYED_ZORA (1 << 2)
#define WIND_FISH_PLAYED_GORON (1 << 3)
#define WIND_FISH_PLAYED_ALL \
    (WIND_FISH_PLAYED_HUMAN | WIND_FISH_PLAYED_DEKU | WIND_FISH_PLAYED_ZORA | WIND_FISH_PLAYED_GORON)

#define ENTOTO_HELPED_GORMAN \
    (CHECK_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_1) || CHECK_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_2))

#define ENTOTO_GET_ZORA_SPOKEN_FLAG(thisx) ((thisx)->params & 0x7F)
#define ENTOTO_GET_DEKU_SPOKEN_FLAG(thisx) ((thisx)->home.rot.x)
#define ENTOTO_GET_OTHER_SPOKEN_FLAG(thisx) (((thisx)->params >> 7) & 0x7F)
#define ENTOTO_ANIM_TALK_SITTING ((struct AnimationHeader*)5)   // mm's gTotoTalkSittingAnim, by index
#define ENTOTO_ANIM_WAVE_HELLO ((struct AnimationHeader*)0)     // mm's gTotoWaveHelloAnim, by index
#define ENTOTO_ANIM_TALK_STANDING ((struct AnimationHeader*)8)  // mm's gTotoTalkStandingAnim, by index
#define ENTOTO_ANIM_IDLE_STANDING ((struct AnimationHeader*)11) // mm's gTotoIdleStandingAnim, by index
#define ENTOTO_ANIM_IDLE_SITTING ((struct AnimationHeader*)7)   // mm's gTotoIdleSittingAnim, by index
#define ENTOTO_TALK_NEXT_MESSAGE 4
#define ENTOTO_TALK_MOVE_PLAYER_TO_STAGE 6
#define ENTOTO_SPEAKDATA_SOUND_CHECK_REPLAY 0
#define ENTOTO_SPEAKDATA_WIND_FISH_PROMPT 13
#define BOMBERS_NOTEBOOK_EVENT_MET_TOTO 9
#define BOMBERS_NOTEBOOK_EVENT_MET_GORMAN 10
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_CIRCUS_LEADERS_MASK 58
// MM3D's: EnToto_SoundCheck queues it after BOMBERS_NOTEBOOK_EVENT_RECEIVED_CIRCUS_LEADERS_MASK; mm has no such call.
#define BOMBERS_NOTEBOOK_EVENT_52 82

typedef struct EnToto {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x6E8];
    /* 0x970 */ FaceChange faceChange;
    /* 0x974 */ char unk_974[0x58];
    /* 0x9CC */ u8 actionFuncIndex;
    /* 0x9CD */ u8 timer;
    /* 0x9CE */ s8 csId;
    /* 0x9CF */ u8 windFishFormsPlayed;
    /* 0x9D0 */ u8 animIndex;
    /* 0x9D1 */ char unk_9D1[0x1];
    /* 0x9D2 */ u8 shouldCancelSoundCheck;
    /* 0x9D3 */ u8 shouldPlaySoundCheckCompleteCutscene;
    /* 0x9D4 */ EnTotoSpeakData* speakData;
    /* 0x9D8 */ PlayerOverrideInputEntry overrideInputEntry;
    /* 0x9E0 */ Actor* spotlights;
    /* 0x9E4 */ char unk_9E4[0x1F4];
    /* 0xBD8 */ u32 unk_BD8; // MM3D's: set with windFishFormsPlayed, in another bit order
} EnToto;

extern Vec3s sPlayerOverrideInputPosList[3]; // 0x00686434
extern EnTotoSpeakData sSoundCheckSpeakData[];
// The entries of mm's sDialogSpeakData that EnToto_Idle picks from, at the addresses it loads.
extern EnTotoSpeakData D_0068631C[]; // sound check cancel
extern EnTotoSpeakData D_00686320[]; // the Mayor's Residence, repeated, as Deku
extern EnTotoSpeakData D_0068632C[]; // sound check replay
extern EnTotoSpeakData D_00686374[]; // sound check intro, then asking for help
extern EnTotoSpeakData D_00686384[]; // the Mayor's Residence greeting, not as Deku
extern EnTotoSpeakData D_006863A4[]; // the Mayor's Residence greeting, as Deku
extern EnTotoSpotlight sSpotlightList[4];
extern u8 sSpotlightIndexToForm[4];
extern u16 sOcarinaActionWindFishPrompts[];
extern EnTotoTalkFunc sTalkStateSetupFuncs[];
extern EnTotoTalkFunc sTalkStateHandlerFuncs[];
extern EnTotoActionFunc sActionSetupFuncs[];
extern struct AnimationHeader* sTalkSittingAnimations[];

s32 EnToto_SetupTalk_InitWindFishPlayback(EnToto* self, PlayState* play); // 0x4ABA80
s32 EnToto_SetupTalk_InitSoundCheck(EnToto* self, PlayState* play);       // 0x3DD878

#ifdef __cplusplus
}
#endif

#endif

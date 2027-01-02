// Anju. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_An/z_en_an.h and z_en_an.c (the animation, eye, face and mouth enums), as far as
// the functions in this directory read it.
#ifndef MM3D_Z_EN_AN_H
#define MM3D_Z_EN_AN_H

#include "global.h"
#include "z3Dmsgevent.h"
#include "z3Dschedule.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnAnAnimation {
    /* -1 */ ENAN_ANIM_NONE = -1,
    /*  0 */ ENAN_ANIM_HOLD_HANDS,
    /*  1 */ ENAN_ANIM_IDLE,
    /*  2 */ ENAN_ANIM_IDLE_MORPH,
    /*  3 */ ENAN_ANIM_BOW,
    /*  4 */ ENAN_ANIM_BOW_MORPH,
    /*  5 */ ENAN_ANIM_SURPRISED,
    /*  6 */ ENAN_ANIM_LOOK_UP_RELIEVED,
    /*  7 */ ENAN_ANIM_WALK,
    /*  8 */ ENAN_ANIM_WALK2,
    /*  9 */ ENAN_ANIM_SIT,
    /* 10 */ ENAN_ANIM_SIT_MORPH,
    /* 23 */ ENAN_ANIM_BROOM_SWEEP = 23,
    /* 28 */ ENAN_ANIM_HUG = 28,
    /* 29 */ ENAN_ANIM_HUG_LOOP
} EnAnAnimation;

typedef enum EnAnEyes {
    /* 0 */ ENAN_EYES_OPEN,
    /* 1 */ ENAN_EYES_HALF1,
    /* 2 */ ENAN_EYES_CLOSED,
    /* 3 */ ENAN_EYES_HALF2,
    /* 4 */ ENAN_EYES_COMFORT,
    /* 5 */ ENAN_EYES_SAD,
    /* 6 */ ENAN_EYES_RELIEVED_CLOSED
} EnAnEyes;

typedef enum EnAnFace {
    /*  0 */ ENAN_FACE_0,
    /*  1 */ ENAN_FACE_1,
    /*  2 */ ENAN_FACE_2,
    /*  3 */ ENAN_FACE_3,
    /*  4 */ ENAN_FACE_4,
    /*  5 */ ENAN_FACE_5,
    /*  6 */ ENAN_FACE_6,
    /*  7 */ ENAN_FACE_7,
    /*  8 */ ENAN_FACE_8,
    /*  9 */ ENAN_FACE_9,
    /* 10 */ ENAN_FACE_10, // MM3D's: the eyes close through the hug
    /* 11 */ ENAN_FACE_MAX
} EnAnFace;

typedef enum EnAnMouth {
    /* 0 */ ENAN_MOUTH_CLOSED,
    /* 1 */ ENAN_MOUTH_HAPPY,
    /* 2 */ ENAN_MOUTH_OPEN
} EnAnMouth;

#define ENAN_STATE_ENGAGED (1 << 5)
#define ENAN_STATE_UPDATE_EYES (1 << 8)
// mm's name
#define ENAN_STATE_DRAW_TRAY (1 << 11)

#define ENAN_GET_8000(thisx) ((thisx)->params & 0x8000)

typedef enum AnjuScheduleResult {
    /*  0 */ ANJU_SCH_NONE,
    // Waiting for Kafei on the night of Day 3
    /*  1 */ ANJU_SCH_WAITING_FOR_KAFEI,
    // unused
    /*  2 */ ANJU_SCH_2,
    // Day 2, 13:45 ~ 15:25, No midnight meeting. Sit on the Laundry Pool under the rain
    /*  3 */ ANJU_SCH_LAUNDRY_POOL_SIT,
    // unused
    /*  4 */ ANJU_SCH_4,
    // unused
    /*  5 */ ANJU_SCH_5,
    // unused
    /*  6 */ ANJU_SCH_6,
    // unused
    /*  7 */ ANJU_SCH_7,
    // unused
    /*  8 */ ANJU_SCH_8,
    // unused
    /*  9 */ ANJU_SCH_9,
    // unused
    /* 10 */ ANJU_SCH_10,
    // unused
    /* 11 */ ANJU_SCH_11,
    // Day 3, Night, if not delivered the Pendant of Memories
    /* 12 */ ANJU_SCH_RANCH,
    // unused
    /* 13 */ ANJU_SCH_13,
    // Cooking lunch for Granny at 11:10 ~ 11:30 on Day 1 and Day 2 (if did had the Midnight meeting)
    /* 14 */ ANJU_SCH_COOKING,
    // unused
    /* 15 */ ANJU_SCH_15,
    // Day 1, 14:08 ~ 14:18. Receive Kafei's letter from Postman
    /* 16 */ ANJU_SCH_RECEIVE_LETTER_FROM_POSTMAN,
    // Day 1, 16:10 ~ 16:30. Attends the goron named after the player
    /* 17 */ ANJU_SCH_ATTEND_GORON,
    // Just standing on the front desk of the Inn
    /* 18 */ ANJU_SCH_RECEPTIONIST_IDLE,
    // Standing next to the Inn's front door at closing time
    /* 19 */ ANJU_SCH_WAITING_CLOSING_TIME,
    // unused
    /* 20 */ ANJU_SCH_20,
    // 12:00 ~ 12:15, Day 1 and Day 2 (if did had the Midnight meeting). Give lunch to Granny
    /* 21 */ ANJU_SCH_GIVE_LUNCH_TO_GRANNY,
    // Day 3, 06:00 ~ 11:00. Sweeping the Large Suite.
    /* 22 */ ANJU_SCH_SWEEPING,
    // Day 1, 00:00 ~ 06:00. Waiting for player at the kitchen to have the Midnight meeting.
    /* 23 */ ANJU_SCH_MIDNIGHT_MEETING,
    // Day 2, 21:30 ~ 23:00. On the staff room talking with her mom. This can be seen from the Knife Chamber
    /* 24 */ ANJU_SCH_TALKING_WITH_MOM,
    // Reunited with Kafei on the Staff room. Set manually in code instead of via script
    /* 25 */ ANJU_SCH_WITH_KAFEI,
    // Passing through to Granny's door (entering)
    /* 26 */ ANJU_SCH_DOOR_26,
    // Passing through to Granny's door (leaving)
    /* 27 */ ANJU_SCH_DOOR_27,
    // Passing through the door of the staff room (entering), after giving Granny's lunch
    /* 28 */ ANJU_SCH_DOOR_28,
    // Passing through the door of the staff room (leaving), after giving Granny's lunch
    /* 29 */ ANJU_SCH_DOOR_29,
    // Passing through the door of the staff room (entering), after closing the Inn
    /* 30 */ ANJU_SCH_DOOR_30,
    // Passing through the door of the staff room (leaving), to have the midnight meeting
    /* 31 */ ANJU_SCH_DOOR_31,
    // Passing through the door of the staff room (leaving), going to the Laundry Pool
    /* 32 */ ANJU_SCH_DOOR_32,
    // Passing through the Inn's front door (leaving) (inside the Inn), going to the Laundry Pool
    /* 33 */ ANJU_SCH_DOOR_33,
    // Passing through the Inn's front door (entering) (inside the Inn), going from the Laundry Pool
    /* 34 */ ANJU_SCH_DOOR_34,
    // Passing through the door of the staff room (entering), after going to the Laundry Pool
    /* 35 */ ANJU_SCH_DOOR_35,
    // Passing through the door of the Large Suite (leaving), after sweeping the floor
    /* 36 */ ANJU_SCH_DOOR_36,
    // Passing through the Inn's front door (leaving) (East Clock Town), going to the Laundry Pool
    /* 37 */ ANJU_SCH_DOOR_37,
    // Passing through the Inn's front door (entering) (East Clock Town), going from the Laundry Pool
    /* 38 */ ANJU_SCH_DOOR_38,
    // Passing through the door of the staff room (entering), after sweeping the floor
    /* 39 */ ANJU_SCH_DOOR_39,
    // Going from the front desk to the kitchen
    /* 40 */ ANJU_SCH_WALKING_40,
    // unused
    /* 41 */ ANJU_SCH_41,
    // Walking from the kitchen to Granny's room
    /* 42 */ ANJU_SCH_WALKING_42,
    // Inside Granny's room, walking to give her her food
    /* 43 */ ANJU_SCH_WALKING_43,
    // Inside Granny's room, walking out
    /* 44 */ ANJU_SCH_WALKING_44,
    // Left Granny's room, walking towards staff room
    /* 45 */ ANJU_SCH_WALKING_45,
    // Left staff room, walking to front desk
    /* 46 */ ANJU_SCH_WALKING_46,
    // Walking from the front desk to right next to the Inn's front door
    /* 47 */ ANJU_SCH_WALKING_47,
    // Walking from the Inn's front door after closing, to the staff room
    /* 48 */ ANJU_SCH_WALKING_48,
    // Walking from the staff room to the kitchen, to have the midnight meeting
    /* 49 */ ANJU_SCH_WALKING_49,
    // Walking from the staff room to Inn's front door, to go to the Laundry Pool
    /* 50 */ ANJU_SCH_WALKING_50,
    // Walking from the Inn's front door to the staff room, after going to the Laundry Pool
    /* 51 */ ANJU_SCH_WALKING_51,
    // Day 3, 11:00 ~ 11:25, Stopped sweeping, walking out of the room
    /* 52 */ ANJU_SCH_WALKING_52,
    // Day 3, 11:00 ~ 11:25, Walking through the hallway after sweeping
    /* 53 */ ANJU_SCH_WALKING_53,
    // Walking through East Clock Town, going to the Laundry Pool
    /* 54 */ ANJU_SCH_WALKING_54,
    // Walking through South Clock Town, East Clock Town perspective, going to the Laundry Pool
    /* 55 */ ANJU_SCH_WALKING_55,
    // Walking through Laundry Pool, entering
    /* 56 */ ANJU_SCH_WALKING_56,
    // Walking through Laundry Pool, leaving
    /* 57 */ ANJU_SCH_WALKING_57,
    // Walking through South Clock Town, East Clock Town perspective, going to the Inn from the Laundry Pool
    /* 58 */ ANJU_SCH_WALKING_58,
    // Walking through East Clock Town, going to the Inn from the Laundry Pool
    /* 59 */ ANJU_SCH_WALKING_59,
    // Walking through East Clock Town, South Clock Town perspective, going to the Laundry Pool
    /* 60 */ ANJU_SCH_WALKING_60,
    // Walking through South Clock Town, going to the Laundry Pool
    /* 61 */ ANJU_SCH_WALKING_61,
    // Walking through South Clock Town, going to the Inn from the Laundry Pool
    /* 62 */ ANJU_SCH_WALKING_62,
    // Walking through East Clock Town, South Clock Town perspective, going to the Inn from the Laundry Pool
    /* 63 */ ANJU_SCH_WALKING_63,
    /* 64 */ ANJU_SCH_MAX
} AnjuScheduleResult;

typedef struct EnAn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x4];
    /* 0x288 */ void (*actionFunc)(struct EnAn* self, PlayState* play);
    /* 0x28C */ char unk_28C[0x80];
    /* 0x30C */ u8 scheduleResult;
    /* 0x30D */ char unk_30D[0x3];
    /* 0x310 */ MsgScript* msgScript;
    /* 0x314 */ s32 msgScriptPos;
    /* 0x318 */ char unk_318[0x4];
    /* 0x31C */ Actor* lookAtActor;
    /* 0x320 */ char unk_320[0x87C];
    /* 0xB9C */ FaceAnimations faceAnims;
    /* 0xD8C */ FaceAnimations unk_D8C;
    /* 0xF7C */ u16 stateFlags;
    /* 0xF7E */ char unk_F7E[0x6];
    /* 0xF84 */ f32 animPlaySpeed;
    /* 0xF88 */ char unk_F88[0x18];
    /* 0xFA0 */ s16 timePathTimeSpeed; // mm's name
    /* 0xFA2 */ s16 unk_386;           // mm's name
    /* 0xFA4 */ s16 loseAttentionTimer;
    /* 0xFA6 */ s16 savedFaceIndex; // mm's name
    /* 0xFA8 */ s16 faceIndex;      // mm's name, an EnAnFace
    /* 0xFAA */ s16 eyeTimer;       // mm's name
    /* 0xFAC */ s16 eyeTexIndex;    // mm's name, an EnAnEyes
    /* 0xFAE */ s16 mouthTexIndex;  // mm's name
    /* 0xFB0 */ s16 unk_FB0;        // mm's msgEventState; also the step of the animations FUN_00520a2c plays
    /* 0xFB2 */ s16 unk_FB2;        // the step of the animations FUN_0029c824 plays
    /* 0xFB4 */ MsgScriptCallback msgScriptCallback;
    /* 0xFB8 */ s32 animIndex;
    /* 0xFBC */ char unk_FBC[0x8];
    /* 0xFC4 */ s32 trayTexScrollTimer1; // mm's name
    /* 0xFC8 */ s32 forceDraw;           // mm's name
    /* 0xFCC */ s32 unk_FCC;
    /* 0xFD0 */ char unk_FD0[0x4];
    /* 0xFD4 */ s32 unk_3BC; // mm's name
    /* 0xFD8 */ s32 unk_3C0; // mm's name, after its offset there
} EnAn;

extern AnimationInfoS sEnAnAnimationInfo[]; // 0x0066FA84, mm's sAnimationInfo

s32 EnAn_ChangeAnim(EnAn* self, PlayState* play, s32 animIndex);       // 0x28FA18
extern MsgScript D_0066F972[];                                         // 0x0066F972, a message script of the actor's
extern ScheduleScript D_0066F072[];                                    // 0x0066F072, mm's sScheduleScript
s32 FUN_002edc74(EnAn* self, PlayState* play, ScheduleOutput* output); // 0x2EDC74, mm's EnAn_ProcessScheduleOutput
void FUN_003715b4(EnAn* self, PlayState* play);                        // 0x3715B4, mm's EnAn_HandleSchedule
s32 EnAn_HandleSch_80B572D4(EnAn* self, PlayState* play);              // 0x52063C
void FUN_00348c10(EnAn* self, PlayState* play); // 0x348C10, mm's EnAn_FollowSchedule by its place in EnAn_Talk
void EnAn_Talk(EnAn* self, PlayState* play);    // 0x51ACCC
s32 EnAn_MsgEvent_AttendGoron(Actor* thisx, PlayState* play);              // 0x2B3774
s32 EnAn_MsgEvent_ReceiveLetterFromPostman(Actor* thisx, PlayState* play); // 0x2B3C34

// 0x3514CC, mm's EnAn_Draw
void FUN_003514cc(Actor* thisx, PlayState* play);

// 0x532568, the limb callback FUN_003514cc draws the skeleton with
void FUN_00532568(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);

#ifdef __cplusplus
}
#endif

#endif

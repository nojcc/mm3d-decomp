// A dog of the Doggy Racetrack's race. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Racedog/z_en_racedog.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RACEDOG_H
#define MM3D_Z_EN_RACEDOG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRacedog;

typedef void (*EnRacedogActionFunc)(struct EnRacedog*, PlayState*);

// MM3D's offsets.
typedef struct EnRacedog {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnRacedogActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x4EC];
    /* 0x778 */ ColliderCylinder collider;
    /* 0x7D0 */ char unk_7D0[0xC];
    /* 0x7DC */ s32 currentPoint;
    /* 0x7E0 */ char unk_7E0[0xA];
    /* 0x7EA */ s16 selectedDogIndex;
    /* 0x7EC */ char unk_7EC[0x8];
    /* 0x7F4 */ u16 raceStatus; // 3 once the dog is in
    /* 0x7F6 */ char unk_7F6[0x2];
    /* 0x7F8 */ Vec3f prevRot;
    /* 0x804 */ Vec3f curRot;
} EnRacedog;

typedef struct RaceDogInfo {
    /* 0x0 */ f32 sprintSpeedMultiplier;        // Multiplies target speed when the dog is in the last 1/4 of the race
    /* 0x4 */ f32 goodConditionSpeedMultiplier; // Multiplies target speed if the dog is in good condition
    /* 0x8 */ s16 color;                        // The dog's color, which is used as an index into sBaseSpeeds
    /* 0xA */ s16 index;                        // The dog's index within sDogInfo
    /* 0xC */ s16 pointToUseSecondBaseSpeed; // When the dog is at or after this point, use the second sBaseSpeeds value
    /* 0xE */ s16 textId;                    // Used to determine the dog's condition
} RaceDogInfo;                               // size = 0x10

extern RaceDogInfo sSelectedDogInfo; // 0x00681D54

void EnRacedog_Update(Actor* thisx, PlayState* play); // 0x45D1DC

#ifdef __cplusplus
}
#endif

#endif

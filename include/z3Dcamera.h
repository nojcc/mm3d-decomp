// The camera and the view (docs/camera.md).
#ifndef MM3D_Z3DCAMERA_H
#define MM3D_Z3DCAMERA_H

#include "types.h"
#include "z3Dmath.h"

struct PlayState;

struct CollisionPoly;

// What a camera line test hit: from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64camera.h.
typedef struct CameraCollision {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f norm;
    /* 0x18 */ struct CollisionPoly* poly;
    /* 0x1C */ char unk_1C[0x8];
    /* 0x24 */ int32_t bgId;
} CameraCollision; // size = 0x28

// A camera (docs/camera.md). Camera_Follow reads the eye back from eyeNext every update, so a turn
// of eyeNext around at is kept.
typedef struct Camera {
    /* 0x000 */ void* doorActor; // this and the next five are FUN_001ee4ec's, by mm's doorParams
    /* 0x004 */ int16_t doorCsCamIndex;
    /* 0x006 */ int16_t doorTimer1;
    /* 0x008 */ int16_t unk_008;
    /* 0x00A */ int16_t unk_00A;
    /* 0x00C */ char unk_00C[0x8];
    /* 0x014 */ int16_t yawRate; // Camera_Follow: the C-stick's turn this update, eased
    /* 0x016 */ int16_t pitchRate;
    /* 0x018 */ char unk_018[0x38];
    /* 0x050 */ Vec3f at;
    /* 0x05C */ Vec3f eye; // after collision
    /* 0x068 */ Vec3f up;
    /* 0x074 */ Vec3f eyeNext;     // before collision
    /* 0x080 */ Vec3f quakeOffset; // mm's name; FUN_0061bb2c copies it
    /* 0x08C */ char unk_08C[0x14];
    /* 0x0A0 */ struct PlayState* play;
    /* 0x0A4 */ struct Actor* focalActor; // what the camera follows, most often the player
    /* 0x0A8 */ PosRot focalActorPosRot;
    /* 0x0BC */ struct Actor* target;
    /* 0x0C0 */ PosRot targetPosRot;
    /* 0x0D4 */ char unk_0D4[0x4];
    /* 0x0D8 */ float pitchUpdateRateInv; // mm's at 0xC4
    /* 0x0DC */ char unk_0DC[0x4];
    /* 0x0E0 */ float yOffsetUpdateRate;
    /* 0x0E4 */ float xzOffsetUpdateRate;
    /* 0x0E8 */ char unk_0E8[0x8];
    /* 0x0F0 */ float dist; // from the eye to the at
    /* 0x0F4 */ char unk_0F4[0x4];
    /* 0x0F8 */ Vec3f focalActorAtOffset;
    /* 0x104 */ char unk_104[0xC];
    /* 0x110 */ float fov;
    /* 0x114 */ float atLerpStepScale;
    /* 0x118 */ float focalActorFloorHeight;
    /* 0x11C */ Vec3f floorNorm;
    /* 0x128 */ float waterYPos; // mm's name
    /* 0x12C */ char unk_12C[0x18];
    /* 0x144 */ uint16_t unk_144; // FUN_001c10f0 sets bit 2 and FUN_001c1104 clears it
    /* 0x146 */ char unk_146[0x2];
    /* 0x148 */ Vec3s inputDir;
    /* 0x14E */ Vec3s camDir;
    /* 0x154 */ int16_t status;  // CAM_STATUS_*
    /* 0x156 */ int16_t setting; // an index of sCameraSettings
    /* 0x158 */ int16_t mode;    // an index of the setting's cameraModes
    /* 0x15A */ char unk_15A[0x2];
    /* 0x15C */ int16_t bgCamIndex;    // the scene's camera data in use, or -1
    /* 0x15E */ int16_t behaviorFlags; // CAM_BEHAVIOR_*
    /* 0x160 */ int16_t stateFlags;    // CAM_STATE_*
    /* 0x162 */ int16_t childCamId;
    /* 0x164 */ int16_t unk_164; // FUN_001ee4ec's doorTimer1
    /* 0x166 */ char unk_166[0x2];
    /* 0x168 */ int16_t prevSetting;
    /* 0x16A */ int16_t unk_16A; // FUN_001ee4ec's doorCsCamIndex
    /* 0x16C */ char unk_16C[0x2];
    /* 0x16E */ int16_t roll;      // Play_SetCameraRoll's
    /* 0x170 */ int16_t viewFlags; // CAM_VIEW_*
    /* 0x172 */ int16_t animState; // the camera function's step
    /* 0x174 */ char unk_174[0x2];
    /* 0x176 */ int16_t doorTimer2;
    /* 0x178 */ int16_t camId; // its index in PlayState.cameraPtrs
    /* 0x17A */ int16_t prevBgCamDataId;
    /* 0x17C */ char unk_17C[0x1C];
} Camera; // size = 0x198

// Indices into sCameraFunctions (0x667D38), in the N64 order.
#define CAM_FUNC_SPEC9 70 // Camera_Special9 (0x470970), the room door camera

// Camera_Special9's animState when it has moved the eye to the door's far side.
#define CAM_SPEC9_ANIM_FAR_SIDE 2

// Camera_Update (0x180B68) runs sCameraFunctions[sCameraSettings[setting].cameraModes[mode].funcIdx].
typedef struct {
    /* 0x00 */ int16_t funcIdx;
    /* 0x02 */ int16_t valueCnt;
    /* 0x04 */ void* values;
} CameraMode; // size = 0x8

typedef struct {
    /* 0x00 */ uint32_t validModes; // bit n: mode n is allowed (Camera_CheckValidMode)
    /* 0x04 */ uint32_t flags;
    /* 0x08 */ CameraMode* cameraModes;
} CameraSetting; // size = 0xC

// Camera.viewFlags bits, the N64 game's names. Camera_SetViewParam clears AT, TARGET and TARGET_POS together.
#define CAM_VIEW_AT (1 << 0)
#define CAM_VIEW_EYE (1 << 1)
#define CAM_VIEW_UP (1 << 2)
#define CAM_VIEW_TARGET (1 << 3)
#define CAM_VIEW_TARGET_POS (1 << 4)
#define CAM_VIEW_FOV (1 << 5)
#define CAM_VIEW_ROLL (1 << 6)

// (s16)(degrees * (0xFFFF / 360) + 0.5). The scale is one pool constant.
#define CAM_DEG_TO_BINANG(degrees) (int16_t)((degrees) * ((float)0xFFFF / 360) + 0.5f)

// Camera.stateFlags bits, the N64 game's names.
#define CAM_STATE_CHECK_WATER (1 << 1)
#define CAM_STATE_2 (1 << 2)
#define CAM_STATE_3 (1 << 3)
#define CAM_STATE_4 (1 << 4)
#define CAM_STATE_DISABLE_MODE_CHANGE (1 << 5)
#define CAM_STATE_UNDERWATER (1 << 8)
#define CAM_STATE_10 (1 << 10) // the bg surface does not change the setting
#define CAM_STATE_12 (1 << 12)

// Camera.behaviorFlags bits and Camera_ChangeSettingFlags' flags, the N64 game's names.
#define CAM_BEHAVIOR_BGCAM_1 (1 << 2)
#define CAM_BEHAVIOR_BGCAM_2 (1 << 6)
#define CAM_BEHAVIOR_SETTING_USE_PRIORITY (1 << 0)
#define CAM_BEHAVIOR_SETTING_2 (1 << 4)
#define CAM_CHANGE_SETTING_0 (1 << 0)
#define CAM_CHANGE_SETTING_1 (1 << 1)
#define CAM_CHANGE_SETTING_2 (1 << 2)
#define CAM_CHANGE_SETTING_3 (1 << 3)

#define CAM_SET_NONE 0
#define CAM_SET_MAX 99 // MM3D's; mm's is 0x5B

// A camera data index with this bit is the scene's bg camera data, else an actor cutscene camera's.
#define CAM_DATA_IS_BG 0x1000

extern CameraSetting sCameraSettings[]; // 0x00667894

// The view the frame is drawn from (docs/camera.md "The view"), the N64 game's layout as far as
// it is known. Camera_Update ends with View_LookAt (0x1844BC) writing eye, at and up.
typedef struct View {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ float fovy; // degrees
    /* 0x1C */ float zNear;
    /* 0x20 */ float zFar;
    /* 0x24 */ float scale;
    /* 0x28 */ Vec3f eye;
    /* 0x34 */ Vec3f at;
    /* 0x40 */ Vec3f up;
    /* 0x4C */ char unk_4C[0x28];
    /* 0x74 */ Vec3f distortionOrientation;
    /* 0x80 */ Vec3f distortionScale;
    /* 0x8C */ char unk_8C[0x18];
    /* 0xA4 */ float distortionSpeed;
} View; // size = 0xA8 (at least)

#define CAMERA_COUNT 4
#define CAM_ID_MAIN 0          // the index of the main camera
#define CAM_MODE_FIRSTPERSON 6 // looking around (Camera_CheckValidMode); mm's
#define CAM_MODE_BOWARROW 0xD  // aiming an item (Camera_CheckValidMode); mm's
#define CAM_ID_SUB_FIRST 1     // the index of the first sub camera
#define CAM_ID_NONE -1         // no camera; some functions take it for the active one
#define SUB_CAM_ID_DONE 0      // a sub camera id once the cutscene is over

// A camera setting (Camera_ChangeSetting); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64camera.h,
// as far as it is used.
#define CAM_SET_DUNGEON0 0x11
#define CAM_SET_BOAT_CRUISE 0x2F // Koume's boat cruise

// Camera_SetViewParam's flags and Camera_ChangeStatus's statuses, the N64 game's names.
#define CAM_VIEW_AT (1 << 0)
#define CAM_VIEW_EYE (1 << 1)
#define CAM_VIEW_UP (1 << 2)
#define CAM_VIEW_FOV (1 << 5)
#define CAM_STATUS_WAIT 1
#define CAM_STATUS_ACTIVE 7
#define CAM_STATUS_INACTIVE 0x100

#endif

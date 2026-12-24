// Camera quakes (z_quake.cpp). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64quake.h, as far as it is
// used.
#ifndef MM3D_Z3DQUAKE_H
#define MM3D_Z3DQUAKE_H

#include "types.h"

struct Camera;
struct PlayState;

typedef enum QuakeType {
    /* 0 */ QUAKE_TYPE_NONE,
    /* 1 */ QUAKE_TYPE_1, // Periodic, sustaining, random X perturbations
    /* 2 */ QUAKE_TYPE_2, // Aperiodic, sustaining, random X perturbations
    /* 3 */ QUAKE_TYPE_3, // Periodic, decaying
    /* 4 */ QUAKE_TYPE_4, // Aperiodic, decaying, random X perturbations
    /* 5 */ QUAKE_TYPE_5, // Periodic, sustaining
    /* 6 */ QUAKE_TYPE_6
} QuakeType;

// mm's, in z_quake.c.
typedef struct DistortionRequest {
    /* 0x0 */ struct PlayState* play;
    /* 0x4 */ s32 type;
    /* 0x8 */ s16 timer;
    /* 0xA */ s16 state; // DistortionState
} DistortionRequest;     // size = 0xC

typedef enum DistortionState {
    /* 0 */ DISTORTION_INACTIVE,
    /* 1 */ DISTORTION_ACTIVE,
    /* 2 */ DISTORTION_SETUP
} DistortionState;

#ifdef __cplusplus
extern "C" {
#endif

s16 Quake_Request(struct Camera* camera, u32 type);                     // 0x20BD78
u32 Quake_SetSpeed(s16 index, s16 speed);                               // 0x20CD0C
u32 Quake_SetPerturbations(s16 index, s16 y, s16 x, s16 fov, s16 roll); // 0x20CCAC
u32 Quake_SetDuration(s16 index, s16 duration);                         // 0x20CD4C
s16 Quake_GetTimeLeft(s16 index);                                       // 0x16FB48
u32 Quake_RemoveRequest(s16 index);                                     // 0x17862C
void Quake_Init(void);                                                  // 0x1722C8

#ifdef __cplusplus
}
#endif

#endif

/* armcc 5.04 b82 matched TU. */
/* FUN_004e2234 (0x4E2234): draws its model turned to the camera. Written from the game's code. */
#include "global.h"

typedef struct Unk4E2234 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x180];
    /* 0x378 */ void** modelPtr;
} Unk4E2234;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}
extern "C" {

void FUN_004e2234(Unk4E2234* self, PlayState* play) {
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->actor.modelMtx);
    Matrix_RotateYS(&mtx, Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + 0x8000, 1);
    FUN_001fe898(*self->modelPtr, &mtx);
    FUN_0020a898(*self->modelPtr, 0);
}
}

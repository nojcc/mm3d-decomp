/* armcc 5.04 b82 matched TU. */
/* FUN_004b6880 (0x4B6880): draws its model turned to the camera, with its light. Written from the game's code. */
#include "global.h"

typedef struct Unk4B6880 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x688];
    /* 0x880 */ u8 red;
    /* 0x881 */ u8 green;
    /* 0x882 */ u8 blue;
    /* 0x883 */ u8 radius;
    /* 0x884 */ char unk_884[0xAC];
    /* 0x930 */ void* model;
    /* 0x934 */ char unk_934[0x1C];
    /* 0x950 */ u32 lightInfo[6];
} Unk4B6880;
static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, angle * (3.14159265f / 32768.0f));
}
extern "C" {

void FUN_004b6880(Actor* thisx, PlayState* play2) {
    Unk4B6880* self = (Unk4B6880*)thisx;
    PlayState* play = play2;

    Lights_PointNoGlowSetInfo((LightInfo*)self->lightInfo, thisx->world.pos.x, thisx->world.pos.y, thisx->world.pos.z,
                              self->red, self->green, self->blue, self->radius * 2, 8);
    Matrix_RotateYS(&thisx->modelMtx, Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + 0x8000, 1);
    FUN_001fe898(self->model, &thisx->modelMtx);
    FUN_0020a898(self->model, 0);
}
}

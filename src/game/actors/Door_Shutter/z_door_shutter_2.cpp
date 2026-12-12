/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Shutter/z_door_shutter.c.
 * func_808A0E28, in its own unit: z_door_shutter.cpp calls it, so defining it there would inline it into that caller.
 * func_808A0D90 is static because the game inlines it. The shutter table is 8 bytes an entry (mm's is 0xC); its last
 * two bytes are unk_0A and unk_0B. The two positions are declared result then player position: that is the order that
 * gets the game's 24-byte frame. They still sit opposite the game (player position at sp+12, result at sp+0).
 * The height add of arg2 is absent: the inlined call passes 0.0f, and the game copies the height through a core
 * register. CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Door_Shutter/z_door_shutter.h"

extern "C" {

#ifdef NON_MATCHING
// 8 words off, same length. The two Vec3f locals sit opposite the game's stack slots.
typedef struct {
    /* 0x0 */ char unk_00[6];
    /* 0x6 */ u8 unk_0A;
    /* 0x7 */ u8 unk_0B;
} ShutterInfo;

extern ShutterInfo D_808A21B0[];

static f32 func_808A0D90(PlayState* play, DoorShutter* self, f32 arg2, f32 arg3, f32 arg4) {
    Player* player = GET_PLAYER(play);
    Vec3f sp1C;
    Vec3f sp28;

    CopyF32(&sp28.x, &player->actor.world.pos.x);
    CopyF32(&sp28.y, &player->actor.world.pos.y);
    CopyF32(&sp28.z, &player->actor.world.pos.z);

    Actor_WorldToActorCoords(&self->slidingDoor.dyna.actor, &sp1C, &sp28);

    if ((arg3 < fabsf(sp1C.x)) || (arg4 < fabsf(sp1C.y))) {
        return FLT_MAX;
    }
    return sp1C.z;
}

s32 func_808A0E28(DoorShutter* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!Player_InCsMode(play)) {
        ShutterInfo* shutterInfo = &D_808A21B0[self->unk_164];
        f32 temp_f0 = func_808A0D90(play, self, 0.0f, shutterInfo->unk_0A, shutterInfo->unk_0B);

        if (fabsf(temp_f0) < 50.0f) {
            s16 temp_v0_2 = BINANG_SUB(player->actor.shape.rot.y, self->slidingDoor.dyna.actor.shape.rot.y);

            if (temp_f0 > 0.0f) {
                temp_v0_2 = 0x8000 - temp_v0_2;
            }

            if (ABS_ALT(temp_v0_2) < 0x3000) {
                return (temp_f0 >= 0.0f) ? 1.0f : -1.0f;
            }
        }
    }
    return 0;
}
#endif
}

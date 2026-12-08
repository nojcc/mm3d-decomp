/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Mure3/z_obj_mure3.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * func_8098F364 and func_8098F438 are static: MM3D inlines them. func_8098F598 is external, as in mm; MM3D has no copy,
 * because armlink removed it once ObjMure3_Init inlined it (symbols/removed.csv). The file's data is placed at its
 * addresses (symbols/data.csv).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Obj_Mure3/z_obj_mure3.h"

extern "C" {

static s16 sRupeeCounts[] = { 5, 5, 7, 0 };

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 1800, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_STOP),
};

static void func_8098F364(ObjMure3* self, PlayState* play) {
    s16 count = sRupeeCounts[OBJMURE3_PARAM_RUPEEINDEX(&self->actor)];
    s32 i;
    EnItem00** collectible;

    for (i = 0; i < count; i++) {
        collectible = &self->unk148[i];
        if ((!((self->unk164 >> i) & 1)) && (*collectible != NULL)) {
            if (((*collectible)->unk1A4 != 0) || ((*collectible)->actor.update == NULL)) {
                self->unk164 |= (1 << i);
            } else {
                Actor_Kill(&(*collectible)->actor);
            }
        }
        *collectible = NULL;
    }
}

static void func_8098F438(ObjMure3* self, PlayState* play) {
    s16 count = sRupeeCounts[OBJMURE3_PARAM_RUPEEINDEX(&self->actor)];
    s32 i;

    for (i = 0; i < count; i++) {
        EnItem00** collectible = &self->unk148[i];

        if ((*collectible != NULL) && !((self->unk164 >> i) & 1)) {
            if ((*collectible)->unk1A4 != 0) {
                Flags_SetSwitch(play, OBJMURE3_GET_SWITCH_FLAG(&self->actor));
            }
            if ((*collectible)->actor.update == NULL) {
                self->unk164 |= (1 << i);
                self->unk148[i] = NULL;
            }
        }
    }
}

void func_8098F680(ObjMure3* self, PlayState* play) {
    func_8098F438(self, play);
    if (Math3D_Dist1DSq(self->actor.projectedPos.x, self->actor.projectedPos.z) >= SQ(1450.0f)) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        func_8098F364(self, play);
        func_8098F5D0(self);
    }
}

void ObjMure3_Init(Actor* thisx, PlayState* play) {
    ObjMure3* self = (ObjMure3*)thisx;

    if (Flags_GetSwitch(play, OBJMURE3_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(&self->actor);
        return;
    }
    Actor_ProcessInitChain(&self->actor, sInitChain);
    func_8098F598(self);
}

void func_8098F598(ObjMure3* self) {
    self->actionFunc = func_8098F5AC;
}

void func_8098F040(ObjMure3* self, PlayState* play) {
    s32 i;
    Vec3f spawnPos;

    Math_Vec3f_Copy(&spawnPos, &self->actor.world.pos);
    for (i = 0; i < 5; i++, spawnPos.y += 20.0f) {
        if (!((self->unk164 >> i) & 1)) {
            self->unk148[i] = (EnItem00*)Item_DropCollectible2(play, &spawnPos, 0x10001);
            if (self->unk148[i] != NULL) {
                self->unk148[i]->actor.room = self->actor.room;
            }
        }
    }
}

void func_8098F110(ObjMure3* self, PlayState* play) {
    s32 i;
    Vec3f spawnPos;
    f32 sin = Math_SinS(self->actor.world.rot.y);
    f32 cos = Math_CosS(self->actor.world.rot.y);
    f32 dist;

    CopyF32(&spawnPos.y, &self->actor.world.pos.y);

    for (i = 0, dist = -40.0f; i < 5; i++, dist += 20.0f) {
        if (!((self->unk164 >> i) & 1)) {
            spawnPos.x = self->actor.world.pos.x + (sin * dist);
            spawnPos.z = self->actor.world.pos.z + (cos * dist);
            self->unk148[i] = (EnItem00*)Item_DropCollectible2(play, &spawnPos, 0x4000);
            if (self->unk148[i] != NULL) {
                self->unk148[i]->actor.room = self->actor.room;
            }
        }
    }
}

void func_8098F220(ObjMure3* self, PlayState* play) {
    s16 yRot;
    Vec3f spawnPos;
    s32 i;

    CopyF32(&spawnPos.y, &self->actor.world.pos.y);
    yRot = self->actor.world.rot.y;

    for (i = 0; i < 6; i++) {
        if (!((self->unk164 >> i) & 1)) {
            spawnPos.x = (Math_SinS(yRot) * 40.0f) + self->actor.world.pos.x;
            spawnPos.z = (Math_CosS(yRot) * 40.0f) + self->actor.world.pos.z;
            self->unk148[i] = (EnItem00*)Item_DropCollectible2(play, &spawnPos, 0x4000);
            if (self->unk148[i] != NULL) {
                self->unk148[i]->actor.room = self->actor.room;
            }
        }
        yRot += 0x2AAA;
    }

    if (!((self->unk164 >> 6) & 1)) {
        CopyF32(&spawnPos.x, &self->actor.world.pos.x);
        CopyF32(&spawnPos.z, &self->actor.world.pos.z);
        self->unk160 = Item_DropCollectible2(play, &spawnPos, 0x4002);
        if (self->unk160 != NULL) {
            self->unk160->room = self->actor.room;
        }
    }
}
}

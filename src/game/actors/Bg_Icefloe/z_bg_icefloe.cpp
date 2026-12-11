/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Icefloe/z_bg_icefloe.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's melt: func_80AC4CF0
 * (static: MM3D inlines it) sets the timer to 75 where mm's sets 50 (20 fps to 30 fps). The bob's sine step stays
 * M_PIf / 30. BgIcefloe_Grow's sIceBlockAccel is a function-local static (Vec3fCtor), its guard after sInitChain
 * in .data; func_80AC4C18 (static, inlined) sets the timer to params * 1.5 rounded (mm: params). BgIcefloe_Init
 * (NON_MATCHING) builds the model and collision from the object's archive (FUN_001fd6f4, FUN_0060a6f8), keeps
 * sSpawnedInstances and numberSpawned in PlayState, and func_80AC4A80 (static, inlined) sets the timer to 30 (mm: 20).
 */
#include "game/actors/Bg_Icefloe/z_bg_icefloe.h"

extern "C" {

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 0, ICHAIN_STOP),
};

static void func_80AC4CF0(BgIcefloe* self) {
    self->timer = 75;
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_ICE_MELT_LEVEL);
    self->actionFunc = func_80AC4D2C;
}

#ifdef NON_MATCHING
// 27 words off: before Actor_Kill the game clears a word at +0x254 of a pointer this actor keeps at +0x218 (if
// non-NULL), an MM3D addition whose actor type isn't known yet; the rest matches, with the timer at 57, % 3 and 1/18
// (mm: 38, % 2, 1/12) and the shrink from 38 (mm: 25).
void func_80AC4D2C(BgIcefloe* self, PlayState* play) {
    self->timer--;
    if ((self->timer >= 57) && !(self->timer % 3)) {
        Vec3f velocity;
        Vec3f position;

        velocity.y = (self->timer - 57) * (1 / 18.0f);
        velocity.x = Rand_CenteredFloat(1.5f) * velocity.y;
        velocity.z = Rand_CenteredFloat(1.5f) * velocity.y;
        velocity.y += 0.8f;
        position.x = self->dyna.actor.world.pos.x + (2.0f * velocity.x);
        position.z = self->dyna.actor.world.pos.z + (2.0f * velocity.z);
        position.y = self->dyna.actor.world.pos.y + 3.0f;
        EffectSsIceSmoke_Spawn(play, &position, &velocity, &gZeroVec3f, 200);
    }
    if (self->timer < 38) {
        self->dyna.actor.scale.x -= 0.0052f;
        self->dyna.actor.scale.z -= 0.0052f;
    }
    self->dyna.actor.scale.y -= 0.0026f;
    if (self->dyna.actor.scale.y <= 0.0f) {
        Actor_Kill(&self->dyna.actor);
    }
}
#endif

void func_80AC4C34(BgIcefloe* self, PlayState* play) {
    WaterBox* waterBox;

    self->timer--;
    if ((self->timer == 0) ||
        !BgCheck_GetWaterSurfaceNoBgId(play, &play->colCtx, self->dyna.actor.world.pos.x, self->dyna.actor.world.pos.z,
                                       &self->dyna.actor.home.pos.y, &waterBox)) {
        func_80AC4CF0(self);
    } else {
        self->dyna.actor.world.pos.y =
            (Math_SinF(self->timer * (M_PIf / 30)) * 3.0f) + (self->dyna.actor.home.pos.y + 10.0f);
    }
}

static void func_80AC4A80(BgIcefloe* self, PlayState* play) {
    self->timer = 30;
    FUN_0019048c(play->viewProjectionMtxF, &self->dyna.actor.world.pos, &self->dyna.actor.projectedPos,
                 &self->dyna.actor.projectedW);
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_ICE_STAND_APPEAR);
    self->actionFunc = BgIcefloe_Grow;
}

#ifdef NON_MATCHING
// 30 words off: armcc schedules the archive lookup differently, copies the two instances with ldrd where the game uses
// ldm, and stores the new instance through play + 0xF000 where the game loads 0xF0B4 from the pool.
void BgIcefloe_Init(Actor* thisx, PlayState* play) {
    BgIcefloe* self = (BgIcefloe*)thisx;
    ZARInfo* zarInfo;

    Actor_ProcessInitChain(&self->dyna.actor, sInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    zarInfo = Actor_GetObjectZARInfo(&self->dyna.actor, play);
    self->model = FUN_001fd6f4(FUN_001f19e8(), ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->dyna.actor.unk_17C);
    DynaPolyActor_LoadMesh(play, &self->dyna, FUN_0060a6f8(zarInfo, 0));
    if (play->sIcefloeNumberSpawned >= ARRAY_COUNT(play->sIcefloeSpawnedInstances)) {
        s32 i;

        if ((play->sIcefloeSpawnedInstances[0] != NULL) &&
            (play->sIcefloeSpawnedInstances[0]->dyna.actor.update != NULL) &&
            (play->sIcefloeSpawnedInstances[0]->actionFunc != func_80AC4D2C)) {
            func_80AC4CF0(play->sIcefloeSpawnedInstances[0]);
        }
        for (i = 0; i < ARRAY_COUNT(play->sIcefloeSpawnedInstances) - 1; i++) {
            play->sIcefloeSpawnedInstances[i] = play->sIcefloeSpawnedInstances[i + 1];
        }
        play->sIcefloeSpawnedInstances[ARRAY_COUNT(play->sIcefloeSpawnedInstances) - 1] = self;
    } else {
        play->sIcefloeSpawnedInstances[play->sIcefloeNumberSpawned] = self;
    }
    play->sIcefloeNumberSpawned++;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 10.0f;
    func_80AC4A80(self, play);
}
#endif

static void func_80AC4C18(BgIcefloe* self) {
    self->timer = self->dyna.actor.params * 3.0f / 2.0f + 0.5f;
    self->actionFunc = func_80AC4C34;
}

void BgIcefloe_Grow(BgIcefloe* self, PlayState* play) {
    static Vec3fCtor sIceBlockAccel(0.0f, -0.5f, 0.0f);
    Vec3f velocity;
    Vec3f position;

    velocity.x = Rand_CenteredFloat(6.0f);
    velocity.z = Rand_CenteredFloat(6.0f);
    velocity.y = Rand_ZeroFloat(4.0f) + 4.0f;
    self->dyna.actor.scale.x += (0.65f * 0.01f);
    self->dyna.actor.scale.z += (0.65f * 0.01f);
    self->dyna.actor.scale.y += (0.65f * 0.01f);
    position.x = self->dyna.actor.world.pos.x + (velocity.x * self->dyna.actor.scale.x * 75.0f);
    position.z = self->dyna.actor.world.pos.z + (velocity.z * self->dyna.actor.scale.z * 75.0f);
    position.y = self->dyna.actor.world.pos.y + (300.0f * self->dyna.actor.scale.y);
    EffectSsIceBlock_Spawn(play, &position, &velocity, &sIceBlockAccel, Rand_S16Offset(10, 10));
    self->timer--;
    if (self->timer == 0) {
        func_80AC4C18(self);
    }
}
}

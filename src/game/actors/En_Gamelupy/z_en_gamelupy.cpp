/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Gamelupy/z_en_gamelupy.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d; EnGamelupy_SetupIdle is static here because MM3D inlines it.
 * FUN_00426384 is mm's EnGamelupy_Destroy by the destroy slot of the actor's profile (0x676398); MM3D's also frees
 * the model (0x4263A4).
 * EnGamelupy_Init is the init slot of the same profile. MM3D's makes the rupee's model (0x4262F0), sets bit 3 of the
 * byte at actor+0x20 (0x4262FC) and shows one of the model's parts by type (0x426308 to 0x426330), where mm's Draw
 * picks a texture.
 */
#include "game/actors/En_Gamelupy/z_en_gamelupy.h"

extern "C" {

static void EnGamelupy_SetupIdle(EnGamelupy* self) {
    self->actionFunc = EnGamelupy_Idle;
}

void EnGamelupy_FindSharedMemory(EnGamelupy* self, PlayState* play) {
    s16* minigameScore = (s16*)Actor_FindSharedMemoryEntry(play, ACTOR_EN_GAMELUPY);
    if (minigameScore != NULL) {
        self->minigameScore = minigameScore;
        EnGamelupy_SetupIdle(self);
    }
}

#ifdef NON_MATCHING
// 53 words off: the game stores collectedTimer before copying the player's position and reloads it and world.pos.y
// after; armcc keeps both in registers and schedules the copies differently (mm's struct assignments are worse).
// MM3D's: the timer runs to 45 (mm's 30, but the scale still counts from 30), the angles step by 2/3 of mm's (0x29B
// for 0x3E8, and sparklesAngleStep rounded) and the sine and cosine are Math_SinU and Math_CosU.
static void EnGamelupy_SpawnSparkles(EnGamelupy* self, PlayState* play) {
    Vec3f pos;
    Vec3f accel;
    Vec3f velocity;

    CopyF32(&pos.x, &self->actor.world.pos.x);
    CopyF32(&pos.y, &self->actor.world.pos.y);
    CopyF32(&pos.z, &self->actor.world.pos.z);
    velocity.x = Math_SinS(self->sparklesAngle) * 3.0f;
    velocity.y = 5.5f;
    velocity.z = Math_CosS(self->sparklesAngle) * 3.0f;
    accel.x = -0.05f * velocity.x;
    accel.y = -0.4f;
    accel.z = -0.05f * velocity.z;
    EffectSsKirakira_SpawnDispersed(play, &pos, &velocity, &accel, &sEnGamelupyPrimColor, &sEnGamelupyEnvColor, 3000,
                                    40);
    self->sparklesAngle += (self->sparklesAngleStep > 0) ? (s32)(self->sparklesAngleStep * 2.0f / 3.0f + 0.5f)
                                                         : (s32)(self->sparklesAngleStep * 2.0f / 3.0f - 0.5f);
}

void EnGamelupy_Collected(EnGamelupy* self, PlayState* play) {
    f32 scale;
    Player* player = GET_PLAYER(play);

    if (self->collectedTimer > 45) {
        Actor_Kill(&self->actor);
    } else {
        self->collectedTimer++;
        CopyF32(&self->actor.world.pos.x, &player->actor.world.pos.x);
        CopyF32(&self->actor.world.pos.y, &player->actor.world.pos.y);
        CopyF32(&self->actor.world.pos.z, &player->actor.world.pos.z);
        self->actor.world.pos.y += 40.0f;
        scale = (30.0f - self->collectedTimer) * 0.001f;
        Actor_SetScale(&self->actor, scale);
        EnGamelupy_SpawnSparkles(self, play);
    }
    self->actor.shape.rot.y += 0x29B;
}
#endif

void FUN_00426384(Actor* thisx, PlayState* play) {
    EnGamelupy* self = (EnGamelupy*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->model);
}

#ifdef NON_MATCHING
// 6 words off: the game stores the model before it sets the bit at actor+0x20 and loads the type after it (0x4262F4 to
// 0x426308); armcc mixes the three. It matches only with the actor's own fields written through thisx, where mm has
// this->actor.
static void EnGamelupy_SetupFindSharedMemory(EnGamelupy* self) {
    self->actionFunc = EnGamelupy_FindSharedMemory;
}

void EnGamelupy_Init(Actor* thisx, PlayState* play) {
    EnGamelupy* self = (EnGamelupy*)thisx;
    Model* model;

    Actor_SetScale(thisx, 0.03f);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 10.0f);
    self->actor.shape.yOffset = 700.0f;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, thisx, &sEnGamelupyCylinderInit);
    self->actor.gravity = -0.5f;
    self->actor.shape.rot.y = Rand_Next();
    self->collectedTimer = 0;
    self->sparklesAngle = 0;
    self->sparklesAngleStep = 0x7D0;
    if (EN_GAMELUPY_GET_TYPE(thisx) == ENGAMELUPY_TYPE_BLUE) {
        self->type = ENGAMELUPY_TYPE_BLUE;
    } else {
        self->type = ENGAMELUPY_TYPE_GREEN;
    }
    EnGamelupy_SetupFindSharedMemory(self);
    model = (Model*)func_003B9C2C(thisx, play, 0x8F, 1);
    self->model = model;
    self->actor.unk_020[0] |= 8;

    switch (self->type) {
        case ENGAMELUPY_TYPE_GREEN:
            FUN_0012a3b4(model, 79);
            break;
        case ENGAMELUPY_TYPE_BLUE:
            FUN_0012a3b4(model, 80);
            break;
        case 2:
            FUN_0012a3b4(model, 81);
            break;
        case 3:
            FUN_0012a3b4(model, 66);
            break;
        case 4:
            FUN_0012a3b4(model, 83);
            break;
    }
}
#endif
}

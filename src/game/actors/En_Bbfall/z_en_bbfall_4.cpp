/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.c.
 * EnBbfall_Init, with EnBbfall_SetupWaitForPlayer inlined (a static copy here, as its own file is matched). `this` is
 * `self`. MM3D's: the skeleton is made by FUN_004e7848; the radii are copied through a core register (CopyF32); and it
 * makes the flame's models and the pieces', each with the other pieces' joints hidden. */
#include <new>
#include "game/actors/En_Bbfall/z_en_bbfall.h"
#include "source_locations.h"
#include "z_fireobj.h"

extern "C" {

#ifdef NON_MATCHING
// About 59 words off.
static ColliderJntSphElementInit sJntSphElementsInit[3] = {
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0xF7CFFFFF, 0x01, 0x08 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_HARD,
            ACELEM_ON | ACELEM_HOOKABLE,
            OCELEM_ON,
        },
        { 0, { { 0.0f, 0.0f, 0.0f }, 20.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0xF7CFFFFF, 0x01, 0x08 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_HARD,
            ACELEM_NONE,
            OCELEM_NONE,
        },
        { 0, { { 0.0f, 0.0f, 0.0f }, 20.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0xF7CFFFFF, 0x01, 0x08 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_HARD,
            ACELEM_NONE,
            OCELEM_NONE,
        },
        { 0, { { 0.0f, 0.0f, 0.0f }, 20.0f }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_HIT3,
        AT_NONE | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x1),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0xE),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(1, 0x0),
    /* Ice arrow      */ DMG_ENTRY(2, 0x3),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x1),
    /* Zora barrier   */ DMG_ENTRY(0, 0x5),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0x0),
    /* Zora punch     */ DMG_ENTRY(1, 0x0),
    /* Spin attack    */ DMG_ENTRY(1, 0x0),
    /* Sword beam     */ DMG_ENTRY(0, 0x0),
    /* Normal Roll    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0x0),
};

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, 0x24, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 10, ICHAIN_STOP),
};

static void SetupWaitForPlayer(EnBbfall* self) {
    s32 i;

    FUN_00512ba4(&self->skelAnime, 1);
    self->collider.base.atFlags &= ~AT_ON;
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->flameScaleY = 0.8f;
    self->flameScaleX = 0.8f;
    self->flameOpacity = 255;
    self->actor.colChkInfo.health = sEnBbfallColChkInfoInit.health;
    self->actor.speed = 0.0f;
    self->actor.colorFilterTimer = 0;
    self->actor.gravity = 0.0f;
    self->isBgCheckCollisionEnabled = false;
    self->actor.velocity.y = 0.0f;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actor.world.pos.y -= 90.0f;
    for (i = 0; i < 6; i++) {
        Math_Vec3f_Copy(&self->flamePos[i], &self->actor.world.pos);
        self->flamePos[i].y -= 47.0f;
    }

    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnBbfall_WaitForPlayer;
}

void EnBbfall_Init(Actor* thisx, PlayState* play) {
    EnBbfall* self = (EnBbfall*)thisx;
    s32 i;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    FUN_004e7848(&self->actor, play, &self->skelAnime, (void*)0, (struct AnimationHeader*)0, self->jointTable,
                 self->morphTable, 7);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sEnBbfallColChkInfoInit);
    Collider_InitAndSetJntSph(play, &self->collider, &self->actor, &sJntSphInit, self->colliderElements);
    ActorShape_Init(&self->actor.shape, 1500.0f, ActorShadow_DrawCircle, 35.0f);
    self->timer = 0;
    SetupWaitForPlayer(self);
    Actor_SetFocus(&self->actor, 0.0f);
    for (i = 0; i < ARRAY_COUNT(self->colliderElements); i++) {
        CopyF32(&self->collider.elements[i].dim.worldSphere.radius, &self->collider.elements[i].dim.modelSphere.radius);
    }

    self->pair = new (FUN_001df978(D_0072F7F0, sizeof(ModelPair), LOC_z_en_bbfall_cpp_378)) ModelPair();
    FUN_005efbf8(self->pair, play, NULL, 0x99, 0x41);
    self->unk_7B8 = FUN_0020b054(FUN_001f1398(), play, 0x40, 14, self->actor.id, 1);
    FUN_0050d254(&self->actor, play, ARRAY_COUNT(self->models), self->models, 0, 1);

    FUN_0021aa14((Model*)self->models[3], 2);
    FUN_0021aa14((Model*)self->models[3], 3);
    FUN_0021aa14((Model*)self->models[3], 4);
    FUN_0021aa14((Model*)self->models[0], 0);
    FUN_0021aa14((Model*)self->models[0], 1);
    FUN_0021aa14((Model*)self->models[0], 3);
    FUN_0021aa14((Model*)self->models[0], 4);
    FUN_0021aa14((Model*)self->models[2], 0);
    FUN_0021aa14((Model*)self->models[2], 1);
    FUN_0021aa14((Model*)self->models[2], 3);
    FUN_0021aa14((Model*)self->models[2], 2);
    FUN_0021aa14((Model*)self->models[1], 0);
    FUN_0021aa14((Model*)self->models[1], 1);
    FUN_0021aa14((Model*)self->models[1], 2);
    FUN_0021aa14((Model*)self->models[1], 4);
}
#endif
}

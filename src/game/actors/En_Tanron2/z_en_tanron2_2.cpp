/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tanron2/z_en_tanron2.c.
 * EnTanron2_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Tanron2/z_en_tanron2.h"
#include "z3Dregs.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: 82 pairs of models for the one with params 100, and a model at the end. 29 words off: the registers of the
// object's archive (0x40301C).
static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(1, 0xF),
    /* Deku Stick     */ DMG_ENTRY(1, 0xF),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(2, 0xF),
    /* Zora boomerang */ DMG_ENTRY(1, 0xF),
    /* Normal arrow   */ DMG_ENTRY(2, 0xF),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0xF),
    /* Goron punch    */ DMG_ENTRY(2, 0xF),
    /* Sword          */ DMG_ENTRY(2, 0xF),
    /* Goron pound    */ DMG_ENTRY(2, 0xF),
    /* Fire arrow     */ DMG_ENTRY(2, 0x2),
    /* Ice arrow      */ DMG_ENTRY(2, 0x3),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(2, 0xF),
    /* Deku spin      */ DMG_ENTRY(1, 0xF),
    /* Deku bubble    */ DMG_ENTRY(1, 0xF),
    /* Deku launch    */ DMG_ENTRY(1, 0xF),
    /* UNK_DMG_0x12   */ DMG_ENTRY(1, 0xF),
    /* Zora barrier   */ DMG_ENTRY(0, 0x0),
    /* Normal shield  */ DMG_ENTRY(0, 0xF),
    /* Light ray      */ DMG_ENTRY(0, 0xF),
    /* Thrown object  */ DMG_ENTRY(2, 0xF),
    /* Zora punch     */ DMG_ENTRY(2, 0xF),
    /* Spin attack    */ DMG_ENTRY(2, 0xF),
    /* Sword beam     */ DMG_ENTRY(0, 0x0),
    /* Normal Roll    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(2, 0x2),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0xF),
};

static ColliderCylinderInit sCylinderInit1 = {
    {
        COL_MATERIAL_HIT3,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK3,
        { 0xF7CFFFFF, 0x00, 0x04 },
        { 0xFFFFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 30, 50, -25, { 0, 0, 0 } },
};

static ColliderCylinderInit sCylinderInit2 = {
    {
        COL_MATERIAL_HIT3,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK3,
        { 0xF7CFFFFF, 0x00, 0x04 },
        { 0xF7FFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 22, 42, -21, { 0, 0, 0 } },
};

static void func_80BB69C0(EnTanron2* self) {
    self->actionFunc = func_80BB69FC;
    self->unk_160 = 0.0f;
    self->unk_15C = 0.0f;
    self->collider1.dim.radius = 25;
    self->collider1.dim.height = 46;
    self->collider1.dim.yShift = -23;
    self->unk_158 = 0;
}

static void func_80BB6F64(EnTanron2* self) {
    self->actionFunc = FUN_00253c8c;
}

void EnTanron2_Init(Actor* thisx, PlayState* play) {
    EnTanron2* self = (EnTanron2*)thisx;
    ZARInfo* zarInfo;
    void* cmb1;
    void* cmb2;
    s32 i;

    self->boss = (Boss04*)self->actor.parent;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);

    if (self->actor.params == 100) {
        self->actor.update = FUN_004eaf94;
        Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_ENEMY);

        cmb1 = ZARInfo_GetCMBByIndex(zarInfo, 1, 1);
        cmb2 = ZARInfo_GetCMBByIndex(play->objectCtx.slots[(u8)play->objectCtx.unk_1[1]].size != 0
                                         ? &play->objectCtx.slots[(u8)play->objectCtx.unk_1[1]].zarInfo
                                         : NULL,
                                     0x6A, 1);
        for (i = 0; i < 82; i++) {
            self->unk_1F8[i] = (Model*)FUN_001fd6f4(FUN_001f19e8(), cmb1, self->actor.unk_17C);
            self->unk_340[i] = (Model*)FUN_001fd6f4(FUN_001f19e8(), cmb2, self->actor.unk_17C);
        }
    } else {
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR;
        Actor_SetScale(&self->actor, 1.0f);

        self->actor.draw = NULL;
        self->actor.colChkInfo.health = 1;
        self->actor.colChkInfo.damageTable = &sDamageTable;
        self->actor.attentionRangeType = ATTENTION_RANGE_5;

        Collider_InitAndSetCylinder(play, &self->collider1, &self->actor, &sCylinderInit1);
        Collider_InitAndSetCylinder(play, &self->collider2, &self->actor, &sCylinderInit2);

        if ((KREG(64) != 0) || CHECK_EVENTINF(EVENTINF_INTRO_CS_WATCHED_WART)) {
            func_80BB69C0(self);
        } else {
            func_80BB6F64(self);
        }

        self->unk_14A = Rand_ZeroFloat(0x10000);
        self->unk_14C = Rand_ZeroFloat(800.0f) + 1400.0f;
        if (Rand_ZeroOne() < 0.5f) {
            self->unk_14C = -self->unk_14C;
        }

        Actor_UpdateBgCheckInfo(play, &self->actor, 35.0f, 60.0f, 60.0f, UPDBGCHECKINFO_FLAG_4);
        self->actor.floorHeight += 20.0f;
        self->unk_148 = Rand_ZeroFloat(32.0f);
    }

    self->unk_4AC = FUN_0020b054(FUN_001f1398(), play, 0x80, 11, self->actor.id, 1);
}
#endif
}

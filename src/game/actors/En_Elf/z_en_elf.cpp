/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_8088F5F4's
 * velocity and acceleration are built at run time on first use, and the sparkle has one color (FUN_00509054);
 * EnElf_Init makes the skeleton itself, by CMB index, keeps no Bombers' Notebook state, and restarts tatlTimer when
 * FUN_00333d20's text id changes. */
#include "game/actors/En_Elf/z_en_elf.h"

#ifdef NON_MATCHING

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 8, ICHAIN_STOP),
};

static Color_RGBAf sInnerColors[] = {
    { 255.0f, 255.0f, 230.0f, 255.0f },
    { 255.0f, 220.0f, 220.0f, 255.0f },
    { 255.0f, 235.0f, 220.0f, 255.0f },
};

static Color_RGBAf sOuterColors[] = {
    { 220.0f, 160.0f, 80.0f, 255.0f },
    { 255.0f, 50.0f, 100.0f, 255.0f },
    { 255.0f, 150.0f, 0.0f, 255.0f },
};

typedef struct FairyColorFlags {
    u8 r;
    u8 g;
    u8 b;
} FairyColorFlags;

static FairyColorFlags sColorFlags[] = {
    { 0, 0, 0 }, { 1, 0, 0 }, { 1, 2, 0 }, { 1, 0, 2 }, { 0, 1, 0 }, { 2, 1, 0 }, { 0, 1, 2 },
    { 0, 0, 1 }, { 2, 0, 1 }, { 0, 2, 1 }, { 1, 1, 0 }, { 1, 0, 1 }, { 0, 1, 1 },
};

inline void* operator new(size_t, void* ptr) {
    return ptr;
}

static inline void EnElf_InitSkelAnime(Unk63A3B8* skelAnime, PlayState* play, Actor* actor, s32 cmbIndex, s32 animation,
                                       Unk63A9A4Joint* jointTable, Unk63A9A4Joint* morphTable, s32 limbCount) {
    new (skelAnime) Unk63A3B8;
    skelAnime->vfunc_0C(play, actor, cmbIndex, animation, jointTable, morphTable, limbCount);
}

static inline void EnElf_SetupAction(EnElf* self, EnElfActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static inline f32 func_8088CD3C(s32 colorFlag) {
    switch (colorFlag) {
        case 1:
            return Rand_ZeroFloat(55.0f) + 200.0f;
        case 2:
            return Rand_ZeroFloat(255.0f);
        default:
            return 0.0f;
    }
}

#endif

extern "C" {

#ifdef NON_MATCHING
// Not matched: the game copies the two index tables through VFP registers and spills the skeleton's arguments.
// It tests fairyType before setting it, as this does: the register still holds what the caller left in it.
void EnElf_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnElf* self = (EnElf*)thisx;
    Player* player = GET_PLAYER(play);
    s32 colorConfig;
    s32 fairyType;

    Actor_ProcessInitChain(thisx, sInitChain);
    if (fairyType != FAIRY_TYPE_8) {
        const s32 cmbIndices[11] = { 26, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25 };
        const s32 limbCounts[11] = { 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6 };

        self->unk_540 = 1.0f;
        self->unk_544 = 1.0f;
        self->unk_550.x = 0;
        self->unk_550.y = 0;
        self->unk_550.z = 0;
        s32 type = FAIRY_GET_TYPE(thisx);
        EnElf_InitSkelAnime(&self->skelAnime, play, &self->actor, cmbIndices[type], 11,
                            (Unk63A9A4Joint*)self->jointTable, (Unk63A9A4Joint*)self->morphTable, limbCounts[type]);
        self->skelAnime.unk_4C = 1.0f / 3.0f;
        if (cmbIndices[type] == 26) {
            thisx->unk_020[0] |= 8;
        }
        FUN_005a9350(&self->skelAnime, 11, 0, 0.0f, FUN_0060a69c(&self->skelAnime, 11), 0.0f, 1.5f, 0.0f);
        self->skelAnime.unk_5C = 1;
        FUN_004f9854(self, play, &self->unk_528[0], &self->unk_528[8], &self->unk_528[0x10], thisx->params != 0);
    }
    ActorShape_Init(&thisx->shape, 0.0f, NULL, 15.0f);
    thisx->shape.shadowAlpha = 255;

    FUN_0032d59c(&self->lightInfoGlow, thisx->world.pos.x, thisx->world.pos.y, thisx->world.pos.z, 255, 255, 255, 0, 8);
    self->lightNodeGlow = FUN_001e77c4(play, &play->lightCtx, &self->lightInfoGlow);
    Lights_PointNoGlowSetInfo(&self->lightInfoNoGlow, thisx->world.pos.x, thisx->world.pos.y, thisx->world.pos.z, 255,
                              255, 255, 0, 8);
    self->lightNodeNoGlow = FUN_001e77c4(play, &play->lightCtx, &self->lightInfoNoGlow);

    self->fairyFlags = 0;
    self->disappearTimer = 900;
    self->unk_240 = 0.0f;
    colorConfig = 0;

    self->collectibleFlag = FAIRY_GET_COLLECTIBLE_FLAG(thisx);
    fairyType = FAIRY_GET_TYPE(thisx);
    if (FAIRY_GET_BOOL_PARAM(thisx)) {
        self->fairyFlags |= 0x400;
    }

    thisx->params = fairyType;
    switch (fairyType) {
        case FAIRY_TYPE_0:
            thisx->room = -1;
            EnElf_SetupAction(self, FUN_00285840);
            FUN_0049c7ec(self, 0);
            self->fairyFlags |= 4;
            thisx->update = FUN_0047b16c;
            self->unk_550.x = 0;
            self->unk_550.y = 0;
            self->unk_550.z = 0;
            self->elfMsg = NULL;
            self->unk_234 = NULL;
            self->unk_269 = 20;
            if ((gCommonData.save.tatlTimer >= 38700) || (gCommonData.save.tatlTimer < 4500) ||
                (FUN_00333d20(play) != D_007891D8.textId)) {
                gCommonData.save.tatlTimer = 0;
                D_007891D8.textId = FUN_00333d20(play);
            }
            break;

        case FAIRY_TYPE_1:
            colorConfig = -1;
            gCommonData.save.jinxTimer = 0;
            EnElf_SetupAction(self, FUN_002ac780);
            self->unk_254 = Math_Vec3f_DistXZ(&thisx->world.pos, &player->actor.world.pos);
            self->unk_248 = player->actor.shape.rot.y;
            self->unk_24C = -0x1000;
            self->unk_224.y = thisx->world.pos.y - player->actor.world.pos.y;
            self->unk_246 = 0;
            self->unk_250 = 0.0f;
            break;

        case FAIRY_TYPE_5:
            colorConfig = -1;
            EnElf_SetupAction(self, FUN_00343714);
            self->unk_254 = 0.0f;
            self->unk_248 = player->actor.shape.rot.y;
            self->unk_24C = 0;
            self->unk_224.y = thisx->world.pos.y - player->actor.world.pos.y;
            self->unk_246 = 0;
            self->unk_250 = 7.0f;
            break;

        case FAIRY_TYPE_7:
            self->fairyFlags |= 0x200;
            thisx->shape.shadowDraw = FUN_004c6fe4;
            self->fairyFlags |= 0x100;
            colorConfig = -1;
            self->fairyFlags |= 0x800;
            self->fairyFlags |= 0x1000;
            FUN_003337f8(self, play);
            break;

        case FAIRY_TYPE_2:
            self->fairyFlags |= 0x100;
            colorConfig = -1;
            self->fairyFlags |= 0x800;
            self->fairyFlags |= 0x2000;
            self->fairyFlags |= 0x1000;
            FUN_003337f8(self, play);
            break;

        case FAIRY_TYPE_6:
            colorConfig = -1;
            self->fairyFlags |= 0x800;
            self->fairyFlags |= 0x2000;
            self->fairyFlags |= 0x1000;
            FUN_003337f8(self, play);
            break;

        case FAIRY_TYPE_9:
            self->fairyFlags |= 0x1000;
            // fallthrough
        case FAIRY_TYPE_10:
            colorConfig = -2;
            FUN_003337f8(self, play);
            break;

        case FAIRY_TYPE_8:
            Actor_Kill(thisx);
            return;

        case FAIRY_TYPE_3:
            colorConfig = Rand_ZeroFloat(11.99f) + 1.0f;
            EnElf_SetupAction(self, FUN_002864f4);
            FUN_0049c7ec(self, 0);
            break;

        case FAIRY_TYPE_4:
            EnElf_SetupAction(self, FUN_00580ac4);
            FUN_0049c7ec(self, 6);
            self->fairyFlags |= 8;
            {
                s32 i;

                self->unk_54C = 0;
                for (i = 0; i < 8; i++) {
                    Actor* child =
                        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ELF, thisx->world.pos.x, thisx->world.pos.y - 30.0f,
                                    thisx->world.pos.z, 0, 0, 0, FAIRY_TYPE_6, 1);
                    if (child != NULL) {
                        ((EnElf*)child)->unk_548 = thisx;
                    }
                }
            }
            break;

        default:
            break;
    }

    self->unk_23C = 3.0f;
    self->innerColor = sInnerColors[0];
    if (self->fairyFlags & 0x200) {
        self->innerColor.r = 250.0f;
        self->innerColor.g = 255.0f;
        self->innerColor.b = 200.0f;
        self->innerColor.a = 255.0f;
        self->outerColor.r = 255.0f;
        self->outerColor.g = 255.0f;
        self->outerColor.b = 0.0f;
        self->outerColor.a = 255.0f;
    } else if (colorConfig > 0) {
        self->outerColor.r = func_8088CD3C(sColorFlags[colorConfig].r);
        self->outerColor.g = func_8088CD3C(sColorFlags[colorConfig].g);
        self->outerColor.b = func_8088CD3C(sColorFlags[colorConfig].b);
        self->outerColor.a = 0.0f;
    } else {
        self->innerColor = sInnerColors[-colorConfig];
        self->outerColor = sOuterColors[-colorConfig];
    }
}
#endif

void func_8088F5F4(EnElf* self, PlayState* play, s32 sparkleLife) {
    static Vec3fCtor sSparkleVelocity(0.0f, -0.05f, 0.0f);
    static Vec3fCtor sSparkleAccel(0.0f, -0.025f, 0.0f);
    Vec3f sparklePos;
    Color_RGB8 color;

    if (!(self->fairyFlags & 8)) {
        sparklePos.x = Rand_CenteredFloat(6.0f) + self->actor.world.pos.x;
        sparklePos.y = (Rand_ZeroOne() * 6.0f) + self->actor.world.pos.y;
        sparklePos.z = Rand_CenteredFloat(6.0f) + self->actor.world.pos.z;

        color.r = self->innerColor.r;
        color.g = self->innerColor.g;
        color.b = self->innerColor.b;

        FUN_00509054(play, &sparklePos, &sSparkleVelocity, &sSparkleAccel, &color, 1000, sparkleLife);
    }
}
}

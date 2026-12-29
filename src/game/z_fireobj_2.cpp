/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_fireobj.c.
 * FireObj_Init is NON_MATCHING: see the comment on it. */
#include <new>
#include "source_locations.h"
#include "z_fireobj.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the collider's dimensions are floats, and the flame's model is made last (0x2E9F78). About 32 words off: the
// game works out the three dimensions together (0x2E9F14).
static ColliderCylinderInit sFireObjCollisionInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_NONE,
        OC2_NONE,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK4,
        { 0x00000000, 0x00, 0x00 },
        { 0x00000820, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 18, 67, 0, { 0, 0, 0 } },
};

static FireObjLightParams sFireObjLightParams[] = {
    { 200, { 128, 128, 0 }, { 127, 127, 0 } },
};

static void FireObj_InitWithParams(PlayState* play, FireObj* fire, FireObjInitParams* init) {
    CopyF32(&fire->size, &init->size);
    fire->sizeInv = 1.0f / init->size;
    CopyF32(&fire->dynamicSizeStep, &init->dynamicSizeStep);
    fire->state = init->state;
    fire->sizeGrowsCos2 = init->sizeGrowsCos2;
    fire->colorsIndex = init->colorsIndex;
    fire->flags = init->flags;
    fire->xScale = 0.0f;
    fire->yScale = 0.0f;
    fire->dynamicSize = 0.0f;
    fire->timer = Rand_ZeroOne() * 20.0f;
    fire->ignitionDelay = -1;
}

static void FireObj_InitLight(PlayState* play, FireObjLight* light, u8* paramsIndex, Vec3f* pos) {
    FireObjLightParams* objectParams = &sFireObjLightParams[*paramsIndex];

    FUN_0032d59c(&light->lightInfo, pos->x, pos->y, pos->z, objectParams->color.r, objectParams->color.g,
                 objectParams->color.b, objectParams->radius, 8);
    light->light = FUN_001e77c4(play, &play->lightCtx, &light->lightInfo);
    light->lightParamsIndex = *paramsIndex;
}

void FireObj_Init(PlayState* play, FireObj* fire, FireObjInitParams* init, Actor* actor) {
    FireObj* fire2 = fire;

    FireObj_InitWithParams(play, fire, init);
    Collider_InitCylinder(play, &fire->collision);
    Collider_SetCylinder(play, &fire->collision, actor, &sFireObjCollisionInit);

    fire2->collision.dim.radius = (s16)((fire->size * 4000.0f) + 2.5f);
    fire2->collision.dim.height = (s16)(fire->size * 16000.0f);
    fire->collision.dim.yShift = (s16)(fire->size * -1728.0f);
    FireObj_InitLight(play, &fire->light, &init->lightParamsIndex, &fire->position);

    fire->unk_2C = new (FUN_001df978(D_0072F7F0, sizeof(ModelPair), LOC_z_fireobj_cpp_553)) ModelPair();
    FUN_005efbf8(fire->unk_2C, play, NULL, 0x75, 0x25);
}
#endif
}

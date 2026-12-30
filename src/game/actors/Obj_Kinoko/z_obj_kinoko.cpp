/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kinoko/z_obj_kinoko.c.
 * ObjKinoko_Init and ObjKinoko_Draw, from the profile at 0x68B470. `this` is `self`. mm draws a display list; MM3D has
 * eight spores, drawn with FUN_0021afa4 in mm's two colours (red and blue are the other way round), and an effect that
 * FUN_0020b054 makes (0x409FDC). */
#include "game/actors/Obj_Kinoko/z_obj_kinoko.h"

extern "C" {

void FUN_0021afa4(Unk21ACB4* self, PlayState* play, Vec3f* pos, MtxF* mtx, Vec3f* scale, Color_RGBAf* color,
                  Color_RGBAf* arg6, u32 arg7); // 0x21AFA4

#ifdef NON_MATCHING
// 23 words off: the registers of the loop, and those of the height and the culling distance (0x409FA0 to 0x409FBC).
void ObjKinoko_Init(Actor* thisx, PlayState* play) {
    ObjKinoko* self = (ObjKinoko*)thisx;
    s32 i;

    thisx->world.pos.y += 4.0f;
    self->actor.cullingVolumeDistance = 4000.0f;
    self->effect = (Unk21ACB4*)FUN_0020b054(FUN_001f1398(), play, 32, 2, self->actor.id, 1);
    self->effect->unk_2A = 1;

    for (i = 0; i < OBJ_KINOKO_SPORE_MAX; i++) {
        self->spores[i].timer = 0;
        self->spores[i].alpha = 0;
        self->spores[i].pos.x = 0.0f;
        self->spores[i].pos.y = 0.0f;
        self->spores[i].pos.z = 0.0f;
        self->spores[i].velocity.x = 0.0f;
        self->spores[i].velocity.y = 0.0f;
        self->spores[i].velocity.z = 0.0f;
        self->spores[i].scale = 0.0f;
    }
}

// 47 words off: the game also stores the colours before they are divided by 255 (0x4665AC to 0x4665E4).
void ObjKinoko_Draw(Actor* thisx, PlayState* play) {
    ObjKinoko* self = (ObjKinoko*)thisx;
    s32 i;

    for (i = 0; i < OBJ_KINOKO_SPORE_MAX; i++) {
        if (self->spores[i].timer != 0) {
            Vec3f scale;
            Color_RGBAf primColor;
            Color_RGBAf envColor;

            scale.y = scale.x = self->spores[i].scale;
            scale.z = 1.0f;

            SetColor(&primColor, 186.0f, 63.0f, 169.0f, self->spores[i].alpha);
            SetColor(&envColor, 200.0f, 44.0f, 110.0f, 0.0f);

            primColor.r /= 255.0f;
            primColor.g /= 255.0f;
            primColor.b /= 255.0f;
            primColor.a /= 255.0f;
            envColor.r /= 255.0f;
            envColor.g /= 255.0f;
            envColor.b /= 255.0f;
            envColor.a /= 255.0f;

            FUN_0021afa4(self->effect, play, &self->spores[i].pos, NULL, &scale, &primColor, &envColor, 0);
        }
    }
}
#endif
}

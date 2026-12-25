/* armcc 5.04 b82 matched TU. */
/* FUN_0059c1e0 (0x59C1E0): fades a material's constant colour 3 with the distance to what the player keeps at 0x12A3C:
 * full up to a quarter of its reach, then down along a cosine to nothing at the reach; without one, or past the reach,
 * the colour is off. Written from the game's code; no assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_0059c1e0(Player* player, ModelMaterial* material, f32 distance) {
    Color_RGBAf color;

    if ((player->unk_12A3C != NULL) && (player->unk_12A94 != 0.0f) && (distance <= player->unk_12A94)) {
        f32 past = distance - player->unk_12A94 * 0.25f;
        f32 ratio;
        f32 alpha;

        if (past < 0.0f) {
            past = 0.0f;
        }
        ratio = past / (player->unk_12A94 * 0.75f);
        alpha = FUN_0022d688(ratio * 64.0f);

        FUN_005e7db4(material);
        FUN_005e7d24(material, 1, player->unk_12A3C);
        FUN_00610830(material, 3, &color);
        color.a = alpha;
        material->unk_4F3 = material->unk_4F2;
        material->unk_4F2 = false;
        FUN_001e4a8c(material, 3, &color);
        FUN_001e4d54(material, 3);
        material->unk_4F2 = material->unk_4F3;
    } else {
        FUN_005e7dc0(material);
        material->unk_4F3 = material->unk_4F2;
        material->unk_4F2 = false;
        FUN_00610830(material, 3, &color);
        color.a = 0.0f;
        FUN_001e4a8c(material, 3, &color);
        FUN_001e4d54(material, 3);
        material->unk_4F2 = material->unk_4F3;
    }
}
}

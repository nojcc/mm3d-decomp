/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Box/z_en_box.c
 * func_80867C14. func_80867BDC and func_80867FE4 are static: MM3D inlines them. MM3D's: the counts go up to 128, mm's
 * to 85 (0x4CA8F8, 0x4CA930); the second count is compared with 0 after it is stored, where mm subtracts again
 * (0x4CA914); and func_80867BDC makes a model with FUN_0020b054 if there is none (0x4CA954 to 0x4CA984, and where
 * EnBox_Init inlines it, 0x31CFA0). */
#include "game/actors/En_Box/z_en_box.h"

extern "C" {

static void func_80867BDC(struct_80867BDC_a0* arg0, PlayState* play, Vec3f* pos) {
    arg0->pos = *pos;
    arg0->unk_0C = NULL;
    arg0->unk_10 = NULL;
    arg0->unk_14 = 0;
    arg0->unk_18 = 0;
    arg0->unk_1C = 0;
    if (arg0->unk_24 == NULL) {
        arg0->unk_24 = FUN_0020b054(FUN_001f1398(), play, 56, 4, ACTOR_EN_BOX, 1);
    }
}

static void func_80867FE4(struct_80867BDC_a0* arg0, PlayState* play) {
    arg0->unk_0C = NULL;
    arg0->unk_10 = NULL;
    func_80867BDC(arg0, play, &arg0->pos);
}

void func_80867C14(struct_80867BDC_a0* arg0, PlayState* play) {
    arg0->unk_18++;
    if (arg0->unk_18 > 128) {
        arg0->unk_18 = 128;
    }
    if (arg0->unk_18 != 128) {
        arg0->unk_1C = arg0->unk_18 - 28;
        if (arg0->unk_1C < 0) {
            arg0->unk_1C = 0;
        }
    } else {
        arg0->unk_1C++;
        if (arg0->unk_1C > 128) {
            func_80867FE4(arg0, play);
        }
    }
    arg0->unk_14++;
}
}

/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c: func_8088C51C,
 * FUN_0049c7ec here. `this` is `self`. MM3D's: unk_25C is 150, 2 and 63 (mm's 0x64, 1 and 0x2A), unk_24A is 45 in case
 * 5 (mm's 0x1E, 0x49C940), and playSpeed is 1.5 and 3 (mm's 1 and 2). The stores are in the game's order: unk_24A,
 * unk_24C, unk_250, unk_254, unk_26C, playSpeed and unk_25C (0x49C83C to 0x49C868); case 5 stores unk_24A after
 * playSpeed (0x49C948), case 3 stores unk_254 before unk_250, as mm does (0x49CA04), and cases 8 and 9 the other way
 * round (it loads their constants in that order, 0x49C8C4, 0x49CA5C), where mm has unk_254 first. */
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

#ifdef NON_MATCHING
// 105 words off: the game loads each play speed after unk_250 and unk_254 are stored (0x49C858) and shares one store of
// it between four cases (0x49C9E8). It matches with playSpeed set through an inline setter, which mm doesn't have, and
// no setter is known for this class.
void FUN_0049c7ec(EnElf* self, s32 arg1) {
    self->unk_244 = arg1;

    switch (self->unk_244) {
        case 0:
            self->unk_24A = 0x400;
            self->unk_24C = 0x200;
            self->unk_250 = 5.0f;
            self->unk_254 = 20.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 1.5f;
            self->unk_25C = 150;
            break;

        case 10:
            self->unk_24A = 0x400;
            self->unk_24C = 0x200;
            self->unk_250 = 1.0f;
            self->unk_254 = 5.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 1.5f;
            self->unk_25C = 150;
            break;

        case 8:
            self->unk_24A = 0x400;
            self->unk_24C = 0;
            self->unk_250 = 5.0f;
            self->unk_254 = 0.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 1.5f;
            break;

        case 7:
            self->unk_24A = 0x1000;
            self->unk_24C = 0x200;
            self->unk_250 = 3.0f;
            self->unk_254 = 10.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 1.5f;
            break;

        case 5:
            self->unk_250 = 0.0f;
            self->unk_254 = 0.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 1.5f;
            self->unk_24A = 45;
            self->unk_25C = 2;
            break;

        case 6:
            self->unk_24A = 0x1000;
            self->unk_24C = 0x200;
            self->unk_250 = 0.0f;
            self->unk_254 = 0.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 1.5f;
            break;

        case 1:
            self->unk_24A = 0x1000;
            self->unk_24C = 0x800;
            self->unk_250 = 5.0f;
            self->unk_254 = 7.5f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 3.0f;
            break;

        case 2:
            self->unk_24A = 0x400;
            self->unk_24C = 0x1000;
            self->unk_250 = 10.0f;
            self->unk_254 = 20.0f;
            self->unk_26C = FUN_0043d6e4;
            self->skelAnime.playSpeed = 1.5f;
            break;

        case 3:
            self->unk_24C = 0x600;
            self->unk_254 = 1.0f;
            self->unk_250 = 1.0f;
            self->unk_26C = FUN_003de148;
            self->skelAnime.playSpeed = 1.5f;
            break;

        case 4:
            self->unk_24A = 0x1000;
            self->unk_24C = 0x800;
            self->unk_250 = 60.0f;
            self->unk_254 = 20.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 3.0f;
            break;

        case 9:
            self->unk_24A = 0x400;
            self->unk_24C = 0x2000;
            self->unk_250 = 5.0f;
            self->unk_254 = 1.0f;
            self->unk_26C = FUN_0040e4cc;
            self->skelAnime.playSpeed = 1.5f;
            self->unk_25C = 63;
            break;
    }
}
#endif
}

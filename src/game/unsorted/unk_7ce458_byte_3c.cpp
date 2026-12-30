/* armcc 5.04 b82 matched TU. */
/* Unk7CE458::FUN_00135ee8 (0x135EE8): whether a bank of sounds is muted, written from the game's code, and FUN_00145c8c
 * (0x145C8C), zeldaret/mm's AudioSfx_MuteBanks (https://github.com/zeldaret/mm, CC0-1.0, commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/sfx.c), here a method of the singleton: its gSfxBankMuted is
 * the member sfxBankMuted, whose count the loop takes where mm takes gSfxBanks' (7, 0x145C9C). */
#include "global.h"
#include "unk_7ce458.h"

u8 Unk7CE458::FUN_00135ee8(s32 index) {
    return sfxBankMuted[index];
}

void Unk7CE458::FUN_00145c8c(u16 muteMask) {
    u8 bankId;

    for (bankId = 0; bankId < ARRAY_COUNT(sfxBankMuted); bankId++) {
        if (muteMask & 1) {
            sfxBankMuted[bankId] = true;
        } else {
            sfxBankMuted[bankId] = false;
        }
        muteMask = muteMask >> 1;
    }
}

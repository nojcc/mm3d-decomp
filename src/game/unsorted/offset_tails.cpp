/* armcc 5.04 b82 matched TU. */
/* Wrappers that add a constant to the first argument and tail-call. No assert string names the file. */
#include "global.h"
#include "game/actors/Demo_Tre_Lgt/z_demo_tre_lgt.h"
#include "game/actors/Dm_Char09/z_dm_char09.h"
#include "game/actors/En_Knight/z_en_knight.h"
#include "grezzo/class_0063bc30.h"
#include "sound/unk_1b5c30.h"

extern "C" {

void FUN_00124dc0(Unk124DF0* self) {
    FUN_0017a900(&self->unk_0C);
}

void FUN_00155d7c(Unk1B5C30* self) {
    FUN_0013c6ac(&self->lock);
}

void FUN_001cc85c(void* self) {
    FUN_0017a900((OsLightEvent*)((char*)self + 4));
}

void FUN_003c7cf8(DmChar09* self) {
    FUN_005a9430(&self->skelAnime);
}

void FUN_00414f1c(EnKnight* self) {
    FUN_004cfab0(&self->skelAnime);
}

void FUN_00450a18(DemoTreLgt* self) {
    FUN_005a9430(&self->skelAnime);
}

void FUN_0057c440(char* self) {
    FUN_004cfab0((SkelAnime*)(self + 504));
}

// Sets a model's matrix (+0x18). The game's tail branch to FUN_001fe8a0, the next function, is a NOP
// (armlink's --branchnop).
void FUN_001fe898(void* model, MtxF* mtx) {
    FUN_001fe8a0(&((Model*)model)->unk_18, mtx);
}
}

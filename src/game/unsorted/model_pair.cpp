/* armcc 5.04 b82 matched TU. */
/* FUN_005efcec (0x5EFCEC): frees a model held with a second word (the actors at 0x2DB5F0 and 0x2EA030 call it) through
 * FUN_001ee4b4, then clears both words. Written from the game's code: no zeldaret counterpart. No assert string names
 * the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

typedef struct ModelPair {
    /* 0x00 */ void* model;
    /* 0x04 */ void* unk_04;
} ModelPair;

void FUN_005efcec(ModelPair* pair) {
    if (pair->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), pair->model);
        pair->model = NULL;
    }
    pair->unk_04 = NULL;
}
}

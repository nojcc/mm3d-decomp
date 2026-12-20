/* armcc 5.04 b82 matched TU. */
/* The animation player factories (include/grezzo/anim_player_factories.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Each constructs its player with placement
 * new, which armcc guards with a null test of the memory, as the game does. Unk1097F4's constructor sets the three
 * factories' vtable pointers (the vtables are not emitted here: no key function is defined, and symbols/data.csv names
 * them). FUN_001ee4b4 deletes a model the maker made: its virtual destructor, then the allocator's Free. */
#include "grezzo/anim_player_factories.h"
#include <new>

void Unk63BF08::FUN_005ec2f4(void* mem, void* arg) {
    new (mem) Unk63C018(arg);
}

void Unk63BFB4::FUN_005ec754(void* mem, void* arg) {
    new (mem) AnimPlayer();
}

void Unk63BFCC::FUN_005ec764(void* mem, void* arg) {
    new (mem) Unk63BF7C(arg);
}

Unk1097F4::Unk1097F4() : unk_2C(0), factory0Ptr(&factory0), factory1Ptr(&factory1), factory2Ptr(&factory2) {
    for (s32 i = 0; i < 8; i++) {
        unk_0C[i] = 0;
    }
}

extern "C" {

void FUN_001ee4b4(void* mgr, void* model) {
    if (model != NULL) {
        ((Model*)model)->~Model();
        FUN_001ccdb4()->Free(model);
    }
}
}

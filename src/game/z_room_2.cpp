/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_004dd538 (0x4DD538), of z_room.cpp by its allocation's source line (453): makes a model from a CMB, puts it at a
 * position and adds it to the play state's list. Written from the game's code. */
#include "z3Dplay.h"
#include "grezzo/class_0063ba7c.h"
#include "global.h"
#include "source_locations.h"
#include <new>

#ifdef NON_MATCHING
// About 22 words off, registers: those of the play state, the CMB and the node, and the order of the floats (0x4DD53C).
extern "C" void FUN_004dd538(PlayState* play, void* cmb, f32 x, f32 y, f32 z) {
    if (cmb != NULL) {
        Unk63BA7C* node = new (FUN_001df978(D_0072F7F0, sizeof(Unk63BA7C), LOC_z_room_cpp_453)) Unk63BA7C();

        node->unk_2D = 1;
        node->vfunc_00(cmb);

        Unk4DD538Entry* entry = &play->unk_C274[play->unk_C267];

        entry->node = node;
        entry->model = FUN_001fd6f4(FUN_001f19e8(), entry->node, NULL);
        FUN_002240e8(entry->model, x, y, z);
        entry->unk_08 = 0;
        play->unk_C267++;
    }
}
#endif

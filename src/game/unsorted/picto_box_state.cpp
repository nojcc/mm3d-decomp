/* FUN_0017697c (0x17697C): whether mm's sPictoState (D_0068D300, include/unk_68d300.h) is
 * PICTO_BOX_STATE_SETUP_PHOTO or later, the test zeldaret/mm (commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_parameter.c) makes inline; MM3D calls it from Play_Update and 0x4390A0. */
#include "global.h"
#include "unk_68d300.h"

#define PICTO_BOX_STATE_SETUP_PHOTO 2

extern "C" bool FUN_0017697c(void) {
    return D_0068D300.pictoState >= PICTO_BOX_STATE_SETUP_PHOTO;
}

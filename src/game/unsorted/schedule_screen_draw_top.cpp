/* armcc 5.04 b82 matched TU. */
/* ScheduleScreen_DrawTopA (0x5AA018): ScheduleScreen_DrawTopA: queues the top screen of the first view.
 * ScheduleScreen_DrawTopB (0x5ABADC): ScheduleScreen_DrawTopB: queues the top screen of the second view. Written
 * from the game's code. */
#include "global.h"
#include "z3Dschedule.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063a708.h"

extern "C" {

void ScheduleScreen_DrawTopA(ScheduleScreen* self) {
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topA, 2, 0);
    if (self->topOverlayShown) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topOverlay, 2, 0);
    }
    f32 alpha = *(f32*)(self->dim + 0xD0);
    if (alpha > 0.0f) {
        Color_RGBAf color;

        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = alpha;
        func_00179AE8(FUN_00175a88(), 4, &color, 0);
    }
}

void ScheduleScreen_DrawTopB(ScheduleScreen* self) {
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topB, 2, 0);
    if (self->topOverlayShown && !self->topOverlay2Hidden) {
        if (self->unk_59C) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topOverlay2, 2, 0);
        }
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topOverlay, 2, 0);
    }
    f32 alpha = *(f32*)(self->dim + 0xD0);
    if (alpha > 0.0f) {
        Color_RGBAf color;

        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = alpha;
        func_00179AE8(FUN_00175a88(), 4, &color, 0);
    }
}
}

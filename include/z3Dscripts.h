// Time and value encodings shared by the schedule and message-event scripts. From zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64scripts.h, as far as it is used.
#ifndef MM3D_Z3DSCRIPTS_H
#define MM3D_Z3DSCRIPTS_H

#include "types.h"

// Macros to convert the time format used in the save struct into the format used in scripts (Schedule or Message)
#define SCRIPT_CONVERT_TIME(time) ((s32)((time) - 0x10000 / 360 * 90))

#define SCRIPT_CALC_TIME(hour, minute, dest, temp) \
    (temp) = (hour) * 60.0f;                       \
    (temp) += (minute);                            \
    (dest) = (temp) * (0x10000 / 60 / 24.0f);      \
    (dest) = SCRIPT_CONVERT_TIME(dest)

#define SCRIPT_TIME(hour, minute) SCRIPT_CONVERT_TIME((((hour) * 60.0f) + (minute)) * (0x10000 / 60 / 24.0f))
#define SCRIPT_TIME_NOW SCRIPT_CONVERT_TIME(CURRENT_TIME)

#define SCRIPT_PACK_16(h, l) (((h) << 8) | (l))

#endif

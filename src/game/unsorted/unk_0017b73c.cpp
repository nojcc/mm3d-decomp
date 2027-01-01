/* armcc 5.04 b82 matched TU. */
/* FUN_0017b73c (0x17B73C): writes the time it is into a buffer of 20 characters, as "yyyy:mm:dd hh:mm:ss". Written from
 * the game's code. */
#include "global.h"
#include "unk_192ebc.h"

extern "C" {

void FUN_0017b73c(char* buffer) {
    Unk192EBC time;
    Unk19890C date;

    time = FUN_00192ebc();
    date = FUN_0019890c(&time.ms);
    FUN_001939f4(buffer, 20, "%04d:%02d:%02d %02d:%02d:%02d", date.year, date.month, date.day, date.hour, date.minute,
                 date.second);
    buffer[19] = '\0';
}
}

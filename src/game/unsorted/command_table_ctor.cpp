/* armcc 5.04 b82 matched TU. */
/* FUN_00109108 (0x109108): the constructor of a command table (include/grezzo/gpu_command_buffer.h): no commands, no
 * id, 512 values of 0. Written from the game's code. */
#include "grezzo/gpu_command_buffer.h"

Unk109108::Unk109108() : id(0), unk_40C(0) {
    Clear();
}

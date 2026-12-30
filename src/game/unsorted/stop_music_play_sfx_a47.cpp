/* armcc 5.04 b82 matched TU. */
/* FUN_0032d7dc (0x32D7DC): fades out the main and the sub music over 8 frames and plays the sound 0x1000A47 into the
 * handle at +0x1C of the object behind FUN_00145c8c. Written from the game's code: it takes the handle's object before
 * it fades the music (0x32D7EC to 0x32D820), so a reference holds it.
 * FUN_002ea968 (0x2EA968): stops that sound and brings the main and the sub music back over 60 frames. */
#include "global.h"
#include "unk_7ce458.h"
#include "z3Daudio.h"
#include "sound/seq_player_mgr.h"

extern "C" {

void FUN_0032d7dc(void) {
    Unk7CE458Unk04& unk = Unk7CE458::Get().unk_04[0];

    SeqPlayerMgr::Get().FUN_005a9500(SEQ_PLAYER_BGM_MAIN, 8, 1);
    SeqPlayerMgr::Get().FUN_005a9500(SEQ_PLAYER_BGM_SUB, 8, 1);
    FUN_00145880(&SfxPlayMgr::Get(), &unk.unk_18.sound, 0x1000A47);
}

void FUN_002ea968(void) {
    Unk7CE458::Get().unk_04[0].unk_18.Stop(0);
    SeqPlayerMgr::Get().FUN_005a9558(SEQ_PLAYER_BGM_MAIN, 60, 0);
    SeqPlayerMgr::Get().FUN_005a9558(SEQ_PLAYER_BGM_SUB, 60, 0);
}
}

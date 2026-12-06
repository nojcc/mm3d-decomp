// The message-event scripts actors run while talking (MsgEvent_*); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64msgevent.h, as far as it is used. MM3D's command table (0x689B08) holds mm's 51 commands in mm's order,
// then 4 of its own.
#ifndef MM3D_Z3DMSGEVENT_H
#define MM3D_Z3DMSGEVENT_H

#include "types.h"

struct Actor;
struct PlayState;

typedef s32 (*MsgScriptCallback)(struct Actor* thisx, struct PlayState* play);

typedef struct {
    /* 0x0 */ u8 cmd;
} MsgScriptCmdBase;

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagByte;
    /* 0x2 */ u8 flagMask;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckWeekEventReg; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdCheckGoron; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdCheckZora; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdCheckDeku; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdCheckHuman; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 rupeesH;
    /* 0x2 */ u8 rupeesL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckRupees; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdCheckCallback; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 textIdH;
    /* 0x2 */ u8 textIdL;
} MsgScriptCmdBeginText; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 textIdH;
    /* 0x2 */ u8 textIdL;
} MsgScriptCmdContinueText; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagByte;
    /* 0x2 */ u8 flagMask;
} MsgScriptCmdSetWeekEventReg; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagH;
    /* 0x2 */ u8 flagL;
} MsgScriptCmdSetCollectible; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 rupeesH;
    /* 0x2 */ u8 rupeesL;
} MsgScriptCmdChangeRupees; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdJump; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 questItemH;
    /* 0x2 */ u8 questItemL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckQuestItem; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagByte;
    /* 0x2 */ u8 flagMask;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckEventInf; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagByte;
    /* 0x2 */ u8 flagMask;
} MsgScriptCmdSetEventInf; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagByte;
    /* 0x2 */ u8 flagMask;
} MsgScriptCmdUnsetEventInf; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 songH;
    /* 0x2 */ u8 songL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckHasSong; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 maskH;
    /* 0x2 */ u8 maskL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckWornMask; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 hr;
    /* 0x2 */ u8 min;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckBeforeTime; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagH;
    /* 0x2 */ u8 flagL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckSwitchFlag; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 flagH;
    /* 0x2 */ u8 flagL;
} MsgScriptCmdSetSwitchFlag; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 dayH;
    /* 0x2 */ u8 dayL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} MsgScriptCmdCheckOnDay; // size = 0x5

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdCheckCallbackContinue; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdCheckHasPowderKeg; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offset1H;
    /* 0x2 */ u8 offset1L;
    /* 0x3 */ u8 offset2H;
    /* 0x4 */ u8 offset2L;
    /* 0x5 */ u8 offset3H;
    /* 0x6 */ u8 offset3L;
} MsgScriptCmdCheckCallbackMulti; // size = 0x7

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 textIdH;
    /* 0x2 */ u8 textIdL;
} MsgScriptCmdPlayerTalk; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 eventH;
    /* 0x2 */ u8 eventL;
} MsgScriptCmdBombersNotebook; // size = 0x3

typedef struct {
    /* 0x0 */ MsgScriptCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} MsgScriptCmdJump3; // size = 0x3

#endif

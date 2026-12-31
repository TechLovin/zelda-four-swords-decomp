// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80247534 {
    u8 unk_0x0[0x11EC];
    s32 unk_0x11EC; /* player index */
} UnkStruct_80247534;

extern void* lbl_8053AD30; /* global instance */

u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);

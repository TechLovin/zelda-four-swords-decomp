// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80247564 {
    u8 unk_0x0[0x11EC];
    s32 unk_0x11EC; /* player index */
} UnkStruct_80247564;

extern void* lbl_8053AD30; /* global instance */

u8 fn_8030A3B0(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);

u8 fn_80247564(UnkStruct_80247564* arg0) {
    return fn_8030A3B0(lbl_8053AD30, fn_8030AAF4(arg0->unk_0x11EC));
}

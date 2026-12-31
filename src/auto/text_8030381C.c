// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern void* lbl_8053AD30; /* global instance */
extern u8 lbl_8053ACE0[4];
s32 fn_8022F340(s32 index);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
u8 fn_8030381C(s32 index) {
    s32 remapped = fn_8022F340(index);
    if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(remapped))) {
        return lbl_8053ACE0[remapped];
    }
    return 0;
}

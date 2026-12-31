// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern u16 lbl_8053AEBE;
s32 fn_8042E1F4(void);
void fn_8042E1E4(s32 arg0, u16 arg1);
void fn_804283D4(void);
BOOL fn_80427E28(void) {
    fn_8042E1E4(fn_8042E1F4(), lbl_8053AEBE);
    fn_804283D4();
    return TRUE;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define OS_RESET_HOTRESET 1

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);

void fn_803CBEE0(void) {
    OSResetSystem(OS_RESET_HOTRESET, 1, TRUE);
}

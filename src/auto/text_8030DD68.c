// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

void fn_8005FE94(u32 id); /* GXSetCurrentMtx */

void fn_8030DD68(void) {
    fn_8005FE94(0x18); /* GX_PNMTX8 */
}

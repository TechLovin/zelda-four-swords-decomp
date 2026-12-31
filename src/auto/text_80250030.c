// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer UnkPlayer;

u8 fn_80250D30(UnkPlayer* player);
u8 fn_802729F0(UnkPlayer* player, s32 arg1);

u8 fn_80250030(UnkPlayer* player, s32 arg1) {
    if (fn_80250D30(player) && fn_802729F0(player, arg1)) {
        return TRUE;
    }
    return FALSE;
}

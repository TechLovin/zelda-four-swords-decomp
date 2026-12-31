// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 UnkVec2_80226AE0;
u16 fn_80226998(UnkVec2_80226AE0* pos, s32 layer);
BOOL fn_801CCC78(UnkVec2_80226AE0* pos, s32 layer) {
    BOOL result = FALSE;

    switch (fn_80226998(pos, layer)) {
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
            result = TRUE;
            break;
    }
    return result;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    f32 x;
    f32 y;
} UnkVec2_80226AE0;

extern const f32 lbl_8053EFA0;
u16 fn_80226998(UnkVec2_80226AE0* pos, s32 layer);

BOOL fn_801CCBD0(const UnkVec2_80226AE0* pos, s32 layer) {
    UnkVec2_80226AE0 checkPos;
    BOOL result = FALSE;
    s32 i;

    checkPos.x = pos->x;
    checkPos.y = pos->y;
    for (i = 0; i < 2; i++) {
        switch (fn_80226998(&checkPos, layer)) {
            case 0x19C:
            case 0x19D:
                result = TRUE;
                break;
        }
        checkPos.y -= lbl_8053EFA0;
    }
    return result;
}

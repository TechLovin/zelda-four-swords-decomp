// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern u8 fn_8023F264(s32 player);
extern u8 fn_80236B50(s32 player);
extern u8 fn_8022DCD8(s32 player);
extern u8 fn_80234C5C(s32 player);
extern u8 fn_8023EA28(s32 player);
extern u8 fn_80230188(s32 player);
extern u8 fn_8022D534(s32 player);
extern u8 fn_802349EC(s32 player);
extern s32 fn_8022CAF8(s32 player);
extern u8 fn_8022F478(s32 player);
u8 fn_801CCFE4(s32 player) {
    u8 result = FALSE;

    if (fn_8023F264(player) && !fn_80236B50(player) && !fn_8022DCD8(player) && !fn_80234C5C(player) &&
        !fn_8023EA28(player) && !fn_80230188(player) && !fn_8022D534(player) && !fn_802349EC(player)) {
        switch (fn_8022CAF8(player)) {
            case 4:
            case 5:
                if (!fn_8022F478(player)) {
                    result = TRUE;
                }
                break;
            default:
                result = TRUE;
                break;
        }
    }
    return result;
}

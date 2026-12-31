// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern void* lbl_8053AD30; /* global instance */
extern s32 lbl_80504A18[4];
extern s32 lbl_80504A28[4];
extern u8 lbl_8053ACD4[4];
s32 fn_8022F340(s32 index);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);

static inline u8 isValueChanged(s32 index) {
    if (lbl_80504A18[index] == lbl_80504A28[index]) {
        return FALSE;
    }
    return TRUE;
}

u8 fn_80303750(s32 player) {
    s32 remapped = fn_8022F340(player);
    u8 result = fn_8030A308(lbl_8053AD30, fn_8030AAF4(remapped));
    if (result) {
        result = isValueChanged(remapped);
        if (!result) {
            result = lbl_8053ACD4[remapped];
        }
    }
    return result;
}

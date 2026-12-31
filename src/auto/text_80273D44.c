// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_80273D44(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 fn_80256F44(s32, s32, s32, s32);
    u8 fn_802570BC(s32, s32, s32, s32);
    u8 fn_802573E0(s32, s32, s32, s32);
    u8 fn_802574CC(s32, s32, s32, s32);
    u8 fn_802575B8(s32, s32, s32, s32);
    u8 fn_802576CC(s32, s32, s32, s32);
    u8 fn_80274238();
    if (fn_80274238() != 0) {
        return 1;
    }
    if (fn_802576CC(arg0, arg1, arg2, arg3) != 0) {
        return 1;
    }
    if (fn_802575B8(arg0, arg1, arg2, arg3) != 0) {
        return 1;
    }
    if (fn_802574CC(arg0, arg1, arg2, arg3) != 0) {
        return 1;
    }
    if (fn_802573E0(arg0, arg1, arg2, arg3) != 0) {
        return 1;
    }
    if (fn_802570BC(arg0, arg1, arg2, arg3) != 0) {
        return 1;
    }
    return fn_80256F44(arg0, arg1, arg2, arg3) != 0;
}

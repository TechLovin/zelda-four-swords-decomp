// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern u8 lbl_8053ACE8[4];
extern u8 lbl_8053ACEC[4];
extern u8 lbl_8053ACF0[4];
extern u8 lbl_8053ACF4[4];
extern u8 lbl_8053ACF8[4];
s32 fn_8022EA0C(s32 player);
s32 fn_8022F340(s32 index);
s32 fn_8023ECF0(s32 index);
u8 fn_8023ED8C(s32 index);
/* Clears a player's timers, or marks them as running out while the player is still shown (names inferred) */
static inline void resetPlayer(s32 index) {
    if (lbl_8053ACF0[index] == 0) {
        lbl_8053ACE8[index] = 0;
        lbl_8053ACEC[index] = 0;
        lbl_8053ACF4[index] = 0;
    } else {
        lbl_8053ACEC[index] = 0xFF;
    }
}

void fn_80301D54(s32 player) {
    s32 index = fn_8022F340(player);

    if (lbl_8053ACF0[index] == 0) {
        lbl_8053ACF4[index] = lbl_8053ACEC[index] = lbl_8053ACE8[index] = 0;
    } else {
        lbl_8053ACEC[index] = 0xFF;
    }
    lbl_8053ACF8[player] = 0;

    if (fn_8023ED8C(player)) {
        s32 next = fn_8023ECF0(player);
        if (next == fn_8022EA0C(next)) {
            fn_80301D54(next);
        }
    }
}

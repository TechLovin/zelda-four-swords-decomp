// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_8053ACE8[4];
extern u8 lbl_8053ACF4[4];
extern u8 lbl_8053ACF8[4];
extern s32 lbl_80506D88[4];
extern s32 lbl_80506D98[4];

s32 fn_8022F340(s32 index);
void* fn_802D6A9C(void);
u8 fn_802D7804(void* scene, s32 id, s32 arg2);

void fn_803020C8(s32 player, s32 arg1, s32 arg2, u8 arg3) {
    s32 index = fn_8022F340(player);

    if (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) {
        if (arg1 < 8) {
            if (arg2 < 8) {
                lbl_8053ACE8[index] = 0;
            } else if (arg2 == 8 || fn_802D7804(fn_802D6A9C(), arg2, 1)) {
                lbl_8053ACE8[index] = 1;
            } else {
                lbl_8053ACE8[index] = 3;
            }
        } else if (arg1 == 8 || fn_802D7804(fn_802D6A9C(), arg1, 1)) {
            if (arg2 < 8) {
                lbl_8053ACE8[index] = 3;
                lbl_8053ACF8[player] = 1;
            } else if (arg2 == 8 || fn_802D7804(fn_802D6A9C(), arg2, 1)) {
                lbl_8053ACE8[index] = 2;
            } else {
                lbl_8053ACE8[index] = 2;
                lbl_8053ACF8[player] = 1;
            }
        } else {
            if (arg2 < 8) {
                lbl_8053ACE8[index] = 3;
            } else if (arg2 == 8 || fn_802D7804(fn_802D6A9C(), arg2, 1)) {
                lbl_8053ACE8[index] = 1;
            } else {
                lbl_8053ACE8[index] = 2;
            }
        }

        lbl_80506D88[index] = arg1;
        lbl_80506D98[index] = arg2;

        switch (arg3) {
        case 0:
            lbl_8053ACF4[index] = 0;
            break;
        case 2:
            lbl_8053ACF4[index] = 90;
            break;
        case 1:
        default:
            lbl_8053ACF4[index] = 20;
            break;
        }
    }
}

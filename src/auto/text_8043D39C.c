// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8043D39C(void *arg0) {
    M2C_UNK fn_8013B490(s32);
    M2C_UNK fn_8041F5FC(s32);
    M2C_UNK fn_80425F24(s32);
    M2C_UNK fn_8043E80C(void *, u8, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32);
    extern void *lbl_8053AAF8;
    extern s32 lbl_8053AB10;
    extern f32 lbl_80543CA0;
    extern f32 lbl_80543CD0;
    extern f32 lbl_80543CD4;
    extern f32 lbl_80543CD8;
    extern f32 lbl_80543CDC;
    extern f32 lbl_80543CE0;
    extern f32 lbl_80543CE4;
    u8 temp_r30;
    u8 temp_r3;

    if ((u8) M2C_FIELD(lbl_8053AAF8, u8 *, 0x7F) != 0) {
        fn_8041F5FC(M2C_FIELD(arg0, s32 *, 0x290));
    } else {
        fn_80425F24(M2C_FIELD(arg0, s32 *, 0x294));
    }
    if (((u8) M2C_FIELD(lbl_8053AAF8, u8 *, 0xFE) == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0xE4) != 0)) {
        fn_8013B490(lbl_8053AB10);
        M2C_FIELD(arg0, s32 *, 0xE4) = (s32) (M2C_FIELD(arg0, s32 *, 0xE4) - 1);
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xE0) / 10;
        temp_r30 = M2C_FIELD(arg0, s32 *, 0xE0) % 10;
        if (temp_r3 != 0) {
            fn_8043E80C(arg0, temp_r3, 0xFF, 0x0A280A00, 0x28FF28FF, lbl_80543CD0, lbl_80543CA0, lbl_80543CD4);
            fn_8043E80C(arg0, temp_r30, 0xFF, 0x0A280A00, 0x28FF28FF, lbl_80543CD8, lbl_80543CA0, lbl_80543CD4);
            return;
        }
        if (temp_r30 != 0) {
            fn_8043E80C(arg0, temp_r30, 0xFF, 0x50500000, 0xFFFF00FF, lbl_80543CDC, lbl_80543CA0, lbl_80543CE0);
            return;
        }
        fn_8043E80C(arg0, temp_r30, 0xFF, 0x50282800, 0xFF5050FF, lbl_80543CDC, lbl_80543CA0, lbl_80543CE4);
    }
}

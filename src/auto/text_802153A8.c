// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u8 fn_802153A8(void *arg0) {
    u8 fn_801CD398(u8, u8);
    u8 fn_801CD580(u8);
    u8 temp_r0;
    u8 var_r31;
    u8 var_r4;

    var_r31 = 0;
    if ((u8) M2C_FIELD(arg0, u8 *, 0) != 0) {
        M2C_FIELD(arg0, u16 *, 4) = (u16) (M2C_FIELD(arg0, u16 *, 4) + 1);
        temp_r0 = M2C_FIELD(arg0, u8 *, 3);
        switch ((s32) temp_r0) {                    /* irregular */
        case 0:
            if ((M2C_FIELD(arg0, u16 *, 4) % 5) == 0) {
                M2C_FIELD(arg0, u8 *, 1) = fn_801CD580(M2C_FIELD(arg0, u8 *, 1));
            }
            if ((u16) M2C_FIELD(arg0, u16 *, 4) >= 0x64U) {
                M2C_FIELD(arg0, u8 *, 3) = (u8) (M2C_FIELD(arg0, u8 *, 3) + 1);
                M2C_FIELD(arg0, u16 *, 4) = 0U;
            }
            break;
        case 1:
            if ((M2C_FIELD(arg0, u16 *, 4) % 15) == 0) {
                M2C_FIELD(arg0, u8 *, 1) = fn_801CD580(M2C_FIELD(arg0, u8 *, 1));
            }
            if ((u16) M2C_FIELD(arg0, u16 *, 4) >= 0x4BU) {
                var_r4 = 0;
                if ((u8) M2C_FIELD(arg0, u8 *, 1) == (u8) M2C_FIELD(arg0, u8 *, 2)) {
                    var_r4 = 1;
                }
                if (var_r4 != 0) {
                    M2C_FIELD(arg0, u8 *, 3) = (u8) (M2C_FIELD(arg0, u8 *, 3) + 1);
                    M2C_FIELD(arg0, u16 *, 4) = 0U;
                } else {
                    var_r31 = 1;
                }
            }
            break;
        case 2:
            if ((M2C_FIELD(arg0, u16 *, 4) % 15) == 0) {
                M2C_FIELD(arg0, u8 *, 1) = fn_801CD398(M2C_FIELD(arg0, u8 *, 1), M2C_FIELD(arg0, u8 *, 2));
                var_r31 = 1;
            }
            break;
        }
    }
    if (var_r31 != 0) {
        M2C_FIELD(arg0, u16 *, 4) = (u16) (M2C_FIELD(arg0, u16 *, 4) - 1);
        M2C_FIELD(arg0, u8 *, 0) = 0U;
    }
    return var_r31;
}

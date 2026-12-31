/* Functions from 0x801A7C48 to 0x801A7DD4, found by decomp-toolkit. */
#include "common.h"

void fn_801A7C48(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x234) == 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x250);
        switch (temp_r0) {                          /* irregular */
        case 5:
        case 0:
            M2C_FIELD(arg0, s32 *, 0x254) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 2);
            M2C_FIELD(arg0, s32 *, 0x234) = 8;
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 1);
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) & 7);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x240) >= 4) {
                temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x250);
                if ((temp_r0_2 == 5) && (temp_r0_2 != 4)) {
                    M2C_FIELD(arg0, s32 *, 0x250) = 4;
                    M2C_FIELD(arg0, s32 *, 0x234) = 0;
                    M2C_FIELD(arg0, s32 *, 0x240) = 0;
                    return;
                }
            }
            break;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x254) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 0xC);
            M2C_FIELD(arg0, s32 *, 0x234) = 8;
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 1);
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) & 3);
            return;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x254) = (s32) (0xD - M2C_FIELD(arg0, s32 *, 0x240));
            M2C_FIELD(arg0, s32 *, 0x234) = 8;
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 1);
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) & 3);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x240) == 0) {
                M2C_FIELD(arg0, s32 *, 0x250) = 0;
                return;
            }
            break;
        case 3:
            M2C_FIELD(arg0, s32 *, 0x254) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 0xA);
            M2C_FIELD(arg0, s32 *, 0x234) = 8;
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 1);
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) & 3);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x240) == 0) {
                M2C_FIELD(arg0, s32 *, 0x250) = 1;
                return;
            }
            break;
        case 4:
            M2C_FIELD(arg0, s32 *, 0x254) = (s32) M2C_FIELD(arg0, s32 *, 0x240);
            M2C_FIELD(arg0, s32 *, 0x234) = 0xF;
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) + 1);
            M2C_FIELD(arg0, s32 *, 0x240) = (s32) (M2C_FIELD(arg0, s32 *, 0x240) & 1);
            return;
        }
    }
}

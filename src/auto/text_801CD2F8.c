/* Functions from 0x801CD2F8 to 0x801CD398, found by decomp-toolkit. */
#include "common.h"

BOOL fn_801CD2F8(s32 index) {
    BOOL result = FALSE;

    if (index >= 8) {
        result = TRUE;
    }
    return result;
}

s32 fn_801CD30C(s32 index) {
    s32 result = 0;

    switch (index) {
        case 0:
            result = 3;
            break;
        case 1:
            result = 2;
            break;
        case 2:
            break;
        case 3:
            result = 1;
            break;
    }
    return result;
}

s32 fn_801CD354(s32 index) {
    s32 result = 0;

    switch (index) {
        case 0:
            result = 1;
            break;
        case 2:
            result = 3;
            break;
        case 3:
            result = 2;
            break;
    }
    return result;
}


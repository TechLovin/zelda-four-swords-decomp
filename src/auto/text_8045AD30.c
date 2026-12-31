/* Functions from 0x8045AD30 to 0x8045AD64, found by decomp-toolkit. */
#include "common.h"

s32 fn_8045AD30(void* self, u8* type) {
    switch (*type) {
        case 0:
            return 0;
        case 1:
            return 1;
        default:
            return -1;
    }
}

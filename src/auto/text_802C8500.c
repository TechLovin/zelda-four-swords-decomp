/* Functions from 0x802C8500 to 0x802C8530, found by decomp-toolkit. */
#include "common.h"

BOOL fn_802C8500(f32 a, f32 b, f32 epsilon) {
    f32 diff = a - b;

    if (diff >= -epsilon && diff <= epsilon) {
        return TRUE;
    }
    return FALSE;
}

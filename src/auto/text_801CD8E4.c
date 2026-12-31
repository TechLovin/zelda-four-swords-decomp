/* Functions from 0x801CD8E4 to 0x801CD930, found by decomp-toolkit. */
#include "common.h"

extern const f32 lbl_8053EF60; /* 1.0f */
BOOL fn_801CD8E4(f32* value, f32 target, f32 ratio, f32 threshold) {
    if (ratio > lbl_8053EF60) {
        ratio = lbl_8053EF60;
    }
    threshold = __fabsf(threshold);
    *value += ratio * (target - *value);
    if (__fabsf(*value - target) <= threshold) {
        return FALSE;
    }
    return TRUE;
}

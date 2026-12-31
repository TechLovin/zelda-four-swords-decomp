/* Functions from 0x801CD970 to 0x801CDA68, found by decomp-toolkit. */
#include "common.h"

extern const f32 lbl_8053EF7C; /* 0.0f */
BOOL fn_801CD970(s16* value, s16 target, s16 step) {
    s16 diff = target - *value;
    BOOL moving;

    if (step < 0) {
        step = -step;
    }
    if (diff > 0) {
        diff -= step;
        if (diff > 0) {
            *value = target - diff;
        } else {
            *value = target;
        }
    } else {
        diff += step;
        if (diff < 0) {
            *value = target - diff;
        } else {
            *value = target;
        }
    }

    moving = TRUE;
    if (*value == target) {
        moving = FALSE;
    }
    return moving;
}

BOOL fn_801CD9F0(f32* value, f32 target, f32 step) {
    f32 diff = target - *value;
    BOOL moving;

    if (step < 0.0f) {
        step = -step;
    }
    if (diff > 0.0f) {
        diff -= step;
        if (diff > 0.0f) {
            *value = target - diff;
        } else {
            *value = target;
        }
    } else {
        diff += step;
        if (diff < 0.0f) {
            *value = target - diff;
        } else {
            *value = target;
        }
    }

    moving = TRUE;
    if (*value == target) {
        moving = FALSE;
    }
    return moving;
}


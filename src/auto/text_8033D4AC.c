/* Functions from 0x8033D4AC to 0x8033D4CC, found by decomp-toolkit. */
#include "common.h"

extern const f32 lbl_805421C8; /* 0.1f */
f32 fn_8033D4AC(f32 a, f32 b, f32 offset) {
    offset += lbl_805421C8;
    if (a < b) {
        return b - offset;
    }
    return b + offset;
}

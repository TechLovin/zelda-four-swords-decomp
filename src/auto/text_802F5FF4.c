/* Functions from 0x802F5FF4 to 0x802F6800, found by decomp-toolkit. */
#include "common.h"

extern const f32 lbl_805414FC;
extern const f32 lbl_80541500;
f32 fn_802F5FF4(f32 x) {
    return 192.0f / (192.0f - (x >= 96.0f ? 96.0f : x));
}

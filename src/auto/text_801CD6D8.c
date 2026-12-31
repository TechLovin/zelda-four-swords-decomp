// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern const f32 lbl_8053EF60; /* 1.0f */
extern const f32 lbl_8053EF80; /* 2.0f */
extern const f32 lbl_8053EF8C; /* 0.5f */
extern const f32 lbl_8053EFA4; /* -1.5f */
extern const f32 lbl_8053EFA8; /* -0.5f */
extern const f32 lbl_8053EFAC; /* 1.5f */
extern const f32 lbl_8053EFB0; /* 2.5f */

f32 fn_801CD6D8(f32 p0, f32 p1, f32 p2, f32 p3, f32 t) {
    f32 halfT = lbl_8053EF8C * t;
    f32 t2 = t * t;
    f32 t3 = t2 * t;

    return p0 * (lbl_8053EFA8 * t3 + t2 - halfT) +
           p1 * (lbl_8053EFAC * t3 - lbl_8053EFB0 * t2 + lbl_8053EF60) +
           p2 * (lbl_8053EFA4 * t3 + lbl_8053EF80 * t2 + halfT) +
           p3 * (lbl_8053EF8C * t3 - lbl_8053EF8C * t2);
}

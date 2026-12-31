/* Functions from 0x801E9C00 to 0x801E9C74, found by decomp-toolkit. */
#include "common.h"

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

extern SinCosEntry lbl_8052EBC0[];
extern const f32 lbl_8053F660; /* 0.0f */
extern const f32 lbl_8053F664; /* 4.0f */

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline void Vec2f_rotate(Vec2f* vec, s16 angle) {
    f32 x = vec->x;
    vec->x = x * cosShort(angle) - vec->y * sinShort(angle);
    vec->y = x * sinShort(angle) + vec->y * cosShort(angle);
}

void fn_801E9C00(s16 angle, Vec2f* out) {
    s16 rotation;

    out->x = lbl_8053F660;
    out->y = lbl_8053F664;
    rotation = angle + (angle < 0 ? -0x2000 : 0x2000);
    Vec2f_rotate(out, -rotation);
}

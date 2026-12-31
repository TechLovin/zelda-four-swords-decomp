/* Functions from 0x801E4A18 to 0x801E4AB0, found by decomp-toolkit. */
#include "common.h"

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkTimer {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ u16 unk_0x04;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkTimer;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F568;     /* 0.0f */

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

/* Same body as fn_801E4B0C, inlined here. */
static inline void UnkTimer_reset(UnkTimer* timer) {
    timer->unk_0x00 = lbl_8053F568;
    timer->unk_0x04 = 0;
    timer->unk_0x06 = 0;
    timer->unk_0x08 = 0;
    timer->unk_0x0C = lbl_8053F568;
    timer->unk_0x10 = lbl_8053F568;
}

f32 fn_801E4A18(UnkTimer* timer) {
    if (timer->unk_0x04 != 0) {
        timer->unk_0x04--;
        if (timer->unk_0x04 == 0) {
            UnkTimer_reset(timer);
        } else {
            timer->unk_0x0C -= timer->unk_0x10;
            timer->unk_0x00 = timer->unk_0x0C * sinShort(timer->unk_0x08 * (timer->unk_0x06 - timer->unk_0x04));
        }
    } else {
        timer->unk_0x00 = lbl_8053F568;
    }
    return timer->unk_0x00;
}

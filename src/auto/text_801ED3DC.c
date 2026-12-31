/* Functions from 0x801ED3DC to 0x801ED458, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkTimer {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4; /* frames */
    /* 0x8 */ u8 unk_0x8;  /* seconds */
    /* 0x9 */ u8 unk_0x9;  /* hundredths */
} UnkTimer; // size 0xC

typedef struct UnkStruct_8053AEF8 {
    /* 0x00 */ u8 unk_0x00[0x38];
    /* 0x38 */ u8 unk_0x38[4];
    /* 0x3C */ u8 unk_0x3C[4];
    /* 0x40 */ u8 unk_0x40[4];
    /* 0x44 */ u8 unk_0x44; /* bits 0-3: unk_0x38/unk_0x3C set, bits 4-7: unk_0x40 set */
} UnkStruct_8053AEF8;

extern UnkStruct_8053AEF8* lbl_8053AEF8;

static inline void setFlag(s32 bit) {
    lbl_8053AEF8->unk_0x44 |= (u8)(1 << bit);
}

static inline void setTime(s32 index, UnkTimer timer) {
    setFlag(index);
    lbl_8053AEF8->unk_0x3C[index] = timer.unk_0x8;
    lbl_8053AEF8->unk_0x38[index] = timer.unk_0x9;
}

static inline void setTimeFrom(s32 index, UnkTimer* timer) {
    u8 seconds = timer->unk_0x8;
    u8 hundredths = timer->unk_0x9;

    lbl_8053AEF8->unk_0x44 |= (1 << index);
    lbl_8053AEF8->unk_0x3C[index] = seconds;
    lbl_8053AEF8->unk_0x38[index] = hundredths;
}

void fn_801ED3DC(const UnkTimer* __restrict timer, s32 index, s32 arg2) {
    lbl_8053AEF8->unk_0x44 = lbl_8053AEF8->unk_0x44 | (u8)(1 << index);
    lbl_8053AEF8->unk_0x3C[index] = timer->unk_0x8;
    lbl_8053AEF8->unk_0x38[index] = timer->unk_0x9;

    if (arg2 >= 0 && arg2 < 4) {
        lbl_8053AEF8->unk_0x44 = lbl_8053AEF8->unk_0x44 | (u8)(1 << (index + 4));
        lbl_8053AEF8->unk_0x40[index] = arg2 + 1;
    }
}

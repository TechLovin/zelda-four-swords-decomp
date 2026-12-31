/* Functions from 0x8030361C to 0x80303750, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkRequest {
    /* 0x000 */ u8 unk_0x000[0x104];
    /* 0x104 */ s32 unk_0x104;
    /* 0x108 */ s32 mIndex;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ u32 mAddress;
    /* 0x118 */ u8 unk_0x118;
    /* 0x119 */ u8 unk_0x119;
    /* 0x11A */ u8 unk_0x11A[2];
} UnkRequest; /* size 0x11C */

/* Per-channel request rings: [head, tail) is pending. */
extern UnkRequest lbl_804FBC18[4][32];
extern volatile s32 lbl_80504A18[4];
extern s32 lbl_80504A28[4];
extern u8 lbl_8053AD20[4];

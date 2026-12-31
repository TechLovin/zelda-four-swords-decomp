/* Functions from 0x801C0D70 to 0x801C0DCC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_804C7E70 {
    /* 0x00 */ s16 unk_0x0;
    /* 0x02 */ s16 unk_0x2;
    /* 0x04 */ s16 unk_0x4;
    /* 0x06 */ s16 unk_0x6;
    /* 0x08 */ s16 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ u8 unk_0x10[0x40];
    /* 0x50 */ s32 unk_0x50; /* -1 when unset */
    /* 0x54 */ f32 unk_0x54;
    /* 0x58 */ f32 unk_0x58;
    /* 0x5C */ f32 unk_0x5C;
} UnkStruct_804C7E70;

extern UnkStruct_804C7E70 lbl_804C7E70;
extern s8 lbl_8053AC10; // set once lbl_804C7E70 is initialised
extern const f32 lbl_8053ED90;

// Returns the single instance, initialising it on first use.
UnkStruct_804C7E70* fn_801C0D70(void) {
    if (!lbl_8053AC10) {
        lbl_804C7E70.unk_0x54 = lbl_8053ED90;
        lbl_804C7E70.unk_0x58 = lbl_8053ED90;
        lbl_804C7E70.unk_0x5C = lbl_8053ED90;
        lbl_804C7E70.unk_0x0 = 0;
        lbl_804C7E70.unk_0x2 = 0;
        lbl_804C7E70.unk_0x4 = 0;
        lbl_804C7E70.unk_0x6 = 0;
        lbl_804C7E70.unk_0x8 = 0;
        lbl_804C7E70.unk_0xC = 0;
        lbl_804C7E70.unk_0x50 = -1;
        lbl_8053AC10 = 1;
    }
    return &lbl_804C7E70;
}

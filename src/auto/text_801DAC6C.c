/* Functions from 0x801DAC6C to 0x801DACAC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_804C92D0 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x78];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s16 unk_0x84;
} UnkStruct_804C92D0;

extern UnkStruct_804C92D0 lbl_804C92D0;
extern s8 lbl_8053AC28; // set once lbl_804C92D0 is initialised

// Returns the single instance, initialising it on first use.
UnkStruct_804C92D0* fn_801DAC6C(void) {
    if (!lbl_8053AC28) {
        lbl_804C92D0.unk_0x0 = -1;
        lbl_804C92D0.unk_0x4 = -1;
        lbl_804C92D0.unk_0x80 = 0;
        lbl_804C92D0.unk_0x84 = 0;
        lbl_8053AC28 = 1;
    }
    return &lbl_804C92D0;
}

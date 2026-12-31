/* Functions from 0x8021F064 to 0x8021F094, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_804CE640 {
    /* 0x00 */ u16 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x118];
} UnkStruct_804CE640; // size 0x120

extern UnkStruct_804CE640 lbl_804CE640;
extern s8 lbl_8053AC78; // set once lbl_804CE640 is initialised

// Returns the single instance, initialising it on first use.
UnkStruct_804CE640* fn_8021F064(void) {
    if (!lbl_8053AC78) {
        lbl_804CE640.unk_0x00 = 0;
        lbl_804CE640.unk_0x04 = 0;
        lbl_8053AC78 = 1;
    }
    return &lbl_804CE640;
}

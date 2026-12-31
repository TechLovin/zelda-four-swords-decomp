/* Functions from 0x80212AC0 to 0x80212AF0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_804CCDB8 {
    /* 0x00 */ u8 unk_0x00[0x80];
    /* 0x80 */ s32 unk_0x80;
} UnkStruct_804CCDB8;

extern UnkStruct_804CCDB8 lbl_804CCDB8;
extern s8 lbl_8053AC70; // set once lbl_804CCDB8 is initialised

// Returns the single instance, initialising it on first use.
UnkStruct_804CCDB8* fn_80212AC0(void) {
    if (!lbl_8053AC70) {
        lbl_804CCDB8.unk_0x80 = 0;
        lbl_8053AC70 = 1;
    }
    return &lbl_804CCDB8;
}

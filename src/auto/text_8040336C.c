/* Functions from 0x8040336C to 0x80403804, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x68];
    /* 0x068 */ s32 unk_0x068[4]; /* 0x068-0x094: used when unk_0x7F is set */
    /* 0x078 */ s32 unk_0x078[4];
    /* 0x088 */ s32 unk_0x088[4];
    /* 0x098 */ s32 unk_0x098[4]; /* 0x098-0x0C4: used otherwise */
    /* 0x0A8 */ s32 unk_0x0A8[4];
    /* 0x0B8 */ s32 unk_0x0B8[4];
    /* 0x0C8 */ u8 unk_0x0C8[0x50];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
} UnkStruct_80529DEC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_80529DEC lbl_80529DEC;

s32 fn_8040336C(s32 index) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        if (lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 0) {
            return 0;
        }
        return lbl_80529DEC.unk_0x088[index];
    }
    return lbl_80529DEC.unk_0x0B8[index];
}

s32 fn_804033D4(s32 index) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        return lbl_80529DEC.unk_0x078[index];
    }
    return lbl_80529DEC.unk_0x0A8[index];
}

s32 fn_80403414(s32 index) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        return lbl_80529DEC.unk_0x068[index];
    }
    return lbl_80529DEC.unk_0x098[index];
}

void fn_80403454(s32 index, s32 value) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        lbl_80529DEC.unk_0x088[index] = value;
    } else {
        lbl_80529DEC.unk_0x0B8[index] = value;
    }
}

void fn_80403494(s32 index, s32 value) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        lbl_80529DEC.unk_0x078[index] = value;
    } else {
        lbl_80529DEC.unk_0x0A8[index] = value;
    }
}

void fn_804034D4(s32 index, s32 value) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        lbl_80529DEC.unk_0x068[index] = value;
    } else {
        lbl_80529DEC.unk_0x098[index] = value;
    }
}


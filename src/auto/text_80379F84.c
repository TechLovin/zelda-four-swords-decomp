/* Functions from 0x80379F84 to 0x8037A174, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AD68 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ void* unk_0x0C;
} UnkStruct_8053AD68;

typedef struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x4C0];
    /* 0x4C0 */ u8 unk_0x4C0;
} UnkStruct_8053ADA0;

typedef struct UnkStruct_8053ADA8 {
    /* 0x000 */ u8 unk_0x000[0x294];
    /* 0x294 */ u8 unk_0x294;
} UnkStruct_8053ADA8;

typedef struct UnkStruct_8053ADC0 {
    /* 0x00 */ u8 unk_0x00[0x76];
    /* 0x76 */ u8 unk_0x76;
} UnkStruct_8053ADC0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD68* lbl_8053AD68;
extern UnkStruct_8053ADA0* lbl_8053ADA0;
extern UnkStruct_8053ADA8* lbl_8053ADA8;
extern UnkStruct_8053ADC0* lbl_8053ADC0;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0xB0];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x234];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_80529DEC lbl_80529DEC;

static inline void setIndexBit(s32 index, s32 bit) {
    if (index >= 0 && index <= 7 && bit >= 0 && bit <= 3) {
        lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14 |= 1 << (index * 4 + bit);
    }
}

BOOL fn_80379F84(UnkStruct_8053AD68* self) {
    if (lbl_8053AAF8->unk_0x7F == 1 && lbl_8053AAF8->unk_0x7E == 1 && lbl_8053AD68 != NULL && self->unk_0x04 != NULL) {
        u8 state = lbl_8053ADA0->unk_0x4C0;
        if (state != 5 && state != 8 && state != 7 && state != 9) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_80379FF4(void) {
    s32 index = lbl_80529DEC.unk_0x118;
    s32 bit = lbl_80529DEC.unk_0x11C;

    if (index < 8 && bit < 4) {
        setIndexBit(index, bit);
    }
    if (index < 8) {
        s32 nextBit = bit + 1;
        if (nextBit > 3) {
            s32 nextIndex = index + 1;
            nextBit = 0;
            if (nextIndex >= 8) {
                nextIndex = 0;
            }
            lbl_80529DEC.unk_0x118 = nextIndex;
        } else if ((index == 0 && nextBit == 2) || (index == 1 && nextBit == 2) || (index == 2 && nextBit == 2) ||
                   (index == 3 && nextBit == 2) || (index == 4 && nextBit == 2) || (index == 5 && nextBit == 2) ||
                   (index == 6 && nextBit == 2) || (index == 7 && nextBit == 1)) {
            nextBit++;
        }
        lbl_80529DEC.unk_0x11C = nextBit;
    }
}

u8 fn_8037A120(void) {
    if (lbl_8053AD68->unk_0x04 != NULL) {
        return lbl_8053ADA0->unk_0x4C0;
    }
    if (lbl_8053AD68->unk_0x08 != NULL) {
        return lbl_8053ADA8->unk_0x294;
    }
    if (lbl_8053AD68->unk_0x0C != NULL) {
        return lbl_8053ADC0->unk_0x76;
    }
    return 0;
}


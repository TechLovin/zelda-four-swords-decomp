/* Functions from 0x802AC8AC to 0x802AC98C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x0[0x58];
    /* 0x58 */ s32 unk_0x58;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_802AC8B4 {
    /* 0x00 */ u8 pad_0x0[0xC];
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkStruct_802AC8B4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_802AC8AC(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
}

BOOL fn_802AC8B4(UnkStruct_802AC8B4* self) {
    if (lbl_8053AAF8->unk_0x58 == 1 || lbl_8053AAF8->unk_0x58 == 5) {
        self->unk_0xC += 10;
        if (self->unk_0xC >= 0xFE) {
            self->unk_0xC = 0xFF;
            if (lbl_8053AAF8->unk_0x58 == 5) {
                self->unk_0x14 = 10;
            }
            return TRUE;
        }
        return FALSE;
    } else if (lbl_8053AAF8->unk_0x58 == 4) {
        self->unk_0xC -= 10;
        if (self->unk_0xC < 0) {
            self->unk_0xC = 0;
            return TRUE;
        }
        return FALSE;
    } else if (lbl_8053AAF8->unk_0x58 == 6) {
        if (self->unk_0x14 == 0) {
            return TRUE;
        }
        self->unk_0x14--;
        return FALSE;
    }
    return TRUE;
}

void fn_802AC980(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 2;
}


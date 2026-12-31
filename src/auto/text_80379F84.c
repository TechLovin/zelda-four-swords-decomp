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

static inline BOOL isState7To9(u8 state) {
    return state == 8 || state == 7 || state == 9;
}

BOOL fn_80379F84(UnkStruct_8053AD68* self) {
    if (lbl_8053AAF8->unk_0x7F == 1 && lbl_8053AAF8->unk_0x7E == 1 && lbl_8053AD68 != NULL && self->unk_0x04 != NULL) {
        u32 state = lbl_8053ADA0->unk_0x4C0;
        if (state != 5 && (u8)state != 8 && (u8)state != 7 && (u8)state != 9) {
            return TRUE;
        }
    }
    return FALSE;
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


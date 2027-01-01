// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef enum UnkMode {
    UNK_MODE_7 = 7,
    UNK_MODE_8 = 8,
    UNK_MODE_9 = 9,
    UNK_MODE_A = 0xA,
    UNK_MODE_B = 0xB,
    UNK_MODE_C = 0xC,
    UNK_MODE_16 = 0x16
} UnkMode;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkMode unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x8];
    /* 0x88 */ u8 unk_0x88;
    /* 0x89 */ u8 unk_0x89[0xB];
    /* 0x94 */ u8 unk_0x94;
    /* 0x95 */ u8 unk_0x95;
    /* 0x96 */ u8 unk_0x96;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241[0x113];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_8053AEC8 {
    /* 0x00 */ u8 unk_0x00[0x5D];
    /* 0x5D */ u8 unk_0x5D;
} UnkStruct_8053AEC8;

typedef struct UnkStruct_801914C4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004; /* frame counter */
    /* 0x008 */ u8 unk_0x008[0x64 - 0x8];
    /* 0x064 */ u8 unk_0x064;
    /* 0x065 */ u8 unk_0x065[0xC4 - 0x65];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C5 */ u8 unk_0x0C5[0x124 - 0xC5];
    /* 0x124 */ u8 unk_0x124;
    /* 0x125 */ u8 unk_0x125[0x184 - 0x125];
    /* 0x184 */ u8 unk_0x184;
    /* 0x185 */ u8 unk_0x185[0x1E4 - 0x185];
    /* 0x1E4 */ u8 unk_0x1E4;
    /* 0x1E5 */ u8 unk_0x1E5[0x244 - 0x1E5];
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245[0x2A4 - 0x245];
    /* 0x2A4 */ u8 unk_0x2A4;
    /* 0x2A5 */ u8 unk_0x2A5[0x2C0 - 0x2A5];
    /* 0x2C0 */ u8 unk_0x2C0;
    /* 0x2C1 */ u8 unk_0x2C1[0x2DC - 0x2C1];
    /* 0x2DC */ u8 unk_0x2DC;
    /* 0x2DD */ u8 unk_0x2DD[0x2FC - 0x2DD];
    /* 0x2FC */ u8 unk_0x2FC;
    /* 0x2FD */ u8 unk_0x2FD[0x31C - 0x2FD];
    /* 0x31C */ u8 unk_0x31C;
    /* 0x31D */ u8 unk_0x31D[0x33C - 0x31D];
    /* 0x33C */ u8 unk_0x33C;
    /* 0x33D */ u8 unk_0x33D[0x4A8 - 0x33D];
    /* 0x4A8 */ s32 unk_0x4A8;
    /* 0x4AC */ u8 unk_0x4AC[0x5EC - 0x4AC];
    /* 0x5EC */ s32 unk_0x5EC;
    /* 0x5F0 */ u8 unk_0x5F0[0x618 - 0x5F0];
    /* 0x618 */ s32 unk_0x618;
    /* 0x61C */ u8 unk_0x61C[0x79C - 0x61C];
    /* 0x79C */ s32 unk_0x79C;
    /* 0x7A0 */ u8 unk_0x7A0[0x7A8 - 0x7A0];
    /* 0x7A8 */ u8 unk_0x7A8;
    /* 0x7A9 */ u8 unk_0x7A9[0x7C0 - 0x7A9];
    /* 0x7C0 */ u8 unk_0x7C0;
    /* 0x7C1 */ u8 unk_0x7C1[0x7EC - 0x7C1];
    /* 0x7EC */ u8 unk_0x7EC;
} UnkStruct_801914C4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AEC8* lbl_8053AEC8;

u8 fn_80239D38(void);
void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);

#pragma cplusplus on
static inline bool isRemapMode7F(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B)
               ? true
               : false;
}

static inline bool isRemapMode(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B ||
            self->unk_0x4C == UNK_MODE_C)
               ? true
               : false;
}

static inline bool isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8);
    }
    return isRemapMode(lbl_8053AAF8);
}

static inline bool UnkStruct_8053AAF8_IsActive(UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == UNK_MODE_B ? true : self->unk_0x88 == 2;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801914C4(UnkStruct_801914C4* self) {
    if ((!isRemapped() || !fn_802DCD0C(fn_802D6A9C())) && !lbl_8053AAF8->unk_0x94 && !lbl_8053AAF8->unk_0x96 &&
        (!lbl_8053AAF8->unk_0x7F || (!fn_80239D38() && !UnkStruct_8053AAF8_IsActive(lbl_8053AAF8))) &&
        !lbl_80529DEC.unk_0x240 && !lbl_8053AEC8->unk_0x5D) {
        self->unk_0x064 = 0;
        self->unk_0x0C4 = 0;
        self->unk_0x124 = 0;
        self->unk_0x184 = 0;
        self->unk_0x1E4 = 0;
        self->unk_0x244 = 0;
        self->unk_0x2A4 = 0;
        self->unk_0x2C0 = 0;
        self->unk_0x2DC = 0;
        self->unk_0x2FC = 0;
        self->unk_0x31C = 0;
        self->unk_0x33C = 0;
        self->unk_0x4A8 = 0;
        self->unk_0x5EC = 0;
        self->unk_0x618 = 0;
        self->unk_0x79C = 0;
        self->unk_0x7A8 = 0;
        self->unk_0x7C0 = 0;
        self->unk_0x7EC = 0;
    }
    self->unk_0x004++;
}
#pragma cplusplus reset

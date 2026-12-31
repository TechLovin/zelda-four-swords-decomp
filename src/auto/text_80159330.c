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
    /* 0x80 */ u8 unk_0x80[0x14];
    /* 0x94 */ u8 unk_0x94;
    /* 0x95 */ u8 unk_0x95;
    /* 0x96 */ u8 unk_0x96;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80159330 {
    /* 0x00 */ u8 unk_0x00[0xD];
    /* 0x0D */ u8 unk_0x0D;
    /* 0x0E */ u8 unk_0x0E;
} UnkStruct_80159330;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);

#pragma cplusplus on
static inline bool isModeC(UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == UNK_MODE_C;
}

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
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80159330(UnkStruct_80159330* self) {
    bool modeC = isModeC(lbl_8053AAF8);
    if (!modeC) {
        if ((!isRemapped() || !fn_802DCD0C(fn_802D6A9C())) && !lbl_8053AAF8->unk_0x94 && !lbl_8053AAF8->unk_0x96) {
            self->unk_0x0D = 0;
        }
        self->unk_0x0E = 0xFF;
    }
}
#pragma cplusplus reset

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
} UnkStruct_8053AAF8;

typedef struct UnkStruct_802FF0EC UnkStruct_802FF0EC;

typedef struct UnkStruct_8013B618 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ void* unk_0x08; /* J3DDrawBuffer */
    /* 0x0C */ void* unk_0x0C; /* J3DDrawBuffer */
    /* 0x10 */ u8 unk_0x10[0x10];
    /* 0x20 */ UnkStruct_802FF0EC* unk_0x20;
    /* 0x24 */ u8 unk_0x24[0x4];
    /* 0x28 */ void* unk_0x28;
} UnkStruct_8013B618;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_800C1EA4(void* self); /* J3DDrawBuffer::frameInit */
void fn_8013D5D4(void* self);
void fn_802FF0EC(UnkStruct_802FF0EC* self);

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
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8013B618(UnkStruct_8013B618* self) {
    if (isRemapped()) {
        fn_802FF0EC(self->unk_0x20);
    }
    fn_8013D5D4(self->unk_0x28);
    fn_800C1EA4(self->unk_0x08);
    fn_800C1EA4(self->unk_0x0C);
}
#pragma cplusplus reset

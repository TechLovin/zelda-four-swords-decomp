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

typedef struct UnkEmitterManager UnkEmitterManager;

typedef struct UnkStruct_8013DC44 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkEmitterManager* unk_0x0C;
} UnkStruct_8013DC44;

#pragma cplusplus on
extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_800EBEF8(UnkEmitterManager* self, u8 group);
void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);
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
extern "C" void fn_8013DC44(UnkStruct_8013DC44* self) {
    bool enabled = false;

    if (isRemapped() && lbl_8053AAF8->unk_0x4C != UNK_MODE_C) {
        if (!fn_802DCD0C(fn_802D6A9C())) {
            enabled = true;
        }
    } else {
        enabled = true;
    }

    if (enabled) {
        if (lbl_8053AAF8->unk_0x4C != UNK_MODE_B) {
            fn_800EBEF8(self->unk_0x0C, 0);
            fn_800EBEF8(self->unk_0x0C, 1);
            fn_800EBEF8(self->unk_0x0C, 2);
            fn_800EBEF8(self->unk_0x0C, 4);
            fn_800EBEF8(self->unk_0x0C, 5);
            fn_800EBEF8(self->unk_0x0C, 6);
        }
        fn_800EBEF8(self->unk_0x0C, 7);
        fn_800EBEF8(self->unk_0x0C, 8);
    }
    fn_800EBEF8(self->unk_0x0C, 3);
    fn_800EBEF8(self->unk_0x0C, 9);
}
#pragma cplusplus reset

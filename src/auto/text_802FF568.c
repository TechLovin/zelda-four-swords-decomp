// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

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
    /* 0x50 */ u8 unk_0x50[0x7F - 0x50];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x83 - 0x80];
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
} UnkStruct_8053AAF8;

typedef struct UnkEntry_802FF568 {
    /* 0x00 */ s32 mTimer;
    /* 0x04 */ u8 unk_0x04[0x9C - 0x4];
} UnkEntry_802FF568; // size: 0x9C

typedef struct UnkStruct_802FF0EC {
    /* 0x0000 */ u8 unk_0x0000[0x2398];
    /* 0x2398 */ UnkEntry_802FF568 mEntries[0x100];
    /* 0xBF98 */ u8 unk_0xBF98;
    /* 0xBF99 */ u8 unk_0xBF99[0xE461 - 0xBF99];
    /* 0xE461 */ u8 unk_0xE461;
} UnkStruct_802FF0EC;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

u8 fn_8023F264(s32 player);
void fn_802FCE74(UnkStruct_802FF0EC* self);
void fn_802FDDD4(UnkStruct_802FF0EC* self);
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

static inline u32 getPlayerMode(s32 player) {
    return (lbl_8053AAF8->unk_0x83 >> (player * 2)) & 3;
}

extern "C" void fn_802FF568(UnkStruct_802FF0EC* self) {
    fn_802FDDD4(self);
    if (isRemapped() == true) {
        fn_802FCE74(self);
    }
    for (s32 i = 0; i < 0x100; i++) {
        if (self->mEntries[i].mTimer > 0) {
            self->mEntries[i].mTimer--;
        }
    }
    self->unk_0xBF98 = 1;
    self->unk_0xE461 = 1;
    if (lbl_8053AAF8->unk_0x7F == 0) {
        for (s32 i = 0; i < 4; i++) {
            if (fn_8023F264(i) && getPlayerMode(i) == 2) {
                self->unk_0xE461 = 0;
                break;
            }
        }
    }
}

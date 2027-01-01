// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80405B10_Child {
    /* 0x00 */ u8 unk_0x00[0x22];
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x26 - 0x24];
    /* 0x26 */ s16 unk_0x26;
} UnkStruct_80405B10_Child;

typedef struct UnkStruct_80405B10 {
    /* 0x000 */ u8 unk_0x000[0x120];
    /* 0x120 */ UnkStruct_80405B10_Child* unk_0x120;
    /* 0x124 */ UnkStruct_80405B10_Child* unk_0x124;
    /* 0x128 */ u8 unk_0x128[0x340 - 0x128];
    /* 0x340 */ s32 unk_0x340; /* row of the tables below */
    /* 0x344 */ u8 unk_0x344[0x348 - 0x344];
    /* 0x348 */ s32 unk_0x348;
    /* 0x34C */ s32 unk_0x34C; /* cursor position */
    /* 0x350 */ u8 unk_0x350[0x38C - 0x350];
    /* 0x38C */ s32 unk_0x38C; /* flags, 4 bits per row */
    /* 0x390 */ u8 unk_0x390[0x65E - 0x390];
    /* 0x65E */ u8 unk_0x65E;
} UnkStruct_80405B10;

/* The constant tables of the original file */
typedef struct UnkTables_8048C1F8 {
    /* 0x000 */ u8 unk_0x000[0x694];
    /* 0x694 */ s32 unk_0x694[8][3];
    /* 0x6F4 */ u8 unk_0x6F4[0x744 - 0x6F4];
    /* 0x744 */ u8 unk_0x744[8][2]; /* direction that moves the cursor forward */
    /* 0x754 */ u8 unk_0x754[8][2]; /* direction that moves the cursor back */
} UnkTables_8048C1F8;

extern const UnkTables_8048C1F8 lbl_8048C1F8;
extern void* lbl_8053AF80;

void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline int countRowFlags(UnkStruct_80405B10* self) {
    int count = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (self->unk_0x38C & (1 << (self->unk_0x340 * 4 + i))) {
            count++;
        }
    }
    return count;
}

static inline void resetChildren(UnkStruct_80405B10* self) {
    if (self->unk_0x65E == 1) {
        self->unk_0x120->unk_0x22 = 0;
        self->unk_0x120->unk_0x26 = 0;
        self->unk_0x124->unk_0x26 = 0;
        self->unk_0x65E = 0;
    }
}

void fn_80405B10(UnkStruct_80405B10* self, int direction) {
    int count = countRowFlags(self);

    if (count == 1) {
        return;
    }

    if (self->unk_0x34C < count - 1 && direction == lbl_8048C1F8.unk_0x744[self->unk_0x340][self->unk_0x34C]) {
        self->unk_0x34C++;
        self->unk_0x348 = lbl_8048C1F8.unk_0x694[self->unk_0x340][self->unk_0x34C];
        resetChildren(self);
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }

    if (self->unk_0x34C > 0 && direction == lbl_8048C1F8.unk_0x754[self->unk_0x340][self->unk_0x34C - 1]) {
        self->unk_0x34C--;
        self->unk_0x348 = lbl_8048C1F8.unk_0x694[self->unk_0x340][self->unk_0x34C];
        resetChildren(self);
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }
}

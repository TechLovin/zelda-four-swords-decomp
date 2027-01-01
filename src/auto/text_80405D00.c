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
    /* 0x348 */ s32 unk_0x348; /* cursor position */
    /* 0x34C */ s32 unk_0x34C;
    /* 0x350 */ u8 unk_0x350[0x38C - 0x350];
    /* 0x38C */ s32 unk_0x38C; /* flags, 4 bits per row */
    /* 0x390 */ u8 unk_0x390[0x65E - 0x390];
    /* 0x65E */ u8 unk_0x65E;
} UnkStruct_80405B10;

/* Directions that move the cursor forward / back, by row (and position) */
extern const u8 lbl_8048C90C[8][3];
extern const u8 lbl_8048C924[8][3];
extern const u8 lbl_80543880[8]; /* from position 0 to 2 */
extern const u8 lbl_80543888[8]; /* from position 2 to 0 */
extern void* lbl_8053AF80;

void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline int getRow(UnkStruct_80405B10* self) {
    return self->unk_0x340;
}

static inline int getPosition(UnkStruct_80405B10* self) {
    return self->unk_0x348;
}

static inline void resetChildren(UnkStruct_80405B10* self) {
    if (self->unk_0x65E == 1) {
        self->unk_0x120->unk_0x22 = 0;
        self->unk_0x120->unk_0x26 = 0;
        self->unk_0x124->unk_0x26 = 0;
        self->unk_0x65E = 0;
    }
}

void fn_80405D00(UnkStruct_80405B10* self, int direction) {
    int count = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (self->unk_0x38C & (1 << (self->unk_0x340 * 4 + i))) {
            count++;
        }
    }

    if (count == 1) {
        return;
    }

    if ((getRow(self) == 0 || getRow(self) == 1 || getRow(self) == 2 || getRow(self) == 3 || getRow(self) == 4 ||
         getRow(self) == 5 || getRow(self) == 6) &&
        !(self->unk_0x38C & (1 << (getRow(self) * 4 + 1)))) {
        /* The middle position is not available: skip it */
        if (getPosition(self) == 0) {
            if (lbl_80543880[self->unk_0x340] == direction) {
                self->unk_0x348 = 2;
                self->unk_0x34C = self->unk_0x348;
                resetChildren(self);
                fn_80458880(lbl_8053AF80, 0x26, -1);
            }
        } else if (getPosition(self) == 2) {
            if (lbl_80543888[self->unk_0x340] == direction) {
                self->unk_0x348 = 0;
                self->unk_0x34C = self->unk_0x348;
                resetChildren(self);
                fn_80458880(lbl_8053AF80, 0x26, -1);
            }
        }
    } else {
        if (getPosition(self) < count - 1 && direction == lbl_8048C90C[getRow(self)][getPosition(self)]) {
            self->unk_0x348++;
            self->unk_0x34C = self->unk_0x348;
            resetChildren(self);
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }

        if (getPosition(self) > 0 && direction == lbl_8048C924[getRow(self)][getPosition(self) - 1]) {
            self->unk_0x348--;
            self->unk_0x34C = self->unk_0x348;
            resetChildren(self);
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    }
}

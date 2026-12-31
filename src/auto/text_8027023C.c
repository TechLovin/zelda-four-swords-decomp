/* Functions from 0x8027023C to 0x80270360, found by decomp-toolkit. */
#include "common.h"

#define COUNTER_MAX 99999999

typedef struct UnkStruct_8027023C {
    /* 0x0000 */ u8 unk_0x0000[4];
    /* 0x0004 */ s32 unk_0x0004; // index into lbl_80529DEC.unk_0x1F4
    /* 0x0008 */ u8 unk_0x0008[0xC68];
    /* 0x0C70 */ s32 unk_0x0C70; // highest unk_0x0C74 so far
    /* 0x0C74 */ s32 unk_0x0C74;
    /* 0x0C78 */ s32 unk_0x0C78;
    /* 0x0C7C */ s32 unk_0x0C7C;
    /* 0x0C80 */ u8 unk_0x0C80[0x4FC];
    /* 0x117C */ s32 unk_0x117C[8];
    /* 0x119C */ u8 unk_0x119C[4][4];
} UnkStruct_8027023C;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1F4];
    /* 0x1F4 */ s16 unk_0x1F4[8];
    /* 0x204 */ u8 unk_0x204[0x150];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_80529DEC lbl_80529DEC;

void fn_8027023C(UnkStruct_8027023C* self) {
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        self->unk_0x117C[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            self->unk_0x119C[j][i] = 0;
        }
    }
}

void fn_802702A4(UnkStruct_8027023C* self) {
    if (self->unk_0x0C7C < COUNTER_MAX) {
        self->unk_0x0C7C++;
    }
}

void fn_802702C4(UnkStruct_8027023C* self) {
    if (self->unk_0x0C78 < COUNTER_MAX) {
        self->unk_0x0C78++;
    }
}

s32 fn_802702E4(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC74);
}

void fn_802702EC(UnkStruct_8027023C* self) {
    self->unk_0x0C74 = 0;
    lbl_80529DEC.unk_0x1F4[self->unk_0x0004] = 0;
}

s32 fn_80270310(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC70);
}

void fn_80270318(UnkStruct_8027023C* self) {
    self->unk_0x0C74++;
    if (self->unk_0x0C74 >= 9999) {
        self->unk_0x0C74 = 9999;
    }
    if (self->unk_0x0C70 < self->unk_0x0C74) {
        self->unk_0x0C70 = self->unk_0x0C74;
    }
}

s32 fn_80270350(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC64);
}

s32 fn_80270358(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC50);
}


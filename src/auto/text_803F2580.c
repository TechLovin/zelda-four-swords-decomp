/* Functions from 0x803F2580 to 0x803F267C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
} UnkStruct_8053AAF8;

typedef struct UnkStruct_803F2580 {
    /* 0x000 */ u8 unk_0x0[0x1A8];
    /* 0x1A8 */ s32 unk_0x1A8;
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ u8 unk_0x1B0[0x1C4 - 0x1B0];
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
    /* 0x1CC */ u8 unk_0x1CC[0x1D0 - 0x1CC];
    /* 0x1D0 */ s32 unk_0x1D0;
    /* 0x1D4 */ u8 unk_0x1D4[0x240 - 0x1D4];
    /* 0x240 */ s16 unk_0x240;
} UnkStruct_803F2580;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

static inline void setPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 |= (u8)(1 << player);
}

static inline void clearPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 &= ~(u8)(1 << player);
}

static inline void clearPlayerMode(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x83 &= ~(u8)(3 << (player * 2));
}

static inline void setPlayerMode(UnkStruct_8053AAF8* self, s32 player, s32 mode) {
    clearPlayerMode(self, player);
    self->unk_0x83 |= (u8)(mode << (player * 2));
}

void fn_803F2580(UnkStruct_803F2580* self) {
    s32 i;

    self->unk_0x240 = 0;
    self->unk_0x1D0 = 5;
    if (self->unk_0x1A8 == 0) {
        for (i = 0; i < 4; i++) {
            if (i < self->unk_0x1AC + 2) {
                setPlayerBit(lbl_8053AAF8, i);
                setPlayerMode(lbl_8053AAF8, i, 1);
            } else {
                clearPlayerBit(lbl_8053AAF8, i);
                clearPlayerMode(lbl_8053AAF8, i);
            }
        }
    }
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 9;
}

void fn_803F2660(UnkStruct_803F2580* self) {
    self->unk_0x240 = 0;
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 8;
}


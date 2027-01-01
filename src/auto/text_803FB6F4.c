// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x64];
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ u8 unk_0x068[0x140 - 0x68];
    /* 0x140 */ s32 unk_0x140[4];
    /* 0x150 */ u8 unk_0x150[0x23D - 0x150];
    /* 0x23D */ u8 unk_0x23D; /* last selected player count - 2 */
} UnkStruct_80529DEC; /* only the start is known */

/* same object as in text_803FC304.c */
typedef struct UnkStruct_803FB6F4 {
    /* 0x000 */ u8 unk_0x000[0x1A8];
    /* 0x1A8 */ s32 unk_0x1A8;
    /* 0x1AC */ s32 unk_0x1AC; /* selected player count - 2 */
    /* 0x1B0 */ u8 unk_0x1B0[0x1C0 - 0x1B0];
    /* 0x1C0 */ s32 mControllerCount;
    /* 0x1C4 */ s32 mState;
    /* 0x1C8 */ s32 unk_0x1C8; /* previous state */
    /* 0x1CC */ s32 unk_0x1CC;
    /* 0x1D0 */ s32 unk_0x1D0; /* frame counter, wraps at 60 */
    /* 0x1D4 */ u8 unk_0x1D4[0x210 - 0x1D4];
    /* 0x210 */ s32 unk_0x210; /* frame counter, wraps at 30 */
    /* 0x214 */ u8 unk_0x214[0x240 - 0x214];
    /* 0x240 */ s16 unk_0x240; /* frames since the selection moved, 0 after 10 */
    /* 0x242 */ u8 unk_0x242[0x350 - 0x242];
    /* 0x350 */ s32 unk_0x350;
} UnkStruct_803FB6F4;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;

u32 fn_80309A9C(void* self, u32 mask, s32 playerCount);
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
void fn_80403680(UnkStruct_80529DEC* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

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

void fn_803FB6F4(UnkStruct_803FB6F4* self) {
    s32 i;

    if (self->unk_0x240 != 0) {
        self->unk_0x240++;
        if (self->unk_0x240 > 10) {
            self->unk_0x240 = 0;
        }
    }

    self->unk_0x210++;
    if (self->unk_0x210 >= 30) {
        self->unk_0x210 = 0;
    }

    if (fn_80309C4C(lbl_8053AD30, 0x1100, 1) != 0) {
        self->unk_0x1A8 = 0;
        lbl_8053AAF8->unk_0x7E = 1;
        if (self->mControllerCount == self->unk_0x1AC + 2) {
            for (i = 0; i < 4; i++) {
                if (i < self->unk_0x1AC + 2) {
                    setPlayerBit(lbl_8053AAF8, i);
                    setPlayerMode(lbl_8053AAF8, i, 1);
                } else {
                    clearPlayerBit(lbl_8053AAF8, i);
                    clearPlayerMode(lbl_8053AAF8, i);
                }
            }
            self->unk_0x1CC = 13;
        }
        self->unk_0x210 = 0;
        self->unk_0x240 = 0;
        self->unk_0x1D0 = 5;
        self->unk_0x1C8 = self->mState;
        self->mState = 2;
        if (self->unk_0x1AC != lbl_80529DEC.unk_0x23D) {
            for (i = 0; i < 4; i++) {
                lbl_80529DEC.unk_0x140[i] = 0;
            }
            lbl_80529DEC.unk_0x064 = -1;
            fn_80403680(&lbl_80529DEC);
        }
        lbl_80529DEC.unk_0x23D = self->unk_0x1AC;
        fn_80458880(lbl_8053AF80, 0xB, -1);
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, 1) != 0) {
        self->unk_0x350 = 2;
        fn_80458880(lbl_8053AF80, 0xC, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 4, 1) != 0) {
        self->unk_0x1AC++;
        if (self->unk_0x1AC >= 3) {
            self->unk_0x1AC = 0;
        }
        self->unk_0x240 = 1;
        self->unk_0x1D0 = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 8, 1) != 0) {
        self->unk_0x1AC--;
        if (self->unk_0x1AC < 0) {
            self->unk_0x1AC = 2;
        }
        self->unk_0x240 = 1;
        self->unk_0x1D0 = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }

    self->unk_0x1D0++;
    if (self->unk_0x1D0 >= 60) {
        self->unk_0x1D0 = 0;
    }
}

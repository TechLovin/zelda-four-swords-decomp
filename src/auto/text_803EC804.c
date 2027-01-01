// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; /* two sets of one bit per player */
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x64];
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ u8 unk_0x068[0x130 - 0x68];
    /* 0x130 */ s32 unk_0x130[4];
    /* 0x140 */ u8 unk_0x140[0x23C - 0x140];
    /* 0x23C */ u8 unk_0x23C; /* last selected player count - 1 */
} UnkStruct_80529DEC; /* only the start is known */

typedef struct UnkStruct_803EC804 {
    /* 0x000 */ u8 unk_0x000[0x1B8];
    /* 0x1B8 */ s32 unk_0x1B8;
    /* 0x1BC */ s32 unk_0x1BC; /* selected player count - 1 */
    /* 0x1C0 */ u8 unk_0x1C0[0x1D0 - 0x1C0];
    /* 0x1D0 */ s32 mControllerCount;
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ s32 unk_0x1D8; /* previous state */
    /* 0x1DC */ s32 unk_0x1DC;
    /* 0x1E0 */ s32 unk_0x1E0; /* frame counter, wraps at 60 */
    /* 0x1E4 */ u8 unk_0x1E4[0x220 - 0x1E4];
    /* 0x220 */ s32 unk_0x220; /* frame counter, wraps at 30 */
    /* 0x224 */ u8 unk_0x224[0x254 - 0x224];
    /* 0x254 */ s16 unk_0x254; /* frames since the selection moved, 0 after 10 */
    /* 0x256 */ u8 unk_0x256[0x360 - 0x256];
    /* 0x360 */ s32 unk_0x360;
} UnkStruct_803EC804;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;

u32 fn_80309A9C(void* self, u32 mask, s32 playerCount);
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
u8 fn_8030A308(void* self, s32 port);
s32 fn_8030AAF4(s32 player);
void fn_80403680(UnkStruct_80529DEC* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline void setPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 |= (u8)(1 << player);
}

static inline void clearPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 &= ~(u8)(1 << player);
}

static inline void setPlayerHighBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 |= (u8)(1 << (player + 4));
}

static inline void clearPlayerHighBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 &= ~(u8)(1 << (player + 4));
}

static inline void clearPlayerMode(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x83 &= ~(u8)(3 << (player * 2));
}

static inline void setPlayerMode(UnkStruct_8053AAF8* self, s32 player, s32 mode) {
    clearPlayerMode(self, player);
    self->unk_0x83 |= (u8)(mode << (player * 2));
}

void fn_803EC804(UnkStruct_803EC804* self) {
    s32 i;

    if (self->unk_0x254 != 0) {
        self->unk_0x254++;
        if (self->unk_0x254 > 10) {
            self->unk_0x254 = 0;
        }
    }

    self->unk_0x220++;
    if (self->unk_0x220 >= 30) {
        self->unk_0x220 = 0;
    }

    if (fn_80309C4C(lbl_8053AD30, 0x1100, 1) != 0) {
        if (self->unk_0x1BC == 0) {
            self->unk_0x1B8 = 1;
            lbl_8053AAF8->unk_0x7E = 0;
            setPlayerHighBit(lbl_8053AAF8, 0);
            clearPlayerHighBit(lbl_8053AAF8, 1);
            clearPlayerHighBit(lbl_8053AAF8, 2);
            clearPlayerHighBit(lbl_8053AAF8, 3);
            setPlayerBit(lbl_8053AAF8, 0);
            clearPlayerBit(lbl_8053AAF8, 1);
            clearPlayerBit(lbl_8053AAF8, 2);
            clearPlayerBit(lbl_8053AAF8, 3);
            if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0))) {
                setPlayerMode(lbl_8053AAF8, 0, 1);
            } else {
                setPlayerMode(lbl_8053AAF8, 0, 2);
            }
            clearPlayerMode(lbl_8053AAF8, 1);
            clearPlayerMode(lbl_8053AAF8, 2);
            clearPlayerMode(lbl_8053AAF8, 3);
            self->unk_0x1DC = 15;
            self->unk_0x220 = 0;
            self->unk_0x254 = 0;
            self->unk_0x1E0 = 5;
            self->unk_0x1D8 = self->mState;
            self->mState = 4;
        } else {
            self->unk_0x1B8 = 0;
            lbl_8053AAF8->unk_0x7E = 1;
            if (self->mControllerCount == self->unk_0x1BC + 1) {
                for (i = 0; i < 4; i++) {
                    if (i < self->unk_0x1BC + 1) {
                        setPlayerBit(lbl_8053AAF8, i);
                        setPlayerMode(lbl_8053AAF8, i, 1);
                    } else {
                        clearPlayerBit(lbl_8053AAF8, i);
                        clearPlayerMode(lbl_8053AAF8, i);
                    }
                }
                self->unk_0x1DC = 15;
            }
            self->unk_0x220 = 0;
            self->unk_0x254 = 0;
            self->unk_0x1E0 = 5;
            self->unk_0x1D8 = self->mState;
            self->mState = 4;
            if (self->unk_0x1BC != lbl_80529DEC.unk_0x23C) {
                for (i = 0; i < 4; i++) {
                    lbl_80529DEC.unk_0x130[i] = 0;
                }
                lbl_80529DEC.unk_0x064 = -1;
            }
        }
        if (self->unk_0x1BC != lbl_80529DEC.unk_0x23C) {
            fn_80403680(&lbl_80529DEC);
        }
        lbl_80529DEC.unk_0x23C = self->unk_0x1BC;
        fn_80458880(lbl_8053AF80, 0xB, -1);
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, 1) != 0) {
        self->unk_0x360 = 2;
        fn_80458880(lbl_8053AF80, 0xC, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 4, 1) != 0) {
        self->unk_0x1BC++;
        if (self->unk_0x1BC >= 4) {
            self->unk_0x1BC = 0;
        }
        self->unk_0x254 = 1;
        self->unk_0x1E0 = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 8, 1) != 0) {
        self->unk_0x1BC--;
        if (self->unk_0x1BC < 0) {
            self->unk_0x1BC = 3;
        }
        self->unk_0x254 = 1;
        self->unk_0x1E0 = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }

    self->unk_0x1E0++;
    if (self->unk_0x1E0 >= 60) {
        self->unk_0x1E0 = 0;
    }
}

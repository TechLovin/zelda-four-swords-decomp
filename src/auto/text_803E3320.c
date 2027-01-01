// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
} UnkStruct_8053AAF8;

typedef struct UnkStruct_803E3320 {
    /* 0x000 */ u8 unk_0x0[0x1B8];
    /* 0x1B8 */ s32 unk_0x1B8;
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ u8 unk_0x1C0[0x1D4 - 0x1C0];
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x1E0 - 0x1DC];
    /* 0x1E0 */ s32 unk_0x1E0;
    /* 0x1E4 */ u8 unk_0x1E4[0x254 - 0x1E4];
    /* 0x254 */ s16 unk_0x254;
} UnkStruct_803E3320;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;

u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 player);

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

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* same object as in text_80322F44.c */
typedef struct UnkActor_80322BC4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x90 - 0x8];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 mPlayer;
    /* 0x240 */ u8 unk_0x240[0x294 - 0x240];
    /* 0x294 */ s32 unk_0x294; /* the chosen item */
    /* 0x298 */ s32 unk_0x298;
} UnkActor_80322BC4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541AD8;
extern const f32 lbl_80541AE8;
extern const f32 lbl_80541AEC; /* 1.0f */
extern const f32 lbl_80541B2C;
extern const f32 lbl_80541B48;
extern const f32 lbl_80541B4C;

u8 fn_80230188(s32 player);
s32 fn_80236228(s32 player);
s32 fn_80237774(s32 player);
s32 fn_8023DE58(s32 player); /* layer */
u8 fn_8023F264(s32 player);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541AEC;
}

void fn_80322BC4(UnkActor_80322BC4* self) {
    s32 items[10];
    s32 rank = 0;
    s32 count = 0;
    f32 chance;

    if (lbl_8053AAF8->unk_0x7E == 0) {
        rank = 4;
    } else if (lbl_8053AAF8->unk_0x7F == 1) {
        s32 own = fn_80236228(self->mPlayer);
        s32 i;

        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) == 1 && self->mLayer == fn_8023DE58(i) && !fn_80230188(i) && own < fn_80236228(i)) {
                rank++;
            }
        }
    } else {
        s32 own = fn_80237774(self->mPlayer);
        s32 i;

        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && self->mLayer == fn_8023DE58(i) && !fn_80230188(i) && own < fn_80237774(i)) {
                rank++;
            }
        }
    }

    if ((self->mParams >> 18) & 1) {
        items[0] = 10;
        count++;
    }
    if ((self->mParams >> 19) & 1) {
        items[count++] = 3;
    }
    if ((self->mParams >> 20) & 1) {
        items[count++] = 4;
    }
    if ((self->mParams >> 21) & 1) {
        items[count++] = 8;
    }
    if ((self->mParams >> 22) & 1) {
        items[count++] = 6;
    }
    if ((self->mParams >> 23) & 1) {
        items[count++] = 5;
    }
    if ((self->mParams >> 24) & 1) {
        items[count++] = 7;
    }
    if ((self->mParams >> 25) & 1) {
        items[count++] = 1;
    }
    if ((self->mParams >> 26) & 1) {
        items[count++] = 9;
    }
    if ((self->mParams >> 4) & 1) {
        items[count++] = 2;
    }

    self->unk_0x294 = items[(s32)(count * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) % count];
    if (self->unk_0x294 != 2) {
        switch (rank) {
            case 0:
                chance = lbl_80541B48;
                break;
            case 1:
                chance = lbl_80541B2C;
                break;
            case 2:
                chance = lbl_80541B4C;
                break;
            case 3:
                chance = lbl_80541AD8;
                break;
            case 4:
                chance = lbl_80541AE8;
                break;
        }
        if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) >= chance) {
            self->unk_0x298 = 2;
        }
    }
    self->mState = 4;
}

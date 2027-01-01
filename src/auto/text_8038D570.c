// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80391A1C {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ s32 mPlayer;
    /* 0x1C */ u8 unk_0x1C[0x40];
} UnkStruct_80391A1C; // size 0x5C

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x44];
    /* 0x044 */ u32 unk_0x44; // time in frames
    /* 0x048 */ u32 unk_0x48; // time limit in seconds
    /* 0x04C */ u8 unk_0x4C[0x24];
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ s32 unk_0x7C;
    /* 0x080 */ u8 unk_0x80[0x64];
    /* 0x0E4 */ u8 unk_0xE4;
    /* 0x0E5 */ u8 unk_0xE5; // one bit per player
    /* 0x0E6 */ u8 unk_0xE6;
    /* 0x0E7 */ u8 unk_0xE7;
    /* 0x0E8 */ u8 unk_0xE8;
    /* 0x0E9 */ u8 unk_0xE9;
    /* 0x0EA */ u8 unk_0xEA; // flag set or cleared when the time is over
    /* 0x0EB */ u8 unk_0xEB;
    /* 0x0EC */ u8 unk_0xEC;
    /* 0x0ED */ u8 unk_0xED;
    /* 0x0EE */ u8 unk_0xEE[0x26];
    /* 0x114 */ UnkStruct_80391A1C* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_8053ACD8[4]; /* per player */
extern void* lbl_8053AD30;
extern UnkStruct_8053AD78* lbl_8053AD78;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
u32 fn_80309D6C(void* self, s32 port, u32 mask);
s32 fn_8030AAF4(s32 player);
void fn_80390EBC(UnkStruct_80391A1C* self);

/* text_80189DEC.c has the same test as an out-of-line function. */
static inline u8 isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

static inline s32 getMinutes(const UnkStruct_8053AD78* self) {
    return (s32)self->unk_0x44 / 3600;
}

/* at least 1 */
static inline s32 getSeconds(const UnkStruct_8053AD78* self) {
    s32 seconds = (s32)self->unk_0x44 / 60 % 60;
    if (seconds == 0) {
        seconds = 1;
    }
    return seconds;
}

static inline void setFlag(u8 flag, u8 set) {
    fn_802D8050(fn_802D6A9C(), flag, set, 0xFF);
}

/* any of the players in unk_0xE5 can close the text */
static inline void closeTextOnButton(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if ((lbl_8053AD78->unk_0xE5 & (1 << i)) && fn_80309D6C(lbl_8053AD30, fn_8030AAF4(i), 0x100) != 0) {
            lbl_8053AD78->unk_0xE4 = 0;
        }
    }
}

void fn_8038D570(void) {
    int i;

    lbl_8053AD78->unk_0xE7 = 0;
    for (i = 0; i < 4; i++) {
        if (isPlayerBitSet(i) == 1) {
            lbl_8053AD78->unk_0x114[i]->mPlayer = i;
            fn_80390EBC(lbl_8053AD78->unk_0x114[i]);
        }
    }

    if (lbl_8053AD78->unk_0xE4) {
        if (lbl_8053AD78->unk_0x7C == 0) {
            for (i = 0; i < 4; i++) {
                if ((lbl_8053AD78->unk_0xE5 & (1 << i)) && fn_80309D6C(lbl_8053AD30, fn_8030AAF4(i), 0x100) != 0) {
                    lbl_8053AD78->unk_0xE4 = 0;
                }
            }
        } else {
            lbl_8053AD78->unk_0x7C--;
            lbl_8053AD78->unk_0x70 -= lbl_8053AD78->unk_0x78;
            if (lbl_8053AD78->unk_0x7C == 0) {
                lbl_8053AD78->unk_0xE4 = 0;
            }
            for (i = 0; i < 4; i++) {
                if ((lbl_8053AD78->unk_0xE5 & (1 << i)) && fn_80309D6C(lbl_8053AD30, fn_8030AAF4(i), 0x100) != 0) {
                    lbl_8053AD78->unk_0xE4 = 0;
                }
            }
        }
    }

    if (lbl_8053AD78->unk_0xE9) {
        UnkStruct_8053AD78* self;

        if (lbl_8053AD78->unk_0xE9 == 1 && lbl_8053AD78->unk_0x44 < 100 * 3600) {
            lbl_8053AD78->unk_0x44++;
        }
        self = lbl_8053AD78;
        if (getMinutes(self) * 60 + getSeconds(self) > self->unk_0x48) {
            if (self->unk_0xEB) {
                if (!fn_802D800C(fn_802D6A9C(), self->unk_0xEA)) {
                    setFlag(lbl_8053AD78->unk_0xEA, TRUE);
                }
            } else if (fn_802D800C(fn_802D6A9C(), self->unk_0xEA) == TRUE) {
                setFlag(lbl_8053AD78->unk_0xEA, FALSE);
            }
        }
    }

    if (lbl_8053AD78->unk_0xED) {
        for (i = 0; i < fn_80138A30(lbl_8053AAF8); i++) {
            lbl_8053ACD8[i] = 1;
        }
    }
    lbl_8053AD78->unk_0xE8 = 0;
}

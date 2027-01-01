// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPane_8040B388 {
    /* 0x00 */ u8 unk_0x00[0x22];
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x2];
    /* 0x26 */ s16 unk_0x26;
} UnkPane_8040B388;

typedef struct UnkPos_8040B388 {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} UnkPos_8040B388;

typedef struct UnkStruct_8040B388 {
    /* 0x000 */ u8 unk_0x000[0x120];
    /* 0x120 */ UnkPane_8040B388* unk_0x120;
    /* 0x124 */ UnkPane_8040B388* unk_0x124;
    /* 0x128 */ u8 unk_0x128[0x150];
    /* 0x278 */ UnkPane_8040B388* unk_0x278[15];
    /* 0x2B4 */ u8 unk_0x2B4[0x8C];
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ u8 unk_0x344[0x4];
    /* 0x348 */ s32 unk_0x348;
    /* 0x34C */ s32 unk_0x34C;
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 unk_0x354[0x40];
    /* 0x394 */ f32 unk_0x394;
    /* 0x398 */ f32 unk_0x398;
    /* 0x39C */ u8 unk_0x39C[0x8C];
    /* 0x428 */ s16 unk_0x428;
    /* 0x42A */ u8 unk_0x42A[0x22E];
    /* 0x658 */ u8 unk_0x658;
    /* 0x659 */ u8 unk_0x659[0x4];
    /* 0x65D */ u8 unk_0x65D;
    /* 0x65E */ u8 unk_0x65E;
} UnkStruct_8040B388;

extern void* lbl_8053AD30;
extern void* lbl_8053AEC4;
extern void* lbl_8053AF80;
extern const UnkPos_8040B388 lbl_8048C95C[8][4];

u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
BOOL fn_8042EBEC(void* self);
BOOL fn_8042EC7C(void* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline BOOL isInRange(s32 value, s32 min, s32 max) {
    return value >= min && value <= max;
}

static inline void hidePanes(UnkStruct_8040B388* self) {
    int i;

    if (!self->unk_0x65D) {
        for (i = 0; i < 15; i++) {
            self->unk_0x278[i]->unk_0x26 = 0;
            self->unk_0x65D = 1;
        }
    }
}

void fn_8040B388(UnkStruct_8040B388* self) {
    s32 i;

    switch (self->unk_0x428) {
        case 0:
            if (fn_8042EC7C(lbl_8053AEC4)) {
                self->unk_0x428 = 1;
                fn_80458880(lbl_8053AF80, 0x57, -1);
            }
            break;
        case 1:
            if (fn_80309C4C(lbl_8053AD30, 0x1300, -1)) {
                if (self->unk_0x340 == 0 || (self->unk_0x340 >= 1 && self->unk_0x340 <= 5) || self->unk_0x340 == 6) {
                    self->unk_0x348 = 2;
                } else {
                    self->unk_0x348 = 1;
                }
                self->unk_0x34C = self->unk_0x348;
                if (self->unk_0x65E == 1) {
                    self->unk_0x120->unk_0x22 = 0;
                    self->unk_0x120->unk_0x26 = 0;
                    self->unk_0x124->unk_0x26 = 0;
                    self->unk_0x65E = 0;
                }
                self->unk_0x394 = lbl_8048C95C[self->unk_0x340][self->unk_0x348].x;
                self->unk_0x398 = lbl_8048C95C[self->unk_0x340][self->unk_0x348].y;
                self->unk_0x428 = 2;
            }
            break;
        case 2:
            if (fn_8042EBEC(lbl_8053AEC4)) {
                self->unk_0x428 = 0;
                if (self->unk_0x658) {
                    self->unk_0x658 = 0;
                    self->unk_0x350 = 0x15;
                } else {
                    if (!self->unk_0x65D) {
                        for (i = 0; i < 15; i++) {
                            self->unk_0x278[i]->unk_0x26 = 0;
                            self->unk_0x65D = 1;
                        }
                    }
                    self->unk_0x350 = 0xF;
                }
            }
            break;
    }
}

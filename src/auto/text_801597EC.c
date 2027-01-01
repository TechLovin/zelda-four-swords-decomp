// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Same class as in text_80159AA0.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 mItem;
    /* 0x238 */ u8 unk_0x238[0x250 - 0x238];
    /* 0x250 */ s32 mPlayer;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x264 - 0x25C];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x274 - 0x268];
    /* 0x274 */ s32 unk_0x274; /* player index */
    /* 0x278 */ u8 unk_0x278[0x294 - 0x278];
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80236C88(s32 index);
void fn_80236DB0(s32 index);
u8 fn_80236ED8(s32 index, s32 arg1);
s32 fn_8023725C(s32 index);
u8 fn_802372F8(s32 index, s32 arg1, s32 arg2);
s32 fn_802373EC(s32 index);

void fn_801597EC(UnkActor* self) {
    s32 item = self->mItem;

    if (self->mItem == 0x10 || self->mItem == 0x11 || self->mItem == 0x12 || self->mItem == 0x16 ||
        self->mItem == 0x17 || self->mItem == 0x18 || self->mItem == 0x19) {
        fn_801F9484(fn_801F856C(), 'KEY0', self->mLayer, &self->mPos, (item - 0x10) + (self->mPlayer << 12) + 0x100, -1, -1);
    } else if (item == 0x13) {
        fn_80236DB0(self->unk_0x274);
    } else if (item == 0x15) {
        fn_80236C88(self->unk_0x274);
    } else if (item == 0x20) {
        fn_801F9484(fn_801F856C(), 'CRTL', self->mLayer, &self->mPos, (self->mPlayer << 16) | 1, -1, -1);
    } else if (item == 0x21) {
        fn_801F9484(fn_801F856C(), 'NIWA', self->mLayer, &self->mPos, (self->mPlayer << 8) | 5, -1, -1);
    } else if (item == 0x22) {
        fn_801F9484(fn_801F856C(), 'BMTY', self->mLayer, &self->mPos, (self->mPlayer << 16) | 5, -1, -1);
    } else if (item == 0x23) {
        fn_801F9484(fn_801F856C(), 'NNJN', self->mLayer, &self->mPos, 0, -1, -1);
    } else if (item == 0x24) {
        fn_801F9484(fn_801F856C(), 'NIWA', self->mLayer, &self->mPos, (self->mPlayer << 8) | 0x1005, -1, -1);
    } else if (item == 0x25) {
        fn_801F9484(fn_801F856C(), 'CRTL', self->mLayer, &self->mPos, (self->mPlayer << 16) | 3, -1, -1);
    } else if (item >= 0x30) {
        if (item == 0x4A) {
            fn_80236ED8(self->unk_0x274, 2);
        } else {
            s32 level = 1;
            s32 weapon = item - 0x2F;

            if (item >= 0x40) {
                weapon = item - 0x3F;
                level = 2;
            }
            if (self->unk_0x264 == 0) {
                if (self->unk_0x254 == 0 && fn_802373EC(self->mPlayer) != 0 && lbl_8053AAF8->unk_0x7F == 1 &&
                    self->unk_0x258 == 0) {
                    self->unk_0x294 = fn_802373EC(self->unk_0x274);
                    self->unk_0x298 = fn_8023725C(self->unk_0x274);
                }
                fn_802372F8(self->mPlayer, weapon, level);
            }
        }
    }
}

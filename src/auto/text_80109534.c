// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* The 'LIMT' actor. */
typedef struct UnkLimt_80109534 {
    /* 0x000 */ u8 pad_0x000[0x11D];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 pad_0x11E[0x24C - 0x11E];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
} UnkLimt_80109534;

typedef struct UnkActor_80109534 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x108 - 0x18];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x2F8 - 0x19C];
    /* 0x2F8 */ u8 unk_0x2F8;
    /* 0x2F9 */ u8 pad_0x2F9[0x30C - 0x2F9];
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ s32 unk_0x310; /* id of the 'LIMT' actor */
    /* 0x314 */ u8 pad_0x314[0x328 - 0x314];
    /* 0x328 */ s32 unk_0x328;
    /* 0x32C */ u8 pad_0x32C[0x358 - 0x32C];
    /* 0x358 */ s32 unk_0x358;
} UnkActor_80109534;

extern const f32 lbl_8053C3FC;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void UnkLimt_set(UnkLimt_80109534* limt, s32 arg1, s32 arg2, f32 arg3) {
    limt->unk_0x250 = arg2;
    limt->unk_0x254 = arg3;
    limt->unk_0x24C = arg1;
}

void fn_80109534(UnkActor_80109534* self) {
    UnkLimt_80109534* limt;
    s32 state;

    if (self->unk_0x310 < 0) {
        self->unk_0x310 = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &self->mPos, 0, -1, -1);
        if (self->unk_0x310 < 0) {
            return;
        }
    }
    limt = fn_801F666C(fn_801F856C(), self->unk_0x310);
    if (limt == NULL) {
        self->unk_0x310 = -1;
        return;
    }
    if (self->unk_0x2F8 != 0 || self->unk_0x328 == 12) {
        limt->unk_0x11D = 1;
    } else {
        limt->unk_0x11D = 0;
    }
    switch (self->unk_0x328) {
        case 12:
            if (self->unk_0x358 < 8) {
                UnkLimt_set(limt, self->unk_0x108 + 2, self->unk_0x198, lbl_8053C3FC);
            } else if (self->unk_0x358 < 12) {
                UnkLimt_set(limt, self->unk_0x108, self->unk_0x198, lbl_8053C3FC);
            } else {
                limt->unk_0x11D = 0;
            }
            break;
        default:
            state = self->unk_0x108;
            if (state != 0) {
                if (state == 4) {
                    UnkLimt_set(limt, state, self->unk_0x198, lbl_8053C3FC);
                } else if (self->unk_0x30C < 45 && self->unk_0x2F8 != 0) {
                    UnkLimt_set(limt, state + 2, self->unk_0x198, lbl_8053C3FC);
                } else {
                    UnkLimt_set(limt, state, self->unk_0x198, lbl_8053C3FC);
                }
            }
            break;
    }
}

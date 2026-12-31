// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* An index that steps through [0, count) and wraps at both ends. */
typedef struct RingIndex {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 reversed;
    /* 0x2 */ u8 count;
    /* 0x3 */ u8 index;
} RingIndex;

typedef struct UnkRoute {
    /* 0x000 */ u8 unk_0x0[0x190];
    /* 0x190 */ u8 current;
} UnkRoute;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x358 - 0x8];
    /* 0x358 */ UnkRoute route;
    /* 0x4E9 */ u8 unk_0x4E9[0x524 - 0x4E9];
    /* 0x524 */ u32 unk_0x524;
    /* 0x528 */ u8 unk_0x528[0x55D - 0x528];
    /* 0x55D */ u8 unk_0x55D;
} UnkActor;

RingIndex* fn_80214244(UnkRoute* route);
/* Collects the indices of the entries on a layer; returns how many there are. */
u8 fn_800FD894(RingIndex* index, s32 layer, u8* out, s32 max);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */

void fn_801C8BC4(UnkActor* self, u8 arg1) {
    if (arg1) {
        u8 indices[0x30];
        s32 count = fn_800FD894(fn_80214244(&self->route), self->mLayer, indices, 0x30);

        if (count <= 3) {
            self->unk_0x55D = 1;
        } else {
            u8 max;

            self->unk_0x55D = fn_801CD664(4) + 1;
            if (self->unk_0x524 & 0x100) {
                self->unk_0x55D++;
            }
            max = count - 2;
            if (max >= self->unk_0x55D) {
                max = self->unk_0x55D;
            }
            self->unk_0x55D = max;
        }
    } else {
        self->unk_0x55D = fn_801CD664(12) + 1;
    }
}

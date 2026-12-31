// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8033B9D8 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x26C - 0x24C];
    /* 0x26C */ s32 unk_0x26C; /* lowest value among the 'FLYO' actors */
    /* 0x270 */ u8 unk_0x270[0x274 - 0x270];
    /* 0x274 */ s32 unk_0x274; /* difference to the next lower value */
    /* 0x278 */ u8 unk_0x278;  /* this actor has the lowest value */
} UnkActor_8033B9D8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */

static inline s32 getOrder(const UnkActor_8033B9D8* actor) {
    if (actor->unk_0x230 == 0 || actor->unk_0x230 == 4) {
        return actor->unk_0x248;
    }
    return 0xFFF;
}

void fn_8033B9D8(UnkActor_8033B9D8* self) {
    s32 id = -1;
    s32 previous = 0;

    while (TRUE) {
        UnkActor_8033B9D8* other;
        s32 order;

        id = fn_801F78F4(fn_801F856C(), 'FLYO', id);
        if (id < 0) {
            break;
        }
        other = fn_801F666C(fn_801F856C(), id);
        if (other != NULL) {
            order = getOrder(other);
            if (order < self->unk_0x26C) {
                self->unk_0x26C = order;
            }
            if (previous < order && order < self->unk_0x244) {
                previous = order;
            }
        }
    }
    if (self->unk_0x26C == self->unk_0x244) {
        self->unk_0x278 = 1;
    }
    if (previous != 0) {
        self->unk_0x274 = self->unk_0x244 - previous;
    }
}

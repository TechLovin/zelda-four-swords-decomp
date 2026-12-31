// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkTarget_80178D24 {
    /* 0x000 */ u8 unk_0x0[0x108];
    /* 0x108 */ s32 unk_0x108;
} UnkTarget_80178D24;

typedef struct UnkActor_80178D24 {
    /* 0x000 */ u8 unk_0x0[0x94];
    /* 0x094 */ u16 mState;
    /* 0x096 */ u8 unk_0x96[0x19A];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x4];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x8];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x20];
    /* 0x268 */ s32 mTargetId;
    /* 0x26C */ u8 unk_0x26C[0x78];
    /* 0x2E4 */ u8 unk_0x2E4;
} UnkActor_80178D24;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

#pragma exceptions on
void fn_80178D24(UnkActor_80178D24* self) {
    u16 state = self->mState;

    if (!state || state == 4 || state == 5 || state == 1 || state == 2 || state == 3) {
        s32 id = self->mTargetId;

        if (id >= 0) {
            UnkTarget_80178D24* target = fn_801F666C(fn_801F856C(), id);

            if (target != NULL) {
                self->mTargetId = -1;
                target->unk_0x108 = 0;
            }
        }
    }
    self->unk_0x238 = 0;
    self->unk_0x2E4 = 0;
    self->unk_0x244 = 0;
    self->unk_0x230 = 8;
}
#pragma exceptions reset

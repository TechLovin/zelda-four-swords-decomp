// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x58];
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ u8 unk_0x70[0xA4];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x80];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0xAC];
    /* 0x248 */ s32 mState; /* set by fn_801B91A8 */
} UnkActor;

extern const f32 lbl_8053EB20; /* 0.0f */

void fn_801F31C4(UnkActor* actor, Rect* rect);
void fn_802397B4(Rect* rect, s32 arg1, s32 arg2);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
void fn_80236074(s32 index, s32 arg1, u8 arg2);

static inline u8 isState1To3(UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 1:
            result = TRUE;
            break;
        case 2:
        case 3:
            result = TRUE;
            break;
    }
    return result;
}

u8 fn_801B83F4(UnkActor* self) {
    u8 result = 0;

    if (self->unk_0x60.right - self->unk_0x60.left > lbl_8053EB20 &&
        self->unk_0x60.bottom - self->unk_0x60.top > lbl_8053EB20) {
        if (isState1To3(self)) {
            Rect rect;

            fn_801F31C4(self, &rect);
            fn_802397B4(&rect, self->unk_0x4, self->unk_0x198);
        } else {
            result = fn_801F2B7C(self, self->unk_0x114, -1, 1);
            if (result && self->mState == 5) {
                s32 i;

                for (i = 0; i < 4; i++) {
                    if (result & (1 << i)) {
                        fn_80236074(i, 100, 0);
                    }
                }
            }
        }
    }
    return result;
}

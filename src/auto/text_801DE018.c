// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2; // size: 0x8

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x248 - 0x14];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_801D9C58
} UnkActor;

extern const f32 lbl_8053F3A4; // -40.0f
extern const f32 lbl_8053F3A8;
extern const f32 lbl_8053F3AC;
extern const f32 lbl_8053F3B0;

void fn_801D9C58(UnkActor* self, u32 state);
s32 fn_8023AA18(const UnkRect* rect, s32 layer, UnkVec2* outPos);
s32 fn_8023AC74(UnkRect* rect, s32 layer, UnkVec2* outPos);
s32 fn_8023AD54(UnkRect* rect, s32 layer, UnkVec2* outPos);
s32 fn_8023AE34(UnkRect* rect, s32 layer, UnkVec2* outPos);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline u8 UnkActor_isInState4_6_7(UnkActor* self) {
    u8 result = FALSE;

    switch (self->unk_0x248) {
    case 4:
    case 6:
    case 7:
        result = TRUE;
        break;
    }
    return result;
}

s32 fn_801DE018(UnkActor* self) {
    s32 touched = FALSE;

    if (UnkActor_isInState4_6_7(self)) {
        UnkRect rect;
        UnkVec2 pos;
        s32 hit;

        UnkRect_set(&rect, lbl_8053F3A4 + self->mPosX, lbl_8053F3A8 + self->mPosY, lbl_8053F3AC + self->mPosX,
                    lbl_8053F3B0 + self->mPosY);
        hit = fn_8023AE34(&rect, self->mLayer, &pos);
        if (hit < 0) {
            hit = fn_8023AA18(&rect, self->mLayer, &pos);
            if (hit < 0) {
                hit = fn_8023AC74(&rect, self->mLayer, &pos);
                if (hit < 0) {
                    hit = fn_8023AD54(&rect, self->mLayer, &pos);
                }
            }
        }
        if (hit >= 0) {
            fn_801D9C58(self, 5);
            touched = TRUE;
        }
    }
    return touched;
}

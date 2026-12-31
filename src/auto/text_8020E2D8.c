// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} UnkRect;

typedef struct {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x1B0];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 mState; /* set by fn_8020ED5C */
    /* 0x24C */ u8 unk_0x24C[0x34];
    /* 0x280 */ s32 unk_0x280;
} UnkActor;

extern const f32 lbl_8053FA28;
extern const f32 lbl_8053FA2C; /* 0.0f */
extern const f32 lbl_8053FA34;
extern const f32 lbl_8053FA38;
extern const f32 lbl_8053FA3C;
extern const f32 lbl_8053FA40;
extern const f32 lbl_8053FA44;
extern const f32 lbl_8053FA48;
extern const f32 lbl_8053FA4C;
extern const f32 lbl_8053FA50;
extern const f32 lbl_8053FA54;

void fn_801CE4BC(UnkActor* self);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void UnkRect_copy(UnkRect* dst, const UnkRect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

void fn_8020E2D8(UnkActor* self) {
    if (self->mState != 4) {
        fn_801CE4BC(self);
        if (self->mRect.right - self->mRect.left > lbl_8053FA2C && self->mRect.bottom - self->mRect.top > lbl_8053FA2C) {
            switch (self->unk_0x280) {
                case 2:
                    UnkRect_set(&self->mRect, lbl_8053FA34, lbl_8053FA38, lbl_8053FA3C, lbl_8053FA40);
                    break;
                case 3:
                    UnkRect_set(&self->mRect, lbl_8053FA38, lbl_8053FA44, lbl_8053FA48, lbl_8053FA40);
                    break;
                case 4:
                    UnkRect_set(&self->mRect, lbl_8053FA38, lbl_8053FA4C, lbl_8053FA28, lbl_8053FA40);
                    break;
                case 5:
                    UnkRect_set(&self->mRect, lbl_8053FA50, lbl_8053FA54, lbl_8053FA3C, lbl_8053FA40);
                    break;
            }
            if (self->mFlags & 0x8000) {
                f32 left = self->mRect.left;

                self->mRect.left = -self->mRect.right;
                self->mRect.right = -left;
            }
            UnkRect_copy(&self->unk_0x070, &self->mRect);
        }
    }
}

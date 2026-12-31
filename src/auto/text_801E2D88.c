// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct UnkActor_801E2D88 {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ u8 unk_0x80[0x248 - 0x80];
    /* 0x248 */ s32 unk_0x248; /* state */
} UnkActor_801E2D88;

extern const f32 lbl_8053F4D0; /* 8.0f */
extern const f32 lbl_8053F4D8;
extern const f32 lbl_8053F4E0;
extern const f32 lbl_8053F4EC;
extern const f32 lbl_8053F4F0;
extern const f32 lbl_8053F4F4;
extern const f32 lbl_8053F4F8;
extern const f32 lbl_8053F4FC;
extern const f32 lbl_8053F500;
extern const f32 lbl_8053F504;

u8 fn_801D0DD4(UnkActor_801E2D88* self);
u8 fn_801E1DB4(UnkActor_801E2D88* self);

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

void fn_801E2D88(UnkActor_801E2D88* self) {
    switch (self->unk_0x248) {
        case 0:
        case 14:
            Rect_set(&self->unk_0x60, lbl_8053F4E0, lbl_8053F4E0, lbl_8053F4D8, lbl_8053F4D8);
            Rect_copy(&self->unk_0x70, &self->unk_0x60);
            break;
        case 12:
            Rect_set(&self->unk_0x60, lbl_8053F4EC, lbl_8053F4EC, lbl_8053F4D0, lbl_8053F4D0);
            Rect_set(&self->unk_0x70, lbl_8053F4EC, lbl_8053F4F0, lbl_8053F4D0, lbl_8053F4D0);
            break;
        default:
            if (fn_801E1DB4(self)) {
                Rect_set(&self->unk_0x60, lbl_8053F4F4, lbl_8053F4F8, lbl_8053F4FC, lbl_8053F500);
            } else {
                Rect_set(&self->unk_0x60, lbl_8053F4EC, lbl_8053F504, lbl_8053F4D0, lbl_8053F500);
            }
            if (fn_801D0DD4(self)) {
                self->unk_0x60.top += lbl_8053F500;
                self->unk_0x60.bottom += lbl_8053F500;
            }
            Rect_copy(&self->unk_0x70, &self->unk_0x60);
            break;
    }
}

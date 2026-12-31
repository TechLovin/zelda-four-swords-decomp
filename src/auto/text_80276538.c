/* Functions from 0x80276538 to 0x80277104, found by decomp-toolkit. */
#include "common.h"

typedef struct Rect_80276538 {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
} Rect_80276538;

typedef struct UnkActor_80276538 {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ f32 x;
    /* 0x00C */ f32 y;
    /* 0x010 */ f32 z;
    /* 0x014 */ u8 unk_0x14[0x4AC];
    /* 0x4C0 */ Rect_80276538 unk_0x4C0;
    /* 0x4D0 */ Rect_80276538 unk_0x4D0;
} UnkActor_80276538;

extern const f32 lbl_805402E0;
extern const f32 lbl_805402E4;
extern const f32 lbl_805402E8;

static inline void setRect(Rect_80276538* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_80276538(UnkActor_80276538* self) {
    setRect(&self->unk_0x4C0, self->x - 7.0f, self->y - 7.0f, self->x + 7.0f, self->y + 7.0f);
    setRect(&self->unk_0x4D0, -15.0f, -15.0f, 15.0f, 15.0f);
    self->unk_0x4D0.left += self->x;
    self->unk_0x4D0.top += self->y;
    self->unk_0x4D0.right += self->x;
    self->unk_0x4D0.bottom += self->y;
}

void fn_80277100(void) {

}

/* Functions from 0x80276538 to 0x80277104, found by decomp-toolkit. */
#include "common.h"

typedef struct Rect_80276538 {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
} Rect_80276538;

typedef struct Vec3f_80276538 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f_80276538;

typedef struct UnkActor_80276538 {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ f32 x;
    /* 0x00C */ f32 y;
    /* 0x010 */ f32 z;
    /* 0x014 */ u8 unk_0x14[0x30C - 0x14];
    /* 0x30C */ Vec3f_80276538 unk_0x30C;
    /* 0x318 */ u8 unk_0x318[0x3DC - 0x318];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0x3F0 - 0x3E0];
    /* 0x3F0 */ s32 unk_0x3F0;
    /* 0x3F4 */ u8 unk_0x3F4[0x4A0 - 0x3F4];
    /* 0x4A0 */ Rect_80276538 unk_0x4A0;
    /* 0x4B0 */ Rect_80276538 unk_0x4B0;
    /* 0x4C0 */ Rect_80276538 unk_0x4C0;
    /* 0x4D0 */ Rect_80276538 unk_0x4D0;
} UnkActor_80276538;

static inline void setRect(Rect_80276538* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void Vec3f_set(Vec3f_80276538* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f_80276538* self, const Vec3f_80276538* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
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

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkStruct_804AA8E8 {
    /* 0x00 */ u8 unk_0x00[0x24];
} UnkStruct_804AA8E8; // size 0x24

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10_0x20 {
    /* 0x0000 */ u8 unk_0x0000[0x235C];
    /* 0x235C */ u8 unk_0x235C[4];
    /* 0x2360 */ u8 unk_0x2360[4];
} UnkStruct_8053AB10_0x20;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_0x20* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkView_8030E5BC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ Mtx mViewMtx;
    /* 0x034 */ u8 unk_0x034[0x154 - 0x34];
    /* 0x154 */ UnkRect unk_0x154;
    /* 0x164 */ u8 unk_0x164[0x174 - 0x164];
    /* 0x174 */ s32 unk_0x174; /* index into lbl_804AA8E8 */
    /* 0x178 */ u8 unk_0x178;
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A;
    /* 0x17B */ u8 unk_0x17B;
    /* 0x17C */ u8 unk_0x17C;
    /* 0x17D */ u8 unk_0x17D;
    /* 0x17E */ u8 unk_0x17E;
    /* 0x180 */ UnkRect unk_0x180; /* view used once if unk_0x17E is set */
    /* 0x190 */ UnkRect unk_0x190;
    /* 0x1A0 */ UnkRect unk_0x1A0; /* view at the end of the transition */
    /* 0x1B0 */ f32 unk_0x1B0;     /* distance at the end of the transition */
    /* 0x1B4 */ UnkRect unk_0x1B4;
    /* 0x1C4 */ u8 unk_0x1C4[0x1E8 - 0x1C4];
    /* 0x1E8 */ u8 unk_0x1E8;  /* in a transition */
    /* 0x1EC */ s32 unk_0x1EC; /* frames left in the transition */
    /* 0x1F0 */ u8 unk_0x1F0[0x7F0 - 0x1F0];
    /* 0x7F0 */ s32 unk_0x7F0; /* number of positions in unk_0x1F0 */
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6[0x840 - 0x7F6];
    /* 0x840 */ u8 unk_0x840;
    /* 0x841 */ u8 unk_0x841[0x858 - 0x841];
    /* 0x858 */ f32 unk_0x858; /* screen width / view width */
} UnkView_8030E5BC;

extern UnkStruct_804AA8E8 lbl_804AA8E8[];
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AF80;
extern const f32 lbl_805416C8; /* 0.0f */
extern const f32 lbl_805416D8; /* 1.0f */
extern const f32 lbl_805416E8; /* 0.5f */
extern const f32 lbl_80541714;
extern const f32 lbl_80541720;

void* fn_802D6A9C(void);
void fn_802DCDF4(void* scene);
void fn_8030CB10(UnkView_8030E5BC* self, const UnkRect* rect, f32 distance);
void fn_8030CD18(UnkView_8030E5BC* self, const UnkRect* bounds, const UnkStruct_804AA8E8* params, UnkRect* arg3,
                 UnkRect* view, f32* distance);
void fn_80459624(void* self, Vec3f* pos, Mtx mtx, s32 index);

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x + *(const __vec2x32float__*)&b->x;
    dst->z = a->z + b->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline void UnkRect_copy(UnkRect* dst, const UnkRect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

/* three times the size, same center */
static inline void UnkRect_expand(UnkRect* self) {
    f32 height;
    f32 width;

    width = self->right - self->left;
    height = self->bottom - self->top;
    self->left -= width;
    self->top -= height;
    self->right += width;
    self->bottom += height;
}

static inline void clearPlayerFlag(int i) {
    UnkStruct_8053AB10_0x20* state = lbl_8053AB10->unk_0x20;

    if (state->unk_0x235C[i] != 0) {
        state->unk_0x2360[i] = 0;
    }
}

/* same body as fn_8030C85C */
static inline void UnkView_endTransition(UnkView_8030E5BC* self) {
    int i;

    self->unk_0x1E8 = 0;

    for (i = 0; i < 4; i++) {
        clearPlayerFlag(i);
    }

    fn_802DCDF4(fn_802D6A9C());

    self->unk_0x154.left = self->unk_0x190.left;
    self->unk_0x154.top = self->unk_0x190.top;
    self->unk_0x154.right = self->unk_0x190.right;
    self->unk_0x154.bottom = self->unk_0x190.bottom;
    self->unk_0x1B4.left = self->unk_0x1B4.top = lbl_805416C8;
    self->unk_0x1B4.right = self->unk_0x1B4.bottom = lbl_805416C8;
}

void fn_8030E154(UnkView_8030E5BC* self) {
    UnkRect view;
    UnkRect bounds;
    Vec3f center;
    Vec3f topLeft;
    Vec3f topRight;
    f32 distance;

    UnkRect_copy(&bounds, &self->unk_0x154);

    if (lbl_8053AAF8->unk_0x7E != 0) {
        if (self->unk_0x179 != 0) {
            self->unk_0x174 = 3;
        } else {
            self->unk_0x174 = 1;
        }
    } else if (self->unk_0x179 != 0) {
        self->unk_0x174 = 3;
    } else if (self->unk_0x17A != 0) {
        self->unk_0x174 = 6;
    } else if (self->unk_0x178 != 0) {
        self->unk_0x174 = 2;
    } else if (self->unk_0x17B != 0) {
        self->unk_0x174 = 5;
    } else if (self->unk_0x7F0 == 0) {
        self->unk_0x174 = 4;
    } else {
        self->unk_0x174 = 0;
    }

    self->unk_0x179 = 0;
    self->unk_0x178 = 0;
    self->unk_0x17A = 0;
    self->unk_0x17B = 0;

    if (lbl_805416C8 == self->unk_0x1B4.left && lbl_805416C8 == self->unk_0x1B4.top &&
        lbl_805416C8 == self->unk_0x1B4.right && lbl_805416C8 == self->unk_0x1B4.bottom) {
        self->unk_0x7F5 = 0;
    }

    {
        const UnkStruct_804AA8E8* params = &lbl_804AA8E8[self->unk_0x174];

        if (self->unk_0x17C != 0) {
            UnkRect_expand(&bounds);
        }

        if (self->unk_0x17D == 0) {
            fn_8030CD18(self, &bounds, params, &self->unk_0x1B4, &view, &distance);

            if (self->unk_0x1E8 != 0) {
                f32 ratio = self->unk_0x1EC / lbl_80541720;
                f32 endRatio;

                ratio *= ratio;
                endRatio = lbl_805416D8 - ratio;
                view.left = ratio * view.left + endRatio * self->unk_0x1A0.left;
                view.top = ratio * view.top + endRatio * self->unk_0x1A0.top;
                view.right = ratio * view.right + endRatio * self->unk_0x1A0.right;
                view.bottom = ratio * view.bottom + endRatio * self->unk_0x1A0.bottom;
                distance = ratio * distance + endRatio * self->unk_0x1B0;

                if (self->unk_0x1EC == 0) {
                    UnkView_endTransition(self);
                } else {
                    self->unk_0x1EC--;
                }
            }

            if (self->unk_0x17E != 0) {
                self->unk_0x1B4.left = self->unk_0x1B4.top = lbl_805416C8;
                self->unk_0x1B4.right = self->unk_0x1B4.bottom = lbl_805416C8;
                UnkRect_copy(&view, &self->unk_0x180);
                distance = lbl_805416E8 * (view.top + view.bottom) + lbl_80541714;
                self->unk_0x17E = 0;
            }

            fn_8030CB10(self, &view, distance);
            self->unk_0x858 = getFbWidth(lbl_8053A980) / (view.right - view.left);

            Vec3f_set(&topLeft, view.left, view.top, distance);
            Vec3f_set(&topRight, view.right, view.top, distance);
            Vec3f_add(&center, &topLeft, &topRight);
            Vec3f_scale(&center, lbl_805416E8);
            fn_80459624(lbl_8053AF80, &center, self->mViewMtx, 0);
        }
    }

    self->unk_0x7F0 = 0;
    self->unk_0x7F4 = 0;
    self->unk_0x7F5 = 0;
    self->unk_0x840 = 0;
    self->unk_0x17C = 0;
    self->unk_0x17D = 0;
}

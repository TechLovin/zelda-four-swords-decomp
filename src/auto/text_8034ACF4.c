// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkActor_8034ACF4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x260 - 0x18];
    /* 0x260 */ s32 unk_0x260[4]; /* side each player came from */
    /* 0x270 */ u8 unk_0x270[0x288 - 0x270];
    /* 0x288 */ u8 unk_0x288[4]; /* mPlayerPos is set */
    /* 0x28C */ u8 unk_0x28C[0x290 - 0x28C];
    /* 0x290 */ Vec3f mPlayerPos[4];
} UnkActor_8034ACF4;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_80542518;          // 1.0f
extern const f32 lbl_80542538;          // 9.0f
extern const f32 lbl_8054253C;          // -7.0f
extern const f32 lbl_80542540;          // 103.0f
extern const f32 lbl_80542544;          // 87.0f
extern const f32 lbl_80542548;          // -2.0f
extern const f32 lbl_8054254C;          // 0.0f
extern const f32 lbl_80542550;          // 5.0f
extern const f32 lbl_80542554;          // 2.0f

s32 fn_802314D8(s32 index, const Vec3f* pos);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023EA28(s32 player);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 messageIndex, s32 player, s32 arg3);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    f32 z;
    __vec2x32float__ xy;

    xy = *(const __vec2x32float__*)&src->x;
    z = src->z;
    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u8 isNearGround(const Vec3f* pos) {
    return pos->z <= lbl_80542518;
}

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->left += x;
    rect->top += y;
    rect->right += x;
    rect->bottom += y;
}

static inline u8 UnkRect_containsPos(const UnkRect* rect, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= rect->left && pos->y >= rect->top && pos->x < rect->right && pos->y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

static inline void getArea(const UnkActor_8034ACF4* self, UnkRect* rect) {
    UnkRect area;
    f32 y;
    f32 x;

    UnkRect_set(&area, lbl_80542538, lbl_8054253C, lbl_80542540, lbl_80542544);
    *rect = area;
    x = self->mPos.x;
    y = self->mPos.y;
    UnkRect_move(rect, x, y);
}

static inline void pushPlayer(s32 player, const Vec3f* velocity) {
    Vec3f push;

    Vec3f_copy(&push, velocity);
    fn_802314D8(player, &push);
}

void fn_8034ACF4(UnkActor_8034ACF4* self) {
    UnkRect rect;
    s32 i;

    getArea(self, &rect);
    for (i = 0; i < 4; i++) {
        Vec3f newPos;
        Vec3f pos;
        Vec3f velocity;

        if (fn_8023EA28(i) == 1) {
            self->unk_0x288[i] = 1;
            Vec3f_copy(&self->mPlayerPos[i], fn_8023E724(i));
        } else if (self->unk_0x288[i] == 1) {
            Vec3f_copy(&newPos, fn_8023E724(i));
            if (newPos.x > self->mPlayerPos[i].x) {
                self->unk_0x260[i] = 0;
            } else if (newPos.x < self->mPlayerPos[i].x) {
                self->unk_0x260[i] = 1;
            } else if (newPos.y > self->mPlayerPos[i].y) {
                self->unk_0x260[i] = 2;
            } else {
                self->unk_0x260[i] = 3;
            }
            self->unk_0x288[i] = 0;
        }

        Vec3f_copy(&pos, fn_8023E724(i));
        if (pos.z <= lbl_80542518 && UnkRect_containsPos(&rect, &pos) == TRUE) {
            fn_8043D67C(lbl_8053AED0, 0x410, 0, 0);
            switch (self->unk_0x260[i]) {
                case 0:
                    Vec3f_set(&velocity, lbl_80542548, lbl_8054254C, lbl_80542550);
                    break;
                case 1:
                    Vec3f_set(&velocity, lbl_80542554, lbl_8054254C, lbl_80542550);
                    break;
                case 2:
                    Vec3f_set(&velocity, lbl_8054254C, lbl_80542548, lbl_80542550);
                    break;
                case 3:
                    Vec3f_set(&velocity, lbl_8054254C, lbl_80542554, lbl_80542550);
                    break;
            }
            pushPlayer(i, &velocity);
        }
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x114 - 0x70];
    /* 0x114 */ s32 unk_0x114;
} UnkActor;

extern const f32 lbl_8053F2E4; // 0.0f

void fn_801CD0D0(const Vec3f* pos, Vec3f* result);
u8 fn_801F2740(UnkActor* self, s32 player); /* mask of the players touching the actor */
void fn_801F3128(UnkActor* actor, Vec2f* center);
u8 fn_801F329C(UnkActor* self, s32 player);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

u8 fn_801DB2C8(UnkActor* self) {
    u8 mask = 0;
    s32 i;

    if (self->mRect.right - self->mRect.left > lbl_8053F2E4 && self->mRect.bottom - self->mRect.top > lbl_8053F2E4) {
        mask = fn_801F2740(self, -1);
        if (mask) {
            Vec2f center;

            fn_801F3128(self, &center);
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    Vec2f pos;

                    if (fn_801F329C(self, i)) {
                        Vec3f result;
                        Vec3f worldPos;

                        Vec3f_set(&worldPos, center.x, center.y, lbl_8053F2E4);
                        fn_801CD0D0(&worldPos, &result);
                        Vec2f_set(&pos, result.x, result.y);
                    } else {
                        Vec2f_set(&pos, center.x, center.y);
                    }
                    fn_80238548(i, self->unk_0x114, &pos, 1);
                }
            }
        }
    }
    return mask;
}

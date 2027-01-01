// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80542D18; /* 512.0f, room width */
extern const f32 lbl_80542D1C; /* 1.0f / 512.0f */
extern const f32 lbl_80542D20; /* 384.0f, room height */
extern const f32 lbl_80542D24; /* 16.0f, tile size */
extern const f32 lbl_80542D28; /* 0.0f */

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
u8 fn_802DEBA0(void);
s32 fn_802F9908(void* self, s32 layer, s32 index);

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline u16 getTile(s32 layer, UnkVec2_80226AE0* pos) {
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer, fn_80226BC4(pos, layer)) & 0x3FF;
}

void fn_8036D924(UnkActor* self) {
    s32 x;
    u16 tile;
    s32 y;
    s32 i;
    s32 j;

    if (!fn_802DEBA0()) {
        f32 left = 512.0f * (s32)(self->mPos.x / 512.0f);
        f32 top = 384.0f * (s32)(self->mPos.y / 384.0f);

        for (i = 0; i < 24; i++) {
            y = 16.0f * i + top;
            for (j = 0; j < 32; j++) {
                UnkVec2_80226AE0 tilePos;

                x = 16.0f * j + left;
                Vec2_set(&tilePos, x, y);
                tile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, fn_80226BC4(&tilePos, self->mLayer)) & 0x3FF;
                if (tile == 0x1E1 || tile == 0x1E2 || tile == 0x1F1 || tile == 0x1F2) {
                    Vec3f pos;

                    Vec3f_set(&pos, x, y, 0.0f);
                    fn_801F9484(fn_801F856C(), 'LEAF', self->mLayer, &pos, tile, -1, -1);
                }
            }
        }
    }
}

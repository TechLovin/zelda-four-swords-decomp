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

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f mBox; // relative to the position
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ s32 mPlayer;
    /* 0x094 */ u8 unk_0x094[0x198 - 0x94];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x261 - 0x19C];
    /* 0x261 */ u8 unk_0x261;
} UnkActor;

extern const f32 lbl_8053D8A8;
extern const f32 lbl_8053D8C0; // 4.0f

s32 fn_8022CAF8(s32 player);
void fn_8022CC20(s32 player);
BOOL fn_8022E23C(s32 player, s32 id);
u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_8022F514(s32 player);
u8 fn_80235580(s32 player);
u8 fn_8023B0F4(s32 player, const Box2f* box, s32 layer, f32 arg3, u8 arg4);
void fn_8023DFF4(s32 player, const Vec3f* offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023EA28(s32 player);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma cplusplus on
static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}
#pragma cplusplus reset

#pragma cplusplus on
struct Vec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    Vec2(const Vec3f& v) {
        x = v.x;
        y = v.y;
    }

    Vec2& sub(f32 dx, f32 dy) {
        x -= dx;
        y -= dy;
        return *this;
    }
}; // size 0x8
#pragma cplusplus reset

static inline void Box2f_move(Box2f* box, f32 x, f32 y) {
    box->minX += x;
    box->minY += y;
    box->maxX += x;
    box->maxY += y;
}

static inline void Box2f_setMoved(Box2f* box, const Box2f* src, f32 x, f32 y) {
    box->minX = src->minX;
    box->minY = src->minY;
    box->maxX = src->maxX;
    box->maxY = src->maxY;
    Box2f_move(box, x, y);
}

static inline void Box2f_expand(Box2f* box, f32 amount) {
    box->minX -= amount;
    box->minY -= amount;
    box->maxX += amount;
    box->maxY += amount;
}

s32 fn_80168C38(UnkActor* self) {
    Box2f box;
    Vec3f offset;
    Vec2f delta;
    Vec3f* playerPos;
    s32 found;
    s32 i;

    playerPos = fn_8023E724(self->mPlayer);
    found = -1;
    delta.x = playerPos->x;
    delta.y = playerPos->y;
    delta.x -= self->mPos.x;
    delta.y -= self->mPos.y;
    Box2f_setMoved(&box, &self->mBox, self->mPos.x, self->mPos.y);
    Box2f_expand(&box, lbl_8053D8C0);

    for (i = 0; i < 4; i++) {
        if (fn_8023EA28(i) != TRUE &&
            (!fn_8022E438(i, self->mPlayer) ||
             (fn_8022E438(i, self->mPlayer) == TRUE && i != self->mPlayer && fn_80235580(i) == TRUE)) &&
            fn_8023B0F4(i, &box, self->mLayer, lbl_8053D8A8, 0)) {
            found = i;
        }
    }

    if (found >= 0) {
        if (fn_8022CAF8(found) != 4) {
            for (i = 0; i < 4; i++) {
                if (fn_8022E438(i, found) == TRUE) {
                    self->unk_0x261 = TRUE;
                    fn_8022E23C(i, self->mId);
                    fn_8022CC20(i);
                    if (fn_8022F514(i) == TRUE) {
                        Vec3f_copy(&offset, &self->mPos);
                        Vec3f_subFrom(&offset, fn_8023E724(i));
                        fn_8023DFF4(i, &offset);
                    }
                }
            }
        } else {
            self->unk_0x261 = TRUE;
            return fn_8022E23C(found, self->mId);
        }
        return TRUE;
    }
    return FALSE;
}

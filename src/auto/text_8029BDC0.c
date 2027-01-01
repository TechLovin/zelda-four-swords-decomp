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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

/* the actor fn_8029C1D0 sets up: a block the players push */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f unk_0x018;
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ Vec3f unk_0x230; // where the current push started
    /* 0x23C */ s32 unk_0x23C;   // frames until it can be pushed again
    /* 0x240 */ u16 mTile;       // the tile that was at mPos
} UnkActor;

extern const Vec2f lbl_8046C398[4]; // by direction: offset of the tile to check
extern const Vec3f lbl_8046C3B8[4]; // by direction: velocity
extern f32 lbl_80539D44[];          // __float_epsilon
extern void* lbl_8053AC98;
extern const f32 lbl_80540714; // 15.9f
extern const f32 lbl_80540718;
extern const f32 lbl_8054071C; // 0.0f
extern const f32 lbl_80540720; // 32.0f

f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_802260DC(Vec2f* pos, s32 layer, u8 arg2); /* is the tile at a position solid? */
u16 fn_80226850(Vec3f* pos, s32 layer);         /* the tile at a position */
s32 fn_80238BC4(s32 id);                        /* direction it is pushed in */
void fn_80238E08(s32 id);
s32 fn_80239108(s32 id); /* number of players pushing it */
void fn_80239914(UnkBox* box, s32 layer, s32 id);
void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 tile);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

void fn_8029BDC0(UnkActor* self) {
    UnkBox box;
    Vec2f pos;

    box.left = self->unk_0x060.left;
    box.top = self->unk_0x060.top;
    box.right = self->unk_0x060.right;
    box.bottom = self->unk_0x060.bottom;
    box.left += self->mPos.x;
    box.top += self->mPos.y;
    box.right += self->mPos.x;
    box.bottom += self->mPos.y;
    fn_80239914(&box, self->mLayer, self->mId);

    if (fn_80047204(&self->mPos, &self->unk_0x230) >= lbl_80540714) {
        /* pushed by a whole tile: back to the grid */
        if (self->mPos.x <= lbl_80540718 + self->unk_0x024.x && self->mPos.x >= self->unk_0x024.x - lbl_80540718) {
            self->mPos.x = self->unk_0x024.x;
        } else {
            self->mPos.x = ((s32)self->mPos.x + 4) / 8 * 8;
        }
        if (self->mPos.y <= lbl_80540718 + self->unk_0x024.y && self->mPos.y >= self->unk_0x024.y - lbl_80540718) {
            self->mPos.y = self->unk_0x024.y;
        } else {
            self->mPos.y = ((s32)self->mPos.y + 4) / 8 * 8;
        }
        Vec3f_copy(&self->unk_0x230, &self->mPos);
        Vec3f_set(&self->mVelocity, lbl_8054071C, lbl_8054071C, lbl_8054071C);
        Vec3f_copy(&self->unk_0x018, &self->mPos);
        self->unk_0x23C = 8;
        self->mTile = fn_80226850(&self->mPos, self->mLayer);
        fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0x159);
        return;
    }

    Vec3f_add(&self->mPos, &self->mVelocity);
    if (self->unk_0x23C > 0) {
        self->unk_0x23C--;
        return;
    }

    if (Vec3f_lengthSq(&self->mVelocity) <= lbl_80540720 * lbl_80539D44[0]) {
        if (fn_80226850(&self->mPos, self->mLayer) != 0x159) {
            /* something else replaced the block's tile */
            switch ((u8)self->mParams) {
                case 1:
                    fn_801F9484(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, 2, -1, -1);
                    break;
                case 2:
                    fn_801F9484(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, 4, -1, -1);
                    break;
                case 3:
                    fn_801F9484(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, 7, -1, -1);
                    break;
            }
            self->unk_0x11C = 0;
        } else if (fn_80239108(self->mId) == 1) {
            s32 direction = fn_80238BC4(self->mId);

            if (direction >= 0 && direction < 4) {
                Vec2f_set(&pos, lbl_8046C398[direction].x, lbl_8046C398[direction].y);
                pos.x += self->mPos.x;
                pos.y += self->mPos.y;
                if (!fn_802260DC(&pos, self->mLayer, 0)) {
                    fn_80238E08(self->mId);
                    Vec3f_set(&self->mVelocity, lbl_8046C3B8[direction].x, lbl_8046C3B8[direction].y,
                              lbl_8046C3B8[direction].z);
                    self->unk_0x230.x = self->mPos.x;
                    self->unk_0x230.y = self->mPos.y;
                    self->unk_0x230.z = self->mPos.z;
                    fn_801F0E34(self, 0x30004, 0);
                    fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, self->mTile);
                }
            }
        }
    }
}

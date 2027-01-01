// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" const f32 lbl_8053FF70; /* 8.0f */
extern "C" const f32 lbl_8053FF74; /* 0.0f */
extern "C" const f32 lbl_8053FF78; /* 1.0f */

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY) {
        x = newX;
        y = newY;
        z = lbl_8053FF74;
    }
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
};

// same actor as in text_80226FC8.c
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect mRect; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x234 - 0x94];
    /* 0x234 */ u8 unk_0x234[4]; // by player, set while the player touches the actor
    /* 0x238 */ Vec3f unk_0x238; // passed to fn_802317F0
    /* 0x244 */ u8 unk_0x244[0x254 - 0x244];
    /* 0x254 */ u8 unk_0x254;
    /* 0x255 */ u8 unk_0x255; // set once the effect has been made
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AC98;

extern const f32 lbl_8053FF70; /* 8.0f */
extern const f32 lbl_8053FF74; /* 0.0f */
extern const f32 lbl_8053FF78; /* 1.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_80226FC8(UnkActor* self, s32 player);
u8 fn_8022C8EC(s32 player);
s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
u8 fn_802317F0(s32 player, s32 layer, const Vec3f* playerPos, const Vec3f* pos, s32 type);
u8 fn_8023513C(s32 player);
s32 fn_8023725C(s32 player);
s32 fn_802373EC(s32 player);
u8 fn_8023B0F4(s32 player, const Rect* rect, s32 layer, f32 arg3, u8 arg4);
s32 fn_8023DE58(s32 player); /* the player's layer */
void fn_802A3948(void* self, const Vec3f& pos, s32 arg2, s32 layer, s32 tile);
}

static inline void Rect_Copy(Rect* dst, const Rect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void Rect_Set(Rect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void Rect_Move(Rect* rect, f32 x, f32 y) {
    Rect_Set(rect, rect->left + x, rect->top + y, rect->right + x, rect->bottom + y);
}

static inline void Rect_Expand(Rect* rect, f32 size) {
    Rect_Set(rect, rect->left - size, rect->top - size, rect->right + size, rect->bottom + size);
}

static inline void Rect_CopyMoved(Rect* dst, const Rect* src, f32 x, f32 y) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
    dst->left += x;
    dst->top += y;
    dst->right += x;
    dst->bottom += y;
}

static inline s32 toLayer(u32 params) {
    s32 layer = (params >> 24) & 7;

    return layer == 0 ? layer : layer + 7;
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline bool isPlayerOnLayer(s32 player, s32 layer) {
    return fn_8023DE58(player) == layer;
}

static inline s32 getParamsLayer(const UnkActor* self) {
    s32 layer = (self->mParams >> 24) & 7;

    return layer == 0 ? layer : layer + 7;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80227530(UnkActor* self, Rect rect) {
    for (s32 i = 0; i < 4; i++) {
        fn_80226FC8(self, i);
        rect.left = self->mRect.left;
        rect.top = self->mRect.top;
        rect.right = self->mRect.right;
        rect.bottom = self->mRect.bottom;
        rect.left += self->mPos.x;
        rect.top += self->mPos.y;
        rect.right += self->mPos.x;
        rect.bottom += self->mPos.y;
        if (lbl_8053AAF8->unk_0x7E != 0 && !fn_8022C8EC(i)) {
            s32 layer = getParamsLayer(self);
            s32 playerLayer = fn_8023DE58(i);

            if (playerLayer != layer) {
                continue;
            }
        }
        if (fn_8023B0F4(i, &rect, self->mLayer, lbl_8053FF70, 0)) {
            if (self->unk_0x234[i] == 1) {
                continue;
            }
            self->unk_0x234[i] = 1;
            if (fn_802373EC(i) == 1 && fn_8023725C(i) >= 2 && fn_8023513C(i)) {
                continue;
            }
            if (fn_8022F514(i) && fn_8022CAF8(i) != 4) {
                s32 leader = fn_8022F3DC(i);

                if (fn_802373EC(leader) == 1 && fn_8023725C(leader) >= 2 && fn_8023513C(leader)) {
                    continue;
                }
            }
            u32 params = self->mParams;
            s32 type = params & 0x7F;
            if (fn_802317F0(i, toLayer(params), &self->mPos, &self->unk_0x238, type) && self->unk_0x254 == 1) {
                {
                    Vec3f pos;

                    pos.x = self->mPos.x - lbl_8053FF70;
                    pos.y = self->mPos.y - lbl_8053FF70;
                    pos.z = lbl_8053FF74;
                    fn_802A3948(lbl_8053AC98, pos, i, self->mLayer, 0xC);
                }
                {
                    Vec3f pos(lbl_8053FF70 + self->mPos.x, self->mPos.y - lbl_8053FF70, lbl_8053FF74);

                    fn_802A3948(lbl_8053AC98, pos, i, self->mLayer, 0xC);
                }
                {
                    Vec3f pos;

                    Vec3f_Set(&pos, self->mPos.x - lbl_8053FF70, lbl_8053FF70 + self->mPos.y, lbl_8053FF74);
                    fn_802A3948(lbl_8053AC98, pos, i, self->mLayer, 0xC);
                }
                fn_802A3948(lbl_8053AC98, Vec3f(8.0f + self->mPos.x, 8.0f + self->mPos.y, 0.0f), i, self->mLayer, 0xC);
                if (self->unk_0x255 == 0) {
                    fn_8013CC50(self->mLayer, &self->mPos, 0x3E3, 0, -2, 0, 0, 1, lbl_8053FF78);
                    self->unk_0x255 = 1;
                }
            }
        } else {
            rect.left -= lbl_8053FF78;
            rect.top -= lbl_8053FF78;
            rect.right += lbl_8053FF78;
            rect.bottom += lbl_8053FF78;
            if (!fn_8023B0F4(i, &rect, self->mLayer, lbl_8053FF74, 0)) {
                self->unk_0x234[i] = 0;
            }
        }
    }
}
#pragma cplusplus reset

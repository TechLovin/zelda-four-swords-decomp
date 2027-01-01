// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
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

struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

// same actor as in text_80227530.c
struct UnkActor {
    s32 getType() const { return mParams & 0x7F; }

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
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern const f32 lbl_8053FF70; /* 8.0f */
extern const f32 lbl_8053FF74; /* 0.0f */
extern const f32 lbl_8053FF78; /* 1.0f */

u8 fn_8022BC38(s32 player, s32 layer, const Vec3f* pos);
u32 fn_8022C46C(s32 player, s32 arg1);
u32 fn_8022C5EC(s32 player, s32 arg1);
u8 fn_8022C8EC(s32 player);
s32 fn_8022CAF8(s32 player); /* mode of a player */
u8 fn_8022D534(s32 player);
u8 fn_8022D75C(s32 player);
u8 fn_8022DBA0(s32 player);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F478(s32 player);
u8 fn_8022F514(s32 player);
u8 fn_802317F0(s32 player, s32 layer, const Vec3f* playerPos, const Vec3f* pos, s32 type);
void fn_802348C4(s32 player, s32 layer, const Vec3f* pos);
u8 fn_80234E30(s32 player);
u8 fn_8023513C(s32 player);
s32 fn_8023725C(s32 player);
s32 fn_802373EC(s32 player);
void fn_802381B8(s32 player);
u8 fn_8023B0F4(s32 player, const Rect* rect, s32 layer, f32 arg3, u8 arg4);
s32 fn_8023DE58(s32 player); /* the player's layer */
const Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);
}

static inline s32 toLayer(u32 params) {
    s32 layer = (params >> 24) & 7;

    return layer == 0 ? layer : layer + 7;
}

static inline s32 getParamsLayer(const UnkActor* self) {
    s32 layer = (self->mParams >> 24) & 7;

    return layer == 0 ? layer : layer + 7;
}

static inline void Rect_copy(Rect* dst, const Rect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

struct Vec2f {
    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Box2f {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
};

static inline Rect Rect_moved(f32 left, f32 top, f32 right, f32 bottom, f32 x, f32 y) {
    Rect out;
    out.left = left + x;
    out.top = top + y;
    out.right = right + x;
    out.bottom = bottom + y;
    return out;
}

static inline void Rect_set(Rect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void Rect_move(Rect* rect, f32 x, f32 y) {
    Rect_set(rect, rect->left + x, rect->top + y, rect->right + x, rect->bottom + y);
}

static inline void Rect_expand(Rect* rect, f32 amount) {
    Rect_set(rect, rect->left - amount, rect->top - amount, rect->right + amount, rect->bottom + amount);
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

#pragma use_lmw_stmw on
extern "C" void fn_802278A8(UnkActor* self, Rect rect) {
    for (s32 i = 0; i < 4; i++) {
        f32 bottom;
        f32 right;
        f32 top;
        f32 left;
        f32 x;
        f32 y;

        left = self->mRect.left;
        rect.left = left;
        top = self->mRect.top;
        rect.top = top;
        right = self->mRect.right;
        rect.right = right;
        bottom = self->mRect.bottom;
        rect.bottom = bottom;
        y = self->mPos.y;
        x = self->mPos.x;
        top += y;
        left += x;
        right += x;
        bottom += y;
        rect.top = top;
        rect.left = left;
        rect.right = right;
        rect.bottom = bottom;

        if (!fn_8022D75C(i) && fn_8022D534(i)) {
            self->unk_0x234[i] = 1;
            continue;
        }
        if (self->getType() == 0x10) {
            break;
        }
        if (fn_8022F514(i)) {
            s32 type = self->getType();

            if ((!type || type == 1 || type == 2 || type == 3 || type == 0x17 || type == 0x18) &&
                fn_8023B0F4(i, &rect, self->mLayer, lbl_8053FF70, 0)) {
                fn_802381B8(i);
            }
        }
        if (self->getType() == 0x13 && !fn_80234E30(i)) {
            continue;
        }
        if (lbl_8053AAF8->unk_0x7E != 0 && !fn_8022C8EC(i)) {
            s32 layer = getParamsLayer(self);
            s32 playerLayer = fn_8023DE58(i);

            if (playerLayer != layer) {
                continue;
            }
        }
        if (fn_8023B0F4(i, &rect, self->mLayer, lbl_8053FF70, 0)) {
            if ((self->getType() == 0x15 || self->getType() == 0x23) &&
                UnkScene_getUnk131DF(fn_802D6A9C(), self->mLayer)) {
                if (!fn_8022C5EC(i, 8) && !fn_8022C5EC(i, 4) && !fn_8022C46C(i, 8) && !fn_8022C46C(i, 4)) {
                    continue;
                }
                if (fn_8022DBA0(i)) {
                    continue;
                }
            } else {
                if (self->unk_0x234[i] == 1) {
                    continue;
                }
                if (fn_8022D75C(i)) {
                    self->unk_0x234[i] = 1;
                    continue;
                }
            }
            if (fn_8022F478(i) && self->getType() != 4) {
                continue;
            }
            if ((self->getType() == 4 || self->getType() == 0x20 || self->getType() == 0x24) &&
                fn_802373EC(i) == 1 && fn_8023725C(i) >= 2 && fn_8023513C(i)) {
                continue;
            }
            u32 params = self->mParams;
            s32 type = params & 0x7F;
            if (fn_802317F0(i, toLayer(params), &self->mPos, &self->unk_0x238, type) && self->getType() == 4 &&
                fn_8022F514(i) && !UnkScene_getUnk131DF(fn_802D6A9C(), fn_8023DE58(i)) && fn_8022CAF8(i) != 4 &&
                fn_8022CAF8(i) != 5) {
                if (fn_8022BC38(fn_8022F3DC(i), fn_8023DE58(i), fn_8023E724(i))) {
                    fn_802381B8(fn_8022F3DC(i));
                    fn_802348C4(fn_8022F3DC(i), fn_8023DE58(i), fn_8023E724(i));
                }
            }
        } else {
            left = rect.left;
            top = rect.top;
            right = rect.right;
            bottom = rect.bottom;
            left -= lbl_8053FF78;
            top -= lbl_8053FF78;
            right += lbl_8053FF78;
            bottom += lbl_8053FF78;
            rect.left = left;
            rect.top = top;
            rect.right = right;
            rect.bottom = bottom;
            if (!fn_8023B0F4(i, &rect, self->mLayer, lbl_8053FF74, 0)) {
                self->unk_0x234[i] = 0;
            }
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

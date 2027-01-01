// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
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

static inline void Rect_Move(Rect* rect, const f32& x, const f32& y) {
    rect->left += x;
    rect->top += y;
    rect->right += x;
    rect->bottom += y;
}

static inline void Rect_Expand(Rect* rect, f32 size) {
    rect->left -= size;
    rect->top -= size;
    rect->right += size;
    rect->bottom += size;
}

static inline s32 getParamsLayer(const UnkActor* self) {
    s32 layer = (self->mParams >> 24) & 7;

    return layer == 0 ? layer : layer + 7;
}
#pragma cplusplus reset

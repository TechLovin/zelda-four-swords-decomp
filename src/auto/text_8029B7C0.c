// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

#pragma cplusplus on
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
};

extern "C" u8 fn_8022DB04(s32 player);
extern "C" s32 fn_80230CFC(s32 player);
extern "C" s32 fn_8023DE58(s32 player);    /* the player's layer */
extern "C" Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline bool isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    return pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom;
}

static inline bool isPlayerLayer(s32 layer, s32 player) {
    return fn_8023DE58(player) == layer;
}

static inline bool isPlayerDirection(s32 direction, s32 player) {
    return direction == fn_80230CFC(player);
}

/* number of players needed, at least 1 */
static inline s32 UnkActor_getPlayerCount(UnkActor* self) {
    s32 count = (self->mParams >> 22) & 0x1F;

    return count != 0 ? count : 1;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8029B7C0(UnkActor* self) {
    f32 left = self->unk_0x060.left;
    f32 top = self->unk_0x060.top;
    f32 right = self->unk_0x060.right;
    f32 bottom = self->unk_0x060.bottom;
    s32 count = 0;
    s32 i;

    left += self->mPos.x;
    top += self->mPos.y;
    right += self->mPos.x;
    bottom += self->mPos.y;
    for (i = 0; i < 4; i++) {
        s32 layer = self->mLayer;
        if (fn_8023DE58(i) == layer && fn_8022DB04(i)) {
            s32 direction = (self->mParams >> 17) & 0x3;
            if (direction == fn_80230CFC(i) && isInside(fn_8023E724(i), left, top, right, bottom)) {
                count++;
            }
        }
    }
    if (count >= UnkActor_getPlayerCount(self)) {
        self->unkVirtual_0x30(0xFF, 1);
    } else {
        self->unkVirtual_0x30(0xFF, 0);
    }
}
#pragma cplusplus reset

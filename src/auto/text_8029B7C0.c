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

static inline u8 isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom) {
        result = TRUE;
    }
    return result;
}

/* number of players needed, at least 1 */
static inline s32 UnkActor_getPlayerCount(UnkActor* self) {
    s32 count = (self->mParams >> 22) & 0x1F;

    return count != 0 ? count : 1;
}
#pragma cplusplus reset

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct TVec3f {
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = z_;
    }

    f32 x;
    f32 y;
    f32 z;
};

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(const f32& x, const f32& y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x34C - 0x19C];
    /* 0x34C */ s32 mPlayerIndex;
};

extern "C" {
extern const f32 lbl_8053C9C0;

s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_802300EC(s32 player);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80122898(UnkActor* self, u16 message) {
    Rect rect(self->unk_0x060);
    rect.move(self->mPos.x, self->mPos.y);
    TVec3f pos(self->mPos);
    pos.y -= lbl_8053C9C0;
    fn_8022FEB8(&rect, self->mLayer, self->mId, 1, 0);

    s32 player = fn_8022FD8C(self->mId);
    if (player < 0 || player >= 4) {
        self->mPlayerIndex = -1;
        return -1;
    }
    if (!fn_802300EC(player)) {
        self->mPlayerIndex = -1;
        return -1;
    }
    if (fn_8038AD24(player, message, self->mId, self->mLayer, pos, 0x28)) {
        self->mPlayerIndex = player;
        return player;
    }
    self->mPlayerIndex = -1;
    return -1;
}
#pragma cplusplus reset

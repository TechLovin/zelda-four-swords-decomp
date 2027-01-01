// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2i {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;

    void set(s32 newX, s32 newY) {
        x = newX;
        y = newY;
    }
};

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    Vec2f(f32 x, f32 y) : x(x), y(y) {}
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    /* 0x000 */ u8 unk_0x000[0xCC];
    /* 0x0CC */ UnkBox unk_0xCC; // layers 0-7
    /* 0x0DC */ u8 unk_0x0DC[0x170 - 0xDC];
    /* 0x170 */ u8 unk_0x170;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
};

/* Partial player layout: only the fields used here */
struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x454 - 0x3B8];
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0x1216 - 0x455];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x1240 - 0x1217];
    /* 0x1240 */ s32 unk_0x1240; // state
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540034; // 0.0f
extern const f32 lbl_80540050;
extern const f32 lbl_80540070;
extern const f32 lbl_80540078; // 20.0f

u8 fn_80225EF4(const Vec3f* pos, s32 layer);
u16 fn_802265FC(const Vec2f* pos, s32 layer); /* tile at a position */
f32 fn_8022C76C(s32 player);                  /* stick y (inferred) */
f32 fn_8022C82C(s32 player);                  /* stick x (inferred) */
u8 fn_80251BFC(UnkPlayer* player, s32 state); /* can the player enter the state (inferred) */
u8 fn_8025F448(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
u8 fn_802527B0(UnkPlayer* player, Vec2i* direction);
}



u8 fn_802527B0(UnkPlayer* player, Vec2i* direction) {
    direction->x = 0;
    direction->y = 0;

    if (!fn_80251BFC(player, 0x1B)) {
        return FALSE;
    }
    if (player->unk_0x1240 == 0x1B) {
        return FALSE;
    }
    if (player->unk_0x454) {
        return FALSE;
    }
    if (player->mLayer >= 8) {
        return FALSE;
    }
    if (player->unk_0x1216 == 1) {
        return FALSE;
    }

    Vec3f pos(player->mPos);
    if (!fn_8025F448(player) && pos.z > lbl_80540070) {
        return FALSE;
    }

    UnkBox box = fn_802D6A9C()->unk_0xCC;

    if (pos.x <= lbl_80540078 + box.left &&
        (lbl_8053AAF8->unk_0x7E || fn_8022C82C(player->mIndex) < lbl_80540034 || fn_80225EF4(&pos, 0))) {
        Vec2f checkPos(lbl_80540050 + box.left, pos.y);
        u16 tile = fn_802265FC(&checkPos, player->mLayer);
        if (tile == 1 || (tile == 0x22 && fn_802D6A9C()->unk_0x170 == 1)) {
            return FALSE;
        }
        direction->set(-1, 0);
        return TRUE;
    }
    if (pos.x >= box.right - lbl_80540078 &&
        (lbl_8053AAF8->unk_0x7E || fn_8022C82C(player->mIndex) > lbl_80540034 || fn_80225EF4(&pos, 0))) {
        Vec2f checkPos(box.right - lbl_80540050, pos.y);
        u16 tile = fn_802265FC(&checkPos, player->mLayer);
        if (tile == 1 || (tile == 0x22 && fn_802D6A9C()->unk_0x170 == 1)) {
            return FALSE;
        }
        direction->set(1, 0);
        return TRUE;
    }
    if (pos.y <= lbl_80540078 + box.top &&
        (lbl_8053AAF8->unk_0x7E || fn_8022C76C(player->mIndex) > lbl_80540034 || fn_80225EF4(&pos, 0))) {
        Vec2f checkPos(pos.x, lbl_80540050 + box.top);
        u16 tile = fn_802265FC(&checkPos, player->mLayer);
        if (tile == 1 || (tile == 0x22 && fn_802D6A9C()->unk_0x170 == 1)) {
            return FALSE;
        }
        direction->set(0, -1);
        return TRUE;
    }
    if (pos.y >= box.bottom - lbl_80540078 &&
        (lbl_8053AAF8->unk_0x7E || fn_8022C76C(player->mIndex) < lbl_80540034 || fn_80225EF4(&pos, 0))) {
        Vec2f checkPos(pos.x, box.bottom - lbl_80540050);
        u16 tile = fn_802265FC(&checkPos, player->mLayer);
        if (tile == 1 || (tile == 0x22 && fn_802D6A9C()->unk_0x170 == 1)) {
            return FALSE;
        }
        direction->set(0, 1);
        return TRUE;
    }
    return FALSE;
}

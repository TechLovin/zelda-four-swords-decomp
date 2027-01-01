// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;

    Vec3f(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
};

struct UnkPlayer {
    /* 0x000 */ u8 pad_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 pad_0x14[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 pad_0x3B8[0xCB0 - 0x3B8];
    /* 0xCB0 */ Vec3f unk_0xCB0; // last position on layers 0-7
    /* 0xCBC */ u8 pad_0xCBC[0xD28 - 0xCBC];
    /* 0xD28 */ s32 unk_0xD28; // layer
};

struct UnkScene;

extern "C" {
extern const f32 lbl_805405AC; // 1960.0f
extern const f32 lbl_805405B0;
extern const f32 lbl_805405B4;
extern const f32 lbl_805405B8;
extern const f32 lbl_805405BC;
extern const f32 lbl_805405C0;
extern const f32 lbl_805405C4;
extern const f32 lbl_805405C8;
extern const f32 lbl_805405CC;
extern const f32 lbl_805405D0;
extern const f32 lbl_805405D4;
extern const f32 lbl_805405D8;
extern const f32 lbl_805405DC;
extern const f32 lbl_805405E0;
extern const f32 lbl_805405E4;
extern const f32 lbl_805405E8;
extern const f32 lbl_805405EC;
extern const f32 lbl_805405F0;
extern const f32 lbl_805405F4;
extern const f32 lbl_805405F8;
extern const f32 lbl_805405FC;

s32 fn_80290070(UnkPlayer* player, s32 layer, const Vec3f& from, const Vec3f& to, s32 type); // starts a warp
UnkScene* fn_802D6A9C(void);
}

struct UnkScene {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ u8 unk_0xC[0x8];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ u8 unk_0x1C[0x44];
    /* 0x60 */ u8 unk_0x60[10 * 10];

    int getRoomInRow(int x) const { return *(fn_802D6A9C()->unk_0x60 + x + unk_0x18 * 10); }
};

static inline int getCurrentStage() {
    return fn_802D6A9C()->unk_0x4;
}

static inline int getCurrentArea() {
    return fn_802D6A9C()->unk_0x8;
}

static inline int getCurrentRoom() {
    return fn_802D6A9C()->getRoomInRow(fn_802D6A9C()->unk_0x14);
}

extern "C" s32 fn_8028FC2C(UnkPlayer* player);
s32 fn_8028FC2C(UnkPlayer* player) {
    if (player->unk_0xD28 < 8) {
        return fn_80290070(player, 0, player->mPos, player->unk_0xCB0, 0x27);
    }

    int stage = fn_802D6A9C()->unk_0x4;
    int area = fn_802D6A9C()->unk_0x8;
    int roomX = fn_802D6A9C()->unk_0x14;
    int room = fn_802D6A9C()->getRoomInRow(roomX);
    int house = player->mLayer - 7;

    if (stage == 0 && area == 0) {
        return fn_80290070(player, 0, player->mPos, Vec3f(lbl_805405AC, lbl_805405B0, lbl_805405B4), 0x27);
    }
    if (stage == 1 && area == 0 && room == 3) {
        return fn_80290070(player, 0, player->mPos, Vec3f(lbl_805405B8, lbl_805405BC, lbl_805405B4), 0x27);
    }
    if (stage == 1 && area == 0 && room == 5 && house == 5) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405C0, lbl_805405C4, lbl_805405B4), 0x27);
    }
    if (stage == 1 && area == 0 && room == 5 && house == 6) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405C8, lbl_805405CC, lbl_805405B4), 0x27);
    }
    if (stage == 1 && area == 0 && room == 5 && house == 7) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405D0, lbl_805405D4, lbl_805405B4), 0x27);
    }
    if (stage == 1 && area == 0 && room == 6) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405D8, lbl_805405DC, lbl_805405B4), 0x27);
    }
    if (stage == 1 && area == 3) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405E0, lbl_805405E4, lbl_805405B4), 0x27);
    }
    if (stage == 2 && area == 0) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405E8, lbl_805405E4, lbl_805405B4), 0x27);
    }
    if (stage == 3 && area == 0) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405EC, lbl_805405CC, lbl_805405B4), 0x27);
    }
    if (stage == 5 && area == 0) {
        return fn_80290070(player, 0, player->mPos, player->unk_0xCB0, 0x27);
    }
    if (stage == 6 && area == 0 && room == 3) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405F0, lbl_805405F4, lbl_805405B4), 0x27);
    }
    if (stage == 6 && area == 0 && room == 4) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405F0, lbl_805405F4, lbl_805405B4), 0x27);
    }
    if (stage == 6 && area == 0 && room == 5) {
        return fn_80290070(player, player->unk_0xD28, player->mPos, Vec3f(lbl_805405F8, lbl_805405FC, lbl_805405B4), 0x27);
    }
    return 0;
}

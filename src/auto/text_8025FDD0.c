// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0xD58 - 0x3B8];
    /* 0x0D58 */ s32 unk_0xD58;
    /* 0x0D5C */ u8 unk_0x0D5C[0xD70 - 0xD5C];
    /* 0x0D70 */ s32 unk_0xD70; /* player index, 0-3 when valid */
    /* 0x0D74 */ u8 unk_0x0D74[0xD78 - 0xD74];
    /* 0x0D78 */ Vec3f unk_0xD78;
} UnkPlayer;

UnkScene* fn_802D6A9C(void);
s32 fn_8023DE58(s32 index);
Vec3f* fn_8023E7B0(s32 index);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_addXY(Vec3f* self, f32 x, f32 y) {
    self->x += x;
    self->y += y;
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

s32 fn_8025FDD0(UnkPlayer* player, const Vec3f* arg1) {
    const UnkBox* box;
    f32 fromLeft;
    f32 fromTop;

    Vec3f_copy(&player->mPos, fn_8023E7B0(player->unk_0xD70));
    box = getLayerBox(fn_8023DE58(player->unk_0xD70));
    fromLeft = box->left;
    fromTop = box->top;
    box = getLayerBox(player->mLayer);
    player->mPos.x += box->left - fromLeft;
    player->mPos.y += box->top - fromTop;
    player->unk_0xD70 = -1;
    player->unk_0xD58 = 5;
    Vec3f_copy(&player->unk_0xD78, arg1);
    return 1;
}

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
    /* 0xCC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkBox unk_0xDC; /* layers 8 and up */
} UnkScene;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0xCAC - 0x3B8];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
extern Vec3f lbl_804CF460; /* returned when there's no active player */

UnkScene* fn_802D6A9C(void);
s32 fn_80252F68(UnkPlayer* player);

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

static inline s32 getPlayerLayer(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->mLayer;
}

static inline Vec3f* getPlayerPos(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (!isPlayerActive(index)) {
        return &lbl_804CF460;
    }
    return &lbl_8053AC90->unk_0x4[index]->mPos;
}

static inline s32 getPlayerScrollY(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80252F68(lbl_8053AC90->unk_0x4[index]);
}

static inline UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

/* y in the box, relative to the scroll of player screenIndex */
static inline s32 getScreenY(s32 screenIndex, Vec3f* height, Vec3f* pos, UnkBox* box) {
    return (s32)(pos->y - height->z - box->top) - getPlayerScrollY(screenIndex);
}

#pragma cplusplus on
extern "C" u16 fn_8023CEAC(s32 playerIndex, s32 screenIndex) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(playerIndex)) {
        return 0xE0;
    }
    if (!isPlayerActive(screenIndex)) {
        return 0xE0;
    }

    s32 layer = getPlayerLayer(playerIndex);
    UnkScene* scene = fn_802D6A9C();
    const UnkBox& box = layer < 8 ? scene->unk_0xCC : scene->unk_0xDC;
    s32 y = (s32)(getPlayerPos(playerIndex)->y - getPlayerPos(playerIndex)->z - box.top) - getPlayerScrollY(screenIndex);

    if (y >= -0x30 && y < 0xD0) {
        return y;
    }
    return 0xE0;
}
#pragma cplusplus reset

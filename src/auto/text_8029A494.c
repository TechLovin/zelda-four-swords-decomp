// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; // size 0x784

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; // index of the current list
    /* 0x001 */ u8 unk_0x1; // index of the other list
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; // size 0xF0C

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ Box2f unk_0xCC; // layers 0-7
    /* 0xDC */ Box2f unk_0xDC; // layers 8 and up
} UnkScene;

// The actor of text_8029B2EC.c, text_802957CC.c and text_802961AC.c
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f mBox; // relative to the position
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Box2f unk_0x080; // area the players push from, relative to the position
    /* 0x090 */ u8 unk_0x090[0x198 - 0x90];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x248 - 0x19C];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 mHasTiles;
    /* 0x250 */ Vec3f unk_0x250; // distance left to move
    /* 0x25C */ u8 unk_0x25C[0x2B4 - 0x25C];
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B5 */ u8 unk_0x2B5[0x2B8 - 0x2B5];
    /* 0x2B8 */ u8 unk_0x2B8;
    /* 0x2B9 */ u8 unk_0x2B9;
    /* 0x2BA */ u8 unk_0x2BA[0x2C0 - 0x2BA];
    /* 0x2C0 */ u8 unk_0x2C0;
    /* 0x2C4 */ u8 unk_0x2C4[0x2CC - 0x2C4];
    /* 0x2CC */ s32 unk_0x2CC; // 1: pulled, -1: pushed
    /* 0x2D0 */ u8 unk_0x2D0[0x3B0 - 0x2D0];
    /* 0x3B0 */ u16 mTiles[6][6];
} UnkActor;

extern f32 lbl_80539D44[]; // __float_epsilon
extern void* lbl_8053AC98;
extern const f32 lbl_80540670; // -32.0f
extern const f32 lbl_80540674; // 0.0f
extern const f32 lbl_80540678; // 8.0f
extern const f32 lbl_8054067C; // 16.0f
extern const f32 lbl_805406A8; // 32.0f
extern const f32 lbl_805406F0; // 0.32f

void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes);
s32 fn_8023885C(s32 id);
s32 fn_80238A68(s32 id);
s32 fn_80238BC4(s32 id);
void fn_80238E08(s32 id);
s32 fn_80239108(s32 id);
s32 fn_80239470(const Box2f* box, s32 layer, s32 id);
s32 fn_8023DE58(s32 player); // the player's layer
u8 fn_802957CC(UnkActor* self, u8 direction);
u8 fn_802A1554(void* self, const Vec3f* pos);
void fn_802A381C(void* self, const Vec3f* pos, s32 layer, s32 tile);
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* v) {
    return Vec3f_lengthSq(v) <= lbl_805406A8 * lbl_80539D44[0];
}

static inline void Box2f_copy(Box2f* dst, const Box2f* src) {
    dst->minX = src->minX;
    dst->minY = src->minY;
    dst->maxX = src->maxX;
    dst->maxY = src->maxY;
}

static inline void Box2f_move(Box2f* box, const f32* x, const f32* y) {
    box->minX += *x;
    box->minY += *y;
    box->maxX += *x;
    box->maxY += *y;
}

static inline void Box2f_expand(Box2f* box, f32 amount) {
    box->minX -= amount;
    box->minY -= amount;
    box->maxX += amount;
    box->maxY += amount;
}

static inline u8 Box2f_contains(const Box2f* box, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= box->minX && pos->y >= box->minY && pos->x < box->maxX && pos->y < box->maxY) {
        result = TRUE;
    }
    return result;
}

static inline const Box2f* UnkScene_getLayerBox(const UnkScene* self, s32 layer) {
    return layer < 8 ? &self->unk_0xCC : &self->unk_0xDC;
}

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

// whether another actor is at the position
static inline u8 checkList(s32 layer, const Vec3f* pos, s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL);
}

static inline s32 getOppositeDirection(s32 direction) {
    if (direction == 0) {
        direction = 1;
    } else if (direction == 1) {
        direction = 0;
    } else if (direction == 2) {
        direction = 3;
    } else if (direction == 3) {
        direction = 2;
    }
    return direction;
}

// Direction in which the players pull the actor, -1 for none
static inline s32 getPullDirection(UnkActor* self) {
    if (fn_80239108(self->mId) >= 4 && isPlayerInLayer(0, self->mLayer)) {
        s32 direction = fn_80238BC4(self->mId);

        if (direction >= 0 && direction < 4) {
            self->unk_0x2CC = 1;
            return direction;
        }
    }
    return -1;
}

// Direction in which the players push the actor, -1 for none
static inline s32 getPushDirection(UnkActor* self) {
    Box2f box;

    Box2f_copy(&box, &self->unk_0x080);
    Box2f_move(&box, &self->mPos.x, &self->mPos.y);
    if (fn_80239470(&box, self->mLayer, self->mId) >= 0 && fn_80238A68(self->mId) >= 4) {
        s32 direction = fn_8023885C(self->mId);

        if (direction >= 0 && direction < 4) {
            direction = getOppositeDirection(direction);
            self->unk_0x2CC = -1;
            return direction;
        }
    }
    return -1;
}

// Puts the actor's tiles into the map
static inline void setTiles(UnkActor* self) {
    if (!self->mHasTiles) {
        Vec3f pos;
        Vec3f tilePos;
        s32 i;
        s32 j;

        self->mHasTiles = TRUE;
        Vec3f_copy(&pos, &self->mPos);
        pos.x += self->mBox.minX;
        pos.y += self->mBox.minY;
        pos.x += lbl_80540678;
        pos.y += lbl_80540678;
        pos.z = lbl_80540674;

        Vec3f_copy(&tilePos, &pos);
        for (i = 0; i < 6; i++) {
            tilePos.y = pos.y;
            for (j = 0; j < 6; j++) {
                fn_802A381C(lbl_8053AC98, &tilePos, 0, self->mTiles[i][j]);
                fn_802A381C(lbl_8053AC98, &tilePos, 1, 0);
                tilePos.y += lbl_8054067C;
            }
            tilePos.x += lbl_8054067C;
        }
    }
}

// Whether 6 tiles to the right, starting at pos, are free and inside the box
static inline u8 isRowFree(UnkActor* self, const Box2f* box, Vec3f* pos) {
    u8 isFree = TRUE;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (!fn_802A1554(lbl_8053AC98, pos) || checkList(self->mLayer, pos, self->mId) == TRUE) {
            isFree = FALSE;
            break;
        }
        if (!Box2f_contains(box, pos)) {
            isFree = FALSE;
            break;
        }
        pos->x += lbl_8054067C;
    }
    return isFree;
}

// Starts a move by 16 units down if the players push or pull the actor that way
static inline void startMoveDown(UnkActor* self) {
    Box2f layerBox;
    Vec3f pos;
    s32 i;
    u8 canMove;
    s32 direction;

    if (self->unk_0x2C0 == 1) {
        self->unk_0x2C0 = 0;
        return;
    }
    if (!self->unk_0x2B4) {
        return;
    }

    direction = -1;
    if (!self->unk_0x2B9) {
        direction = getPullDirection(self);
        if (direction == -1) {
            direction = getPushDirection(self);
        }
    }
    if (direction != 2) {
        return;
    }

    // the 6 tiles below the actor have to be free and inside the layer
    layerBox = *UnkScene_getLayerBox(fn_802D6A9C(), self->mLayer);
    Box2f_expand(&layerBox, lbl_80540670);
    canMove = TRUE;
    Vec3f_copy(&pos, &self->mPos);
    pos.x += self->mBox.minX;
    pos.x += lbl_80540678;
    pos.y += self->mBox.maxY;
    pos.y += lbl_80540678;
    pos.z = lbl_80540674;
    for (i = 0; i < 6; i++) {
        if (!fn_802A1554(lbl_8053AC98, &pos) || checkList(self->mLayer, &pos, self->mId) == TRUE) {
            canMove = FALSE;
            break;
        }
        if (!Box2f_contains(&layerBox, &pos)) {
            canMove = FALSE;
            break;
        }
        pos.x += lbl_8054067C;
    }
    if (!fn_802957CC(self, 2)) {
        canMove = FALSE;
    }

    if (canMove == TRUE) {
        if (direction == 2) {
            fn_80238E08(self->mId);
            self->mVelocity.y = lbl_805406F0;
            self->unk_0x2B8 = TRUE;
        }
        fn_801F0E34(self, 0x30004, 0);
        self->unk_0x250.y = lbl_8054067C;
        self->unk_0x248 = 0;
        setTiles(self);
    }
}

#pragma cplusplus on
extern "C" void fn_8029A494(UnkActor* self) {
    if (Vec3f_isZero(&self->unk_0x250)) {
        startMoveDown(self);
    }
}
#pragma cplusplus reset

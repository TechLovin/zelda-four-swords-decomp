// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) { copy(other); }

    void copy(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }
    f32 squared() const { return x * x + y * y + z * z; }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    void set(const TBox2& other) {
        x0 = other.x0;
        y0 = other.y0;
        x1 = other.x1;
        y1 = other.y1;
    }
    void move(const f32& x, const f32& y) {
        x0 += x;
        y0 += y;
        x1 += x;
        y1 += y;
    }
    void expand(f32 amount) {
        x0 -= amount;
        y0 -= amount;
        x1 += amount;
        y1 += amount;
    }
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
};

struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
}; // size 0x784

struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; // index of the current list
    /* 0x001 */ u8 unk_0x1; // index of the other list
    /* 0x004 */ UnkList_8020D60C mLists[2];
}; // size 0xF0C

struct UnkScene {
    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up
};

// same actor as in text_80295C40.c, text_802957CC.c and text_80299AD0.c
struct UnkActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ TBox2 mBox;      // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ TBox2 unk_0x080; // area the players push from, relative to mPos
    /* 0x090 */ u8 unk_0x090[0x198 - 0x90];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x248 - 0x19C];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 mHasTiles;
    /* 0x250 */ Vec3f unk_0x250; // distance left to move
    /* 0x25C */ u8 unk_0x25C[0x2B4 - 0x25C];
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B5 */ u8 unk_0x2B5[0x2B8 - 0x2B5];
    /* 0x2B8 */ u8 unk_0x2B8;    // set when the block starts to move
    /* 0x2B9 */ u8 unk_0x2B9;
    /* 0x2BA */ u8 unk_0x2BA[0x2C0 - 0x2BA];
    /* 0x2C0 */ u8 unk_0x2C0;
    /* 0x2C1 */ u8 unk_0x2C1[0x2CC - 0x2C1];
    /* 0x2CC */ s32 unk_0x2CC;   // 1: pulled, -1: pushed
    /* 0x2D0 */ u8 unk_0x2D0[0x3B0 - 0x2D0];
    /* 0x3B0 */ u16 mTiles[6][6];
};

extern "C" {
extern f32 lbl_80539D44[]; // __float_epsilon
extern void* lbl_8053AC98;
extern const f32 lbl_80540670; // -32.0f
extern const f32 lbl_80540674; // 0.0f
extern const f32 lbl_80540678; // 8.0f
extern const f32 lbl_8054067C; // 16.0f
extern const f32 lbl_805406A8; // 32.0f
extern const f32 lbl_805406E4; // -16.0f
extern const f32 lbl_805406F4; // -0.32f

void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes);
s32 fn_8023885C(s32 id); // direction the players push in
s32 fn_80238A68(s32 id); // number of players pushing
s32 fn_80238BC4(s32 id); // direction the players pull in
void fn_80238E08(s32 id);
s32 fn_80239108(s32 id); // number of players pulling
s32 fn_80239470(const TBox2* box, s32 layer, s32 id);
s32 fn_8023DE58(s32 player); // the player's layer
u8 fn_802957CC(UnkActor* self, u8 direction);
u8 fn_802A1554(void* self, const Vec3f* pos);
void fn_802A381C(void* self, const Vec3f* pos, s32 layer, s32 tile);
UnkScene* fn_802D6A9C(void);
}

static inline BOOL isZero(const Vec3f& v) {
    return v.squared() <= lbl_805406A8 * lbl_80539D44[0];
}

// whether another actor is at the position
static inline u8 checkList(s32 layer, const Vec3f* pos, s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, 0);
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

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

// Direction in which the players pull the block, -1 for none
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

// Direction in which the players push the block, -1 for none
static inline s32 getPushDirection(UnkActor* self) {
    TBox2 box;

    box.set(self->unk_0x080);
    box.move(self->mPos.x, self->mPos.y);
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

// Direction in which the players move the block, -1 for none
static inline s32 getMoveDirection(UnkActor* self) {
    s32 direction = -1;

    if (!self->unk_0x2B9) {
        direction = getPullDirection(self);
        if (direction == -1) {
            direction = getPushDirection(self);
        }
    }
    return direction;
}

// whether the block can move in direction 1: the tiles next to it are free and inside the layer
static inline u8 canMoveLeft(UnkActor* self) {
    u8 canMove = TRUE;
    TBox2 layerBox = fn_802D6A9C()->getLayerBox(self->mLayer);
    layerBox.expand(lbl_80540670);

    Vec3f pos(self->mPos);
    pos.x += self->mBox.x0;
    pos.x -= lbl_80540678;
    pos.y += self->mBox.y0;
    pos.y += lbl_80540678;
    pos.z = lbl_80540674;
    for (s32 i = 0; i < 6; i++) {
        if (!fn_802A1554(lbl_8053AC98, &pos) || checkList(self->mLayer, &pos, self->mId) == TRUE) {
            canMove = FALSE;
            break;
        }
        if (!layerBox.isInside(pos)) {
            canMove = FALSE;
            break;
        }
        pos.y += lbl_8054067C;
    }
    if (!fn_802957CC(self, 1)) {
        canMove = FALSE;
    }
    return canMove;
}

// puts the block's tiles into the layer's map
static inline void setTiles(UnkActor* self) {
    if (!self->mHasTiles) {
        self->mHasTiles = TRUE;

        Vec3f pos(self->mPos);
        pos.x += self->mBox.x0;
        pos.y += self->mBox.y0;
        pos.x += lbl_80540678;
        pos.y += lbl_80540678;
        pos.z = lbl_80540674;

        Vec3f tilePos(pos);
        for (s32 i = 0; i < 6; i++) {
            tilePos.y = pos.y;
            for (s32 j = 0; j < 6; j++) {
                fn_802A381C(lbl_8053AC98, &tilePos, 0, self->mTiles[i][j]);
                fn_802A381C(lbl_8053AC98, &tilePos, 1, 0);
                tilePos.y += lbl_8054067C;
            }
            tilePos.x += lbl_8054067C;
        }
    }
}

static inline void startMoveLeft(UnkActor* self, s32 direction) {
    if (direction == 1) {
        fn_80238E08(self->mId);
        self->mVelocity.x = lbl_805406F4;
        self->unk_0x2B8 = TRUE;
    }
    fn_801F0E34(self, 0x30004, 0);
    self->unk_0x250.x = lbl_805406E4;
    self->unk_0x248 = 0;
    setTiles(self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80299FB0(UnkActor* self) {
    s32 j;
    s32 i;
    u8 canMove;
    s32 direction;

    if (isZero(self->unk_0x250)) {
        if (self->unk_0x2C0 == 1) {
            self->unk_0x2C0 = 0;
            return;
        }

        if (self->unk_0x2B4) {
            direction = -1;
            if (!self->unk_0x2B9) {
                direction = getPullDirection(self);
                if (direction == -1) {
                    direction = getPushDirection(self);
                }
            }

            if (direction == 1) {
                canMove = TRUE;
                TBox2 layerBox = fn_802D6A9C()->getLayerBox(self->mLayer);
                layerBox.expand(lbl_80540670);

                Vec3f pos(self->mPos);
                pos.x += self->mBox.x0;
                pos.x -= lbl_80540678;
                pos.y += self->mBox.y0;
                pos.y += lbl_80540678;
                pos.z = lbl_80540674;
                for (i = 0; i < 6; i++) {
                    if (!fn_802A1554(lbl_8053AC98, &pos) || checkList(self->mLayer, &pos, self->mId) == TRUE) {
                        canMove = FALSE;
                        break;
                    }
                    if (!layerBox.isInside(pos)) {
                        canMove = FALSE;
                        break;
                    }
                    pos.y += lbl_8054067C;
                }
                if (!fn_802957CC(self, 1)) {
                    canMove = FALSE;
                }

                if (canMove == TRUE) {
                    if (direction == 1) {
                        fn_80238E08(self->mId);
                        self->mVelocity.x = lbl_805406F4;
                        self->unk_0x2B8 = TRUE;
                    }
                    fn_801F0E34(self, 0x30004, 0);
                    self->unk_0x250.x = lbl_805406E4;
                    self->unk_0x248 = 0;

                    // put the block's tiles into the layer's map
                    if (!self->mHasTiles) {
                        self->mHasTiles = TRUE;

                        Vec3f pos(self->mPos);
                        pos.x += self->mBox.x0;
                        pos.y += self->mBox.y0;
                        pos.x += lbl_80540678;
                        pos.y += lbl_80540678;
                        pos.z = lbl_80540674;

                        Vec3f tilePos(pos);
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
            }
        }
    }
}
#pragma cplusplus reset

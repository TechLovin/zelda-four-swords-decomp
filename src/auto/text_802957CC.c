// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec3f {
    Vec3f(f32 newX, f32 newY, f32 newZ) { set(newX, newY, newZ); }
    Vec3f(const Vec3f& other) { copy(other); }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    void set(const Vec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    void copy(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }
    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    TBox2() {}

    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    void set(f32 newX0, f32 newY0, f32 newX1, f32 newY1) {
        x0 = newX0;
        y0 = newY0;
        x1 = newX1;
        y1 = newY1;
    }
    void move(f32 x, f32 y) {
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

// same actor as in text_80295C40.c and text_802961AC.c
struct UnkActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ TBox2 mBox; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
};

extern "C" {
extern const Vec3f lbl_8046C268[4]; // offset of the tested position by direction, 28 units
extern const Vec3f lbl_8046C298[4]; // offset in front of a player by direction, 16 units
extern void* lbl_8053AC98;
extern const f32 lbl_80540668; // -44.0f
extern const f32 lbl_8054066C; // 44.0f
extern const f32 lbl_80540670; // -32.0f
extern const f32 lbl_80540674; // 0.0f
extern const f32 lbl_80540678; // 8.0f
extern const f32 lbl_8054067C; // 16.0f
extern const f32 lbl_80540680; // -48.0f
extern const f32 lbl_80540684; // 48.0f

UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes);
u8 fn_8023B0F4(s32 player, const TBox2* box, s32 layer, f32 arg3, u8 arg4);
const Vec3f* fn_8023E724(s32 player);           // the player's position
u8 fn_802A1490(void* self, const Vec3f* pos); // whether the tile at a position is free
UnkScene* fn_802D6A9C(void);
}

// whether the actor is inside its layer's box, 32 units away from the edge
static inline bool isInLayerBox(const UnkActor* self) {
    s32 layer = self->mLayer;
    TBox2 box = fn_802D6A9C()->getLayerBox(layer);

    box.expand(lbl_80540670);
    return box.isInside(self->mPos);
}

// whether another actor is at the position
static inline u8 checkList(int layer, const Vec3f* pos, s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, 0);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_802957CC(UnkActor* __restrict self, u8 direction) {
    u8 canMove = TRUE;

    self->mVelocity.set(lbl_8046C268[direction]);
    self->mBox.set(lbl_80540668, lbl_80540668, lbl_8054066C, lbl_8054066C);

    TBox2(fn_802D6A9C()->getLayerBox(self->mLayer)).expand(lbl_80540670); // never used

    Vec3f pos(self->mPos);
    pos.z = lbl_80540674;

    if (direction == 0 || direction == 1) {
        if (direction == 0) {
            pos.x += self->mBox.x1;
            pos.x += lbl_80540678;
        } else {
            pos.x += self->mBox.x0;
            pos.x -= lbl_80540678;
        }
        pos.y += self->mBox.y0;
        pos.y += lbl_80540678;
        for (s32 i = 0; i < 6; i++) {
            if (!fn_802A1490(lbl_8053AC98, &pos) || checkList(self->mLayer, &pos, self->mId) == TRUE) {
                canMove = FALSE;
                break;
            }
            pos.y += lbl_8054067C;
        }
    } else {
        if (direction == 2) {
            pos.y += self->mBox.y1;
            pos.y += lbl_80540678;
        } else {
            pos.y += self->mBox.y0;
            pos.y -= lbl_80540678;
        }
        pos.x += self->mBox.x0;
        pos.x += lbl_80540678;
        for (s32 i = 0; i < 6; i++) {
            if (!fn_802A1490(lbl_8053AC98, &pos) || checkList(self->mLayer, &pos, self->mId) == TRUE) {
                canMove = FALSE;
                break;
            }
            pos.x += lbl_8054067C;
        }
    }

    if (!canMove) {
        TBox2 box;

        canMove = TRUE;
        box.set(self->mBox.x0, self->mBox.y0, self->mBox.x1, self->mBox.y1);
        box.move(self->mPos.x, self->mPos.y);
        for (s32 i = 0; i < 4; i++) {
            if (fn_8023B0F4(i, &box, self->mLayer, lbl_80540674, 0)) {
                Vec3f playerPos(*fn_8023E724(i));

                playerPos.add(Vec3f(lbl_8046C298[direction].x, lbl_8046C298[direction].y, lbl_8046C298[direction].z));
                if (fn_802A1490(lbl_8053AC98, &playerPos) != TRUE || checkList(self->mLayer, &playerPos, self->mId)) {
                    canMove = FALSE;
                }
            }
        }
    }

    self->mVelocity.set(lbl_80540674, lbl_80540674, lbl_80540674);
    self->mBox.set(lbl_80540680, lbl_80540680, lbl_80540684, lbl_80540684);
    return canMove;
}
#pragma cplusplus reset

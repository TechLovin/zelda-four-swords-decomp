// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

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

struct UnkScene {
    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
    u8 getUnk131DF(s32 layer) const { return unk_0x131DF[layer]; }

    /* 0x00000 */ u8 unk_0x00000[0xCC];
    /* 0x000CC */ TBox2 unk_0xCC; // layers 0-7
    /* 0x000DC */ TBox2 unk_0xDC; // layers 8 and up
    /* 0x000EC */ u8 unk_0x000EC[0x131DF - 0xEC];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // side view, by layer
};

struct UnkBF0 {
    /* 0x00 */ u8 unk_0x00[0x4A];
    /* 0x4A */ u8 unk_0x4A;
};

/* Partial player layout: only the fields used here */
struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x344 - 0x14];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 unk_0x0350[0x368 - 0x350];
    /* 0x0368 */ Vec3f unk_0x368; // sliding velocity
    /* 0x0374 */ u8 unk_0x0374[0x3B4 - 0x374];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3FA - 0x3B8];
    /* 0x03FA */ u8 mAnimTimer;
    /* 0x03FB */ u8 mAnimFrame;
    /* 0x03FC */ u8 unk_0x03FC[0x458 - 0x3FC];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x0459[0xBF0 - 0x459];
    /* 0x0BF0 */ UnkBF0* unk_0xBF0;
};

extern "C" {
extern const f32 lbl_8054028C; /* 0.0f */
extern const f32 lbl_8054029C; /* 0.5f */
extern const f32 lbl_805402B0; /* 2.0f */
extern const f32 lbl_805402B8; /* 0.25f */
extern const f32 lbl_805402C0; /* -8.0f */
extern const f32 lbl_805402D4; /* -16.0f */

u16 fn_8022461C(const Vec3f* pos, s32 layer);             /* the tile type at a position */
f32 fn_8022C76C(s32 index);                               /* y input */
bool fn_80246464(UnkPlayer* player);
void fn_8024B298(UnkPlayer* player, s32 arg1, Vec3f* pos); /* gets a position */
u8 fn_80251AEC(UnkPlayer* player, s32 state);             /* requests a state change */
void fn_802685D4(UnkPlayer* player);
void fn_80276E5C(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
}

/* the jump's velocity goes on as sliding velocity */
static inline void startSliding(UnkPlayer* player) {
    player->unk_0x368.set(player->mVelocity.x, player->mVelocity.y, 0.0f);
    player->mVelocity.set(0.0f, 0.0f, 0.0f);
}

static inline void land(UnkPlayer* player) {
    if (fn_80246464(player)) {
        if (fn_80251AEC(player, 8)) {
            startSliding(player);
        }
    } else if (fn_80251AEC(player, 0)) {
        startSliding(player);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8027C6C4(UnkPlayer* self) {
    self->mVelocity.z -= lbl_805402B8;
    if (self->mVelocity.z < lbl_805402C0) {
        self->mVelocity.z = lbl_805402C0;
    }

    s32 layer = self->mLayer;
    if (fn_802D6A9C()->getUnk131DF(layer)) {
        self->mPos.x += self->mVelocity.x;
        self->mPos.y -= self->mVelocity.z;
        self->mPos.z = lbl_8054029C;

        s32 boxLayer = self->mLayer;
        TBox2 box = fn_802D6A9C()->getLayerBox(boxLayer);
        box.expand(lbl_805402D4);
        if (self->mVelocity.z < lbl_8054028C && (self->unk_0xBF0->unk_0x4A != 0 || !box.isInside(self->mPos))) {
            self->mPos.z = lbl_8054028C;
        }
    } else {
        self->mPos.add(self->mVelocity);
        if (self->mVelocity.z < lbl_8054028C && self->mPos.z <= lbl_8054028C) {
            self->mPos.z = lbl_8054028C;
        }
    }

    if (self->mAnimTimer < 6) {
        self->mAnimFrame = 0;
    } else if (self->mAnimTimer < 7) {
        self->unk_0x458 = 1;
        self->mAnimFrame = 1;
    } else if (self->mAnimTimer < 8) {
        self->mAnimFrame = 2;
    } else if (self->mAnimTimer < 9) {
        self->mAnimFrame = 3;
    } else if (self->mAnimTimer < 11) {
        self->mAnimFrame = 4;
    } else {
        self->mAnimFrame = 5;
    }

    if (self->mAnimTimer >= 15) {
        s32 currentLayer = self->mLayer;
        if (fn_802D6A9C()->getUnk131DF(currentLayer) && fn_8022C76C(self->mIndex) != lbl_8054028C) {
            Vec3f pos;

            fn_8024B298(self, 2, &pos);
            pos.y += lbl_805402B0;
            if (fn_8022461C(&pos, self->mLayer) != 2) {
                land(self);
            }
        }
        if (self->mVelocity.z < lbl_8054028C && self->mPos.z <= lbl_8054028C) {
            land(self);
        }
    } else {
        self->mAnimTimer++;
    }
    fn_80276E5C(self);
    fn_802685D4(self);
}
#pragma cplusplus reset

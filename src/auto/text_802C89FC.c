// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
}; // size 0x10

class UnkActor_802C89FC {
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54(s32 pressed);
    /* 0x58 */ virtual void unkVirtual_0x58();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f mBox; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPressedTile;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C; // 0: clears 0x11C once pressed
    /* 0x240 */ u8 unk_0x240[0x250 - 0x240];
    /* 0x250 */ s32 mTileIndex;
    /* 0x254 */ u16 mReleasedTile;
    /* 0x256 */ u8 mLayerOffset;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AC98;
extern const f32 lbl_80540D5C; /* 0.0f */
extern const f32 lbl_80540D68;
extern const f32 lbl_80540D6C;

u16 fn_80226998(const Vec3f* pos, s32 layer);
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3); /* index of the player in the box, or -1 */
void fn_802A3884(void* self, const Vec3f* pos, s32 arg2, s32 layer, s32 tile);
void fn_802A3948(void* self, const Vec3f* pos, s32 arg2, s32 layer, s32 tile);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);
}

static inline void Box2f_set(Box2f* box, f32 minX, f32 minY, f32 maxX, f32 maxY) {
    box->minX = minX;
    box->minY = minY;
    box->maxX = maxX;
    box->maxY = maxY;
}

static inline void Box2f_move(Box2f* box, f32 x, f32 y) {
    box->minX += x;
    box->minY += y;
    box->maxX += x;
    box->maxY += y;
}

static inline void Box2f_setMoved(Box2f* box, const Box2f* src, f32 x, f32 y) {
    box->minX = src->minX;
    box->minY = src->minY;
    box->maxX = src->maxX;
    box->maxY = src->maxY;
    Box2f_move(box, x, y);
}

static inline void UnkActor_getBox(const UnkActor_802C89FC* self, Box2f* box) {
    Box2f_setMoved(box, &self->mBox, self->mPos.x, self->mPos.y);
}

static inline void UnkActor_press(UnkActor_802C89FC* self) {
    s32 pressedTile = self->mPressedTile;

    if (pressedTile == 0x30 || pressedTile == 0x10) {
        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + self->mLayerOffset, self->mTileIndex, pressedTile);
    } else {
        u16 tile = fn_80226998(&self->mPos, self->mLayer);

        if (tile == 0x2) {
            fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer + self->mLayerOffset, 0xB8);
        } else if (tile == 0xDC) {
            fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer + self->mLayerOffset, 0x9E);
        } else if (tile == 0xDD) {
            fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer + self->mLayerOffset, 0x20);
        } else {
            fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer + self->mLayerOffset, (u16)self->mPressedTile);
        }
    }
    self->unkVirtual_0x54(1);
    self->unkVirtual_0x58();
    if (self->unk_0x23C == 0) {
        self->unk_0x11C = 0;
    } else {
        self->mState = 1;
    }
}

static inline void UnkActor_putReleasedTile(UnkActor_802C89FC* self) {
    fn_802A3884(lbl_8053AC98, &self->mPos, 0, self->mLayer + self->mLayerOffset, self->mReleasedTile);
}

extern "C" void fn_802C89FC(UnkActor_802C89FC* self) {
    if (self->mParams >> 27 == 0) {
        Box2f box;
        s32 player;

        Box2f_set(&self->mBox, lbl_80540D68, lbl_80540D68, lbl_80540D6C, lbl_80540D6C);
        UnkActor_getBox(self, &box);
        player = fn_8023AF14(&box, self->mLayer, lbl_80540D5C, 0);
        switch (self->mState) {
        case 0:
            if (player >= 0) {
                UnkActor_press(self);
            }
            break;
        case 1:
            if (player < 0) {
                UnkActor_putReleasedTile(self);
                self->unkVirtual_0x54(0);
                self->mState = 0;
            }
            break;
        }
    } else {
        switch (self->mState) {
        case 0:
            if (self->unkVirtual_0x34() == TRUE) {
                UnkActor_press(self);
            }
            break;
        case 1:
            if (!self->unkVirtual_0x34()) {
                UnkActor_putReleasedTile(self);
                self->unkVirtual_0x54(0);
                self->mState = 0;
            }
            break;
        case 2:
            break;
        case 3:
            UnkActor_putReleasedTile(self);
            self->mState = 0;
            break;
        }
    }
}

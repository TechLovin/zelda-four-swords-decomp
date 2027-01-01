// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up
};

struct UnkStruct_8053AAF8 {
    u32 getRandom() {
        mRandomSeed = mRandomSeed * 0x19660D + 0x3C6EF35F;
        return mRandomSeed;
    }

    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
};

/* same class as in text_8028B850.c */
class UnkActor {
public:
    /* vtable pointer at 0x000 */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();

    /* layer of the target position, from the spawn parameters; 0 if it is on the actor's own */
    s32 getDestLayer() const {
        s32 layer = (mParams >> 24) & 7;

        return layer == 0 ? layer : layer + 7;
    }
    /* target position from the spawn parameters, in 8 unit steps */
    u32 getDestX() const { return ((mParams >> 16) & 0x3F) * 8; }
    u32 getDestY() const { return ((mParams >> 8) & 0x3F) * 8; }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ TBox2 unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x16C - 0x10C];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ s32 unk_0x230; // frame counter, up to 600
    /* 0x234 */ bool unk_0x234;
    /* 0x235 */ u8 unk_0x235[0x238 - 0x235];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ bool unk_0x250;
    /* 0x251 */ bool unk_0x251;
    /* 0x252 */ bool unk_0x252;
    /* 0x253 */ bool unk_0x253;
    /* 0x254 */ bool unk_0x254;
    /* 0x255 */ bool unk_0x255;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ bool unk_0x260;
    /* 0x261 */ u8 unk_0x261;
    /* 0x262 */ bool unk_0x262;
    /* 0x263 */ bool unk_0x263;
    /* 0x264 */ bool unk_0x264;
    /* 0x268 */ Vec3f mDestPos;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_805404C0; /* 0.0f */
extern const f32 lbl_805404CC; /* 1.0f */
extern const f32 lbl_805404D8; /* 8.0f */
extern const f32 lbl_805404F0; /* -8.0f */

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
UnkScene* fn_802D6A9C(void);
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((self->getRandom() >> 9) | 0x3F800000) - lbl_805404CC;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8028BB14(UnkActor* self) {
    self->unk_0x060.x0 = lbl_805404F0;
    self->unk_0x060.y0 = lbl_805404F0;
    self->unk_0x060.x1 = lbl_805404D8;
    self->unk_0x060.y1 = lbl_805404D8;
    self->unk_0x108 = 0;
    self->unk_0x230 = 0;
    self->unk_0x0B0 = 3;
    self->unk_0x23C = 0;
    self->unk_0x238 = 0;
    self->unk_0x248 = 120;
    self->unk_0x234 = false;
    self->unk_0x251 = false;
    self->unk_0x274 = 0;
    self->unk_0x278 = 0;

    const TBox2& destBox = fn_802D6A9C()->getLayerBox(self->getDestLayer());
    f32 destX = destBox.x0;
    f32 destY = destBox.y0;
    f32 fromX;
    f32 fromY;

    if (self->getDestLayer() != 0) {
        const TBox2& box = fn_802D6A9C()->getLayerBox(self->mLayer);

        fromX = box.x0;
        fromY = box.y0;
    } else {
        fromX = fromY = lbl_805404C0;
    }

    if (self->getDestX() == 0 && self->getDestY() == 0) {
        self->mDestPos.x = destX + (self->mPos.x - fromX);
        self->mDestPos.y = destY + (self->mPos.y - fromY);
        self->mDestPos.z = lbl_805404C0;
    } else {
        f32 x = self->getDestX();
        f32 y = self->getDestY();

        self->mDestPos.x = lbl_805404D8 + (x + destX);
        self->mDestPos.y = lbl_805404D8 + (y + destY);
        self->mDestPos.z = lbl_805404C0;
    }

    self->unk_0x252 = false;
    self->unk_0x253 = false;
    self->unk_0x254 = false;
    self->unk_0x255 = false;
    self->unk_0x258 = 0;
    self->unk_0x250 = false;
    self->unk_0x260 = false;
    self->unk_0x262 = false;
    self->unk_0x263 = true;
    self->unk_0x264 = false;
    self->unk_0x24C = (self->mParams >> 4) & 0xF;
    self->unk_0x25C = self->mParams & 7;

    if (self->unk_0x25C == 6) {
        s32 count = fn_80138A30(lbl_8053AAF8);

        if (count >= 2) {
            self->unk_0x25C = (s32)(count * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 1;
        } else {
            self->unk_0x25C = 0;
        }
    } else if (self->unk_0x25C == 5) {
        self->unk_0x260 = true;
    }

    if (self->unk_0x16C == -1) {
        self->unkVirtual_0x10();
    }
}
#pragma cplusplus reset

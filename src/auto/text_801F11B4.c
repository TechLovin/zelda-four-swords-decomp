// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up
};

class UnkActor {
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos);

    /* 0x04 */ s32 mLayer;
    /* 0x08 */ s32 mInitialLayer;
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ Vec3f mPrevPos;
    /* 0x24 */ Vec3f mInitialPos;
    /* 0x30 */ u8 unk_0x30[0x80 - 0x30];
    /* 0x80 */ TBox2 unk_0x80;
    /* 0x90 */ u8 unk_0x90[0x8];
    /* 0x98 */ s32 mDirection;
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const f32 lbl_8053F740;     // 0.0f
extern const f32 lbl_8053F7A4;     // 8.0f

u16 fn_801F6874(s32 direction); // direction to angle
UnkScene* fn_802D6A9C(void);
}

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline void addPolar(Vec3f& pos, f32 distance, u16 angle) {
    f32 offsetX = sinShort(angle) * distance;
    f32 offsetY = cosShort(angle) * distance;

    pos.x += offsetX;
    pos.y += offsetY;
}

static inline const TBox2& getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    return layer < 8 ? scene->unk_0xCC : scene->unk_0xDC;
}

extern "C" BOOL fn_801F11B4(UnkActor* self) {
    BOOL moved = FALSE;

    if (self->unk_0x80.x1 - self->unk_0x80.x0 > lbl_8053F740 && self->unk_0x80.y1 - self->unk_0x80.y0 > lbl_8053F740 &&
        self->unkVirtual_0x4C(self->mLayer, &self->mPos)) {
        s16 angle;
        f32 offsetX;
        f32 offsetY;

        self->mPos.x = self->mPrevPos.x;
        self->mPos.y = self->mPrevPos.y;
        angle = fn_801F6874(self->mDirection);
        offsetX = sinShort(angle - 0x8000);
        offsetY = cosShort(angle - 0x8000);
        offsetX *= lbl_8053F7A4;
        offsetY *= lbl_8053F7A4;
        self->mPos.x += offsetX;
        self->mPos.y += offsetY;
        if (!getLayerBox(self->mLayer).isInside(self->mPos)) {
            self->mLayer = self->mInitialLayer;
            self->mPos.copy(self->mInitialPos);
            self->mPrevPos.copy(self->mInitialPos);
        }
        moved = TRUE;
    }
    return moved;
}

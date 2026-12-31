// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct SinCosEntry {
    f32 sin;
    f32 cos;
};

struct Vec2f {
    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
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

    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

class UnkActorBase {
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
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
};

class UnkActor : public UnkActorBase {
public:
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x94 - 0x48];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x248 - 0x96];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ u8 unk_0x258[0x32C - 0x258];
    /* 0x32C */ Vec2f mTargetPos; // position of the player, or of their leader
    /* 0x334 */ u8 unk_0x334[0x33C - 0x334];
    /* 0x33C */ s16 mAngle;
    /* 0x33E */ u8 unk_0x33E[0x360 - 0x33E];
    /* 0x360 */ Vec2f unk_0x360; // velocity in state 5
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const f32 lbl_8053F860;     // 0.0f

UnkScene* fn_802D6A9C(void);
u8 fn_801CD2F8(s32 index);
// velocity towards the given position, at most maxSpeed long
void fn_801D01A0(UnkActor* self, const Vec2f* target, Vec2f* out, f32 maxSpeed);
void fn_80204FEC(UnkActor* self);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

// Same code as fn_8020609C
static inline bool isOutsideLayerBox(const UnkActor* self) {
    bool isOutside = false;

    if (self->unk_0x094 == 1 && !fn_801CD2F8(self->mLayer) &&
        !fn_802D6A9C()->getLayerBox(self->mLayer).isInside(self->mPos)) {
        isOutside = true;
    }
    return isOutside;
}

void fn_80204FEC(UnkActor* self) {
    Vec2f velocity;

    self->unkVirtual_0x84();
    if (isOutsideLayerBox(self)) {
        self->mVelocity.x = lbl_8053F860;
        self->mVelocity.y = lbl_8053F860;
        return;
    }

    switch (self->mState) {
        case 4:
            break;
        case 3:
        case 7:
            self->mVelocity.x = lbl_8053F860;
            self->mVelocity.y = lbl_8053F860;
            break;
        case 5:
            velocity.x = self->unk_0x360.x;
            velocity.y = self->unk_0x360.y;
            self->mVelocity.x = velocity.x;
            self->mVelocity.y = velocity.y;
            break;
        case 6:
        case 8:
        case 9:
            velocity.set(sinShort(self->mAngle), cosShort(self->mAngle));
            self->mVelocity.x = velocity.x * self->mSpeed;
            self->mVelocity.y = velocity.y * self->mSpeed;
            break;
        default:
            fn_801D01A0(self, &self->mTargetPos, &velocity, self->mSpeed);
            self->mVelocity.x = velocity.x;
            self->mVelocity.y = velocity.y;
            break;
    }
}

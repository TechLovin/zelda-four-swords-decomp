// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    s32 getUnk4() const { return unk_0x4; }
    const Vec3f& getPos() const { return mPos; }

    /* 0x04 */ s32 unk_0x4; // compared with the player's fn_8023DE58
    /* 0x08 */ u8 unk_0x8[0xC - 0x8];
    /* 0x0C */ Vec3f mPos;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ void* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540B48; // 6400.0f, 80 units squared

Vec3f* fn_8023A478(s32 player);
u8 fn_8023A51C(s32 player);
s32 fn_8023DE58(s32 player);
u8 fn_8030C2A8(void* self, const Vec3f* pos);
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 distanceSquared(const Vec3f* a, const Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return square(dx) + square(dy);
}

extern "C" void fn_802B9D10(UnkActor* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023A51C(i) != TRUE) {
            continue;
        }
        if (self->getUnk4() != fn_8023DE58(i)) {
            continue;
        }

        const Vec3f* playerPos = fn_8023A478(i);
        f32 dx = playerPos->x - self->mPos.x;
        f32 dy = playerPos->y - self->mPos.y;
        const Vec3f* pos = &self->getPos();

        if (square(dx) + square(dy) > lbl_80540B48) {
            continue;
        }
        if (self->getUnk4() != 0) {
            self->unkVirtual_0x30(0xFF, 1);
            return;
        }
        if (fn_8030C2A8(lbl_8053AB10->unk_0x24, pos) == TRUE) {
            self->unkVirtual_0x30(0xFF, 1);
            return;
        }
    }
}

#pragma cplusplus reset

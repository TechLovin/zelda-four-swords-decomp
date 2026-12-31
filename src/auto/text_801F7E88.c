// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(f32 x, f32 y) const { return x >= x0 && y >= y0 && x < x1 && y < y1; }
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC;
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ bool unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x194 - 0x11D];
    /* 0x194 */ bool unk_0x194;
};

struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
};

extern "C" UnkScene* fn_802D6A9C(void);

extern "C" void fn_801F7E88(UnkActorManager* self) {
    UnkScene* scene = fn_802D6A9C();
    s32 count = self->mCount;
    s32 i;

    for (i = 0; i < count; i++) {
        UnkActor* actor = self->mActors[i];

        if (actor != NULL && actor->unk_0x11C) {
            if (actor->mLayer != 0 ||
                (actor->unk_0x194 && !scene->unk_0xCC.isInside(actor->mPos.x, actor->mPos.y))) {
                actor->unk_0x11C = false;
            }
        }
    }
}

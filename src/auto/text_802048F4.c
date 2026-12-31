// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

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
    /* 0xCC */ TBox2 unk_0xCC;
};

struct SlotActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ bool unk_0x11C; // active
};

struct SlotActorManager {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ SlotActor* mSlots[10][2];
};

extern "C" {
UnkScene* fn_802D6A9C(void);
u8 fn_80204D44(SlotActor* actor);
}

extern "C" void fn_802048F4(SlotActorManager* self) {
    UnkScene* scene = fn_802D6A9C();
    SlotActor* actor;
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 2; j++) {
            actor = self->mSlots[i][j];
            if (actor != NULL && actor->unk_0x11C && actor->mLayer == 0) {
                if (!scene->unk_0xCC.isInside(actor->mPos) && !fn_80204D44(actor)) {
                    actor->unk_0x11C = false;
                }
            }
        }
    }
}

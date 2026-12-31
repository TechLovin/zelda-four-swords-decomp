// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540768; /* 0.0f */

/* The original is C++: this has virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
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

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f mBounds;
    /* 0x070 */ u8 unk_0x070[0x110 - 0x70];
    /* 0x110 */ s32 unk_0x110; /* a player */
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ s32 mPlayer;
};

extern "C" u8 fn_801F2B20(UnkActor* self, s32 arg1);
extern "C" u8 fn_8022E438(s32 index, s32 otherIndex);
extern "C" u8 fn_80236BEC(s32 index);
extern "C" u8 fn_80238548(s32 index, s32 arg1, Vec3f* pos, s32 arg3);
extern "C" u8 fn_8023B0F4(s32 index, const Box2f* box, s32 layer, f32 arg3, u8 arg4);
extern "C" Vec3f* fn_8023E724(s32 player); /* the player's position */
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8029D4A8(UnkActor* self) {
    const Vec3f* pos = fn_8023E724(self->mPlayer);
    self->mPos.x = pos->x;
    self->mPos.y = pos->y;
    self->mPos.z = pos->z;

    Box2f box;
    box.minX = self->mBounds.minX;
    box.minY = self->mBounds.minY;
    box.maxX = self->mBounds.maxX;
    box.maxY = self->mBounds.maxY;
    box.minX += self->mPos.x;
    box.minY += self->mPos.y;
    box.maxX += self->mPos.x;
    box.maxY += self->mPos.y;

    s32 damage = lbl_8053AAF8->unk_0x7F ? 0 : self->unk_0x114;

    for (s32 i = 0; i < 4; i++) {
        if (!fn_80236BEC(i) && !fn_8022E438(self->unk_0x110, i) && !fn_8022E438(self->mPlayer, i) &&
            fn_8023B0F4(i, &box, self->mLayer, lbl_80540768, 0)) {
            fn_80238548(i, damage, &self->mPos, 4);
            self->unkVirtual_0x24();
            return;
        }
    }

    if (fn_801F2B20(self, 0) || self->mPos.z <= lbl_80540768) {
        self->unkVirtual_0x24();
    }
}
#pragma cplusplus reset

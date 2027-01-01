// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2C4 - 0x14];
    /* 0x02C4 */ Vec3f unk_0x2C4; /* position to return to */
    /* 0x02D0 */ u8 unk_0x2D0[0x3B4 - 0x2D0];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x434 - 0x3B8];
    /* 0x0434 */ u8 unk_0x434;
    /* 0x0435 */ u8 unk_0x435[0x4C0 - 0x435];
    /* 0x04C0 */ Box2f unk_0x4C0;
    /* 0x04D0 */ u8 unk_0x4D0[0xD60 - 0x4D0];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
    /* 0x0D64 */ u8 unk_0xD64[0x11EC - 0xD64];
    /* 0x11EC */ s32 unk_0x11EC; /* player index */
} UnkPlayer;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_8054036C; /* 1.0f */

u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8027E7E0(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
u8 fn_8023EA28(s32 index);
u8 fn_802300EC(s32 index);
u8 fn_8023B0F4(s32 index, const Box2f* box, s32 layer, f32 arg3, u8 arg4);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

void fn_802857F0(UnkPlayer* self) {
    u16 type;
    s32 i;

    if (self->mPos.z > 0.0f && self->unk_0x434 == 0) {
        self->mPos.z = 0.0f;
    }

    type = fn_8022461C(&self->mPos, self->mLayer);
    if (type == 3 || type == 0xE || type == 0x3A) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x503, 1, 1, NULL, NULL, 1, 1.0f);
        self->mLayer = 0;
        self->mPos.x = self->unk_0x2C4.x;
        self->mPos.y = self->unk_0x2C4.y;
        self->mPos.z = self->unk_0x2C4.z;
        fn_8013CC50(self->mLayer, &self->mPos, 0x503, 1, 1, NULL, NULL, 1, 1.0f);
    }

    fn_8027E7E0(self);
    fn_80268B3C(self);

    for (i = 0; i < 4; i++) {
        if (i != self->mIndex && (lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) && !fn_8023EA28(i) && fn_802300EC(i) &&
            fn_8023B0F4(i, &self->unk_0x4C0, self->mLayer, 1.0f, 0) && self->unk_0xD60 < 0) {
            self->unk_0xD60 = i;
            if (fn_80251AEC(self, 0)) {
                self->unk_0x11EC = i;
                fn_801F9484(fn_801F856C(), 'TSNO', self->mLayer, &self->mPos, i & 3, -1, self->mIndex);
                break;
            }
            self->unk_0xD60 = -1;
        }
    }
}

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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f mBox; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x1A0 - 0x70];
    /* 0x1A0 */ u32 mType; // four-character code
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayer; // the player opening it, or -1
    /* 0x238 */ s32 unk_0x238; // index of the amount in lbl_80471438
    /* 0x23C */ s32 unk_0x23C; // id of the 'GMBL' actor
    /* 0x240 */ s32 mTimer;
    /* 0x244 */ s32 mFrame;
    /* 0x248 */ Vec3f unk_0x248;
    /* 0x254 */ u8 unk_0x254;
} UnkActor;

extern void* lbl_8053AC98;
extern void* lbl_8053AD30; /* global instance */
extern const s32 lbl_80471438[5];
extern const f32 lbl_805417A0; /* 0.0f */
extern const f32 lbl_805417A4;
extern const f32 lbl_805417A8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_8022EA0C(s32 player);
s32 fn_8022F340(s32 index);
u8 fn_802300EC(s32 player);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_802308E0(s32 index);
s32 fn_80230CFC(s32 index); /* the player's direction */
void fn_80230FD0(s32 index, s32 arg1);
void fn_802362C4(s32 player, s32 amount);
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3); /* index of the player in the box, or -1 */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023EFEC(s32 index);
void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 layer, u16 tile);
u32 fn_80309D6C(void* self, s32 port, u32 mask);
s32 fn_8030AAF4(s32 player);
void fn_8030FDC0(UnkActor* self, s32 arg1);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void UnkActor_getBox(const UnkActor* self, Box2f* box) {
    box->minX = self->mBox.minX;
    box->minY = self->mBox.minY;
    box->maxX = self->mBox.maxX;
    box->maxY = self->mBox.maxY;
    box->minX += self->mPos.x;
    box->minY += self->mPos.y;
    box->maxX += self->mPos.x;
    box->maxY += self->mPos.y;
}

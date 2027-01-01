// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ s32 unk_0x14; // room column
    /* 0x18 */ s32 unk_0x18; // room row
} UnkScene;

// 'KEY0' actor
typedef struct UnkKeyActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080; // relative to mPos
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x11C - 0xB4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ Vec2f unk_0x230; // start position
    /* 0x238 */ u32 unk_0x238;   // start: type, room, layer
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x260 - 0x244];
    /* 0x260 */ Vec3f unk_0x260;
    /* 0x26C */ s32 unk_0x26C; // layer of unk_0x260
    /* 0x270 */ s32 unk_0x270; // switch
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278; // player
    /* 0x27C */ s32 unk_0x27C; // how it appears
    /* 0x280 */ s32 unk_0x280; // type
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ s32 unk_0x2A4;
    /* 0x2A8 */ u16 unk_0x2A8;
    /* 0x2AA */ u16 unk_0x2AA; // room: column << 8 | row
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u8 unk_0x2AE;
    /* 0x2AF */ u8 unk_0x2AF;
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B1 */ u8 unk_0x2B1;
    /* 0x2B2 */ u8 unk_0x2B2;
    /* 0x2B3 */ u8 unk_0x2B3;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B5 */ u8 unk_0x2B5;
} UnkKeyActor;

extern const f32 lbl_80540C80; /* 4.0f */
extern const f32 lbl_80540C84; /* 6.0f */
extern const f32 lbl_80540C88; /* 8.0f */
extern const f32 lbl_80540CA0; /* -4.0f */
extern const f32 lbl_80540CA4; /* -6.0f */
extern const f32 lbl_80540CA8; /* -8.0f */

u8 fn_8022F9E4(s32 player, s32 arg1, u8 arg2, u8 arg3);
UnkScene* fn_802D6A9C(void);
u8 fn_802D6D70(UnkScene* scene, const Vec2f* pos, const Vec2f* key, u32 params, u32 id);
u8 fn_802D7544(UnkScene* scene, s32 index);
void fn_802D7584(UnkScene* scene, s32 index, u8 value);
u8 fn_802D800C(UnkScene* scene, s32 bit);
u8 fn_802DCD0C(UnkScene* scene);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkRect_set(UnkRect* rect, f32 x1, f32 y1, f32 x2, f32 y2) {
    rect->x1 = x1;
    rect->y1 = y1;
    rect->x2 = x2;
    rect->y2 = y2;
}

static inline void addEntryCopy(const Vec2f* pos, const Vec2f* key, u32 params, u32 id) {
    Vec2f entryPos;
    Vec2f entryKey;

    entryKey = *key;
    entryPos = *pos;
    fn_802D6D70(fn_802D6A9C(), &entryPos, &entryKey, params, id);
}

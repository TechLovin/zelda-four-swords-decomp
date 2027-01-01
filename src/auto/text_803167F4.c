// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkBox;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mType;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mIndex;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244[4];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ UnkBox unk_0x258;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C;
    /* 0x26D */ u8 unk_0x26D[0x270 - 0x26D];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ void* unk_0x278;
} UnkActor;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x66];
    /* 0x66 */ u8 unk_0x66; // one bit for each index
    /* 0x67 */ u8 unk_0x67[0xC8 - 0x67];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern const s32 lbl_804714D8[8];
extern const s32 lbl_804714F8[8];
extern const f32 lbl_80541898; /* -8.0f */
extern const f32 lbl_8054189C;
extern const f32 lbl_805418A0;
extern const f32 lbl_805418A4;
extern const f32 lbl_805418A8;
extern const f32 lbl_805418AC;
extern const f32 lbl_805418B0;
extern const f32 lbl_805418B4;

void* fn_802D6A9C(void);
void fn_802D7844(void* self, u8 value, s32 index);
void fn_80316E50(void* self, s32 layer, const Vec3f* pos);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkBox_set(UnkBox* self, f32 x0, f32 y0, f32 x1, f32 y1) {
    self->x0 = x0;
    self->y0 = y0;
    self->x1 = x1;
    self->y1 = y1;
}

static inline BOOL isIndexBitSet(s32 index) {
    u8 mask = 1 << index;

    return (mask & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x66) != 0;
}

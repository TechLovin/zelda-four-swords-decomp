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

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef f32 Mtx[3][4];

// Tables of this actor's original file (probably one file with text_80354D64.c), by direction.
const Vec2f lbl_804722B0[4] = { { 16.0f, 0.0f }, { -16.0f, 0.0f }, { 0.0f, 16.0f }, { 0.0f, -16.0f } };
const Vec2f lbl_804722D0[4] = { { 0.25f, 0.0f }, { -0.25f, 0.0f }, { 0.0f, 0.25f }, { 0.0f, -0.25f } };
const Vec3f lbl_804722F0[4] = { { 24.0f, 0.0f, 0.0f }, { -24.0f, 0.0f, 0.0f }, { 0.0f, 24.0f, 0.0f }, { 0.0f, -24.0f, 0.0f } };
const Vec3f lbl_80472320[4] = { { 16.0f, 0.0f, 0.0f }, { -16.0f, 0.0f, 0.0f }, { 0.0f, 16.0f, 0.0f }, { 0.0f, -16.0f, 0.0f } };
const char lbl_80472350[] = "yy_1_1maruta1.bti";
const char lbl_80472364[] = "yy_1_1maruta2.bti";
const char lbl_80472378[] = "enemy_gc_sob.bin";

#pragma cplusplus on

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkActor_80355610 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C8 */ s32 unk_0x0C8;
    /* 0x0CC */ u8 unk_0x0CC[0x2C0 - 0xCC];
    /* 0x2C0 */ s32 unk_0x2C0; // 1: the log is drawn turned by 90 degrees
    /* 0x2C4 */ s32 unk_0x2C4; // which log texture
    /* 0x2C8 */ s32 unk_0x2C8; // 0: log, 1: sprite
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_801EFD34 and fn_801F06F0.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_80542790;     // 0.0f
extern const f32 lbl_80542798;     // 1.0f
extern const f32 lbl_8054279C;     // -1.0f

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void fn_801EFD34(UnkActor_80355610* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
void fn_801F06F0(UnkActor_80355610* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);
void fn_80355610(UnkActor_80355610* self);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* sets the 3x3 part to a rotation around the y axis */
static inline void Mtx_setRotationY(Mtx mtx, u16 angle) {
    f32 sin = lbl_8052EBC0[angle >> 5].sin;
    f32 cos = lbl_8052EBC0[angle >> 5].cos;

    mtx[1][1] = lbl_80542798;
    mtx[0][0] = cos;
    mtx[0][2] = sin;
    mtx[2][0] = -sin;
    mtx[2][2] = cos;
    mtx[0][1] = mtx[1][0] = mtx[1][2] = mtx[2][1] = lbl_80542790;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10 = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->mMtx = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

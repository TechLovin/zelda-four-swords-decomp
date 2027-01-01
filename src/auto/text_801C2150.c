// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

#pragma cplusplus on

struct UnkActor {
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
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ Rect unk_0x80;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9;
    /* 0x2AA */ u8 unk_0x2AA[0x2B0 - 0x2AA];
    /* 0x2B0 */ void* unk_0x2B0;
    /* 0x2B4 */ void* unk_0x2B4[3];
    /* 0x2C0 */ u8 unk_0x2C0[0x2D4 - 0x2C0];
    /* 0x2D4 */ void* mTimg;
};

typedef struct UnkStruct_804C7E70 {
    /* 0x00 */ u8 unk_0x00[0x50];
    /* 0x50 */ s32 unk_0x50; /* -1 when unset */
} UnkStruct_804C7E70;

extern const char lbl_80469444[]; /* "jen_8_3.bti" */
extern const char* lbl_8053AC18;  /* texture name */
extern s8 lbl_8053AC1C;           /* lbl_8053AC18 is initialised */
extern const u16 lbl_8053EDA8[4]; /* effect ids 0x4B-0x4D */
extern const f32 lbl_8053EDC0;
extern const f32 lbl_8053EDD0;
extern const f32 lbl_8053EDE8;

#pragma cplusplus on

extern "C" {
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkStruct_804C7E70* fn_801C0D70(void); /* returns the lbl_804C7E70 singleton */
void fn_801D0ED0(UnkActor* self);
void* fn_804032E8(u32 type, const char* name);
void fn_801C2150(UnkActor* self);
}

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

void fn_801C2150(UnkActor* self) {
    s32 i;
    s32 id;

    fn_801D0ED0(self);
    self->unk_0x2A8 = self->unk_0x90 >> 8;
    self->unk_0x2A9 = self->unk_0x90 >> 16;
    Rect_set(&self->unk_0x60, lbl_8053EDC0, lbl_8053EDC0, lbl_8053EDE8, lbl_8053EDE8);
    Rect_copy(&self->unk_0x70, &self->unk_0x60);
    Rect_set(&self->unk_0x80, lbl_8053EDC0, lbl_8053EDC0, lbl_8053EDE8, lbl_8053EDE8);
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053EDD0;
    self->unk_0x258 = lbl_8053EDD0;
    if (!lbl_8053AC1C) {
        lbl_8053AC18 = lbl_80469444;
        lbl_8053AC1C = 1;
    }
    self->mTimg = fn_804032E8('TIMG', lbl_8053AC18);
    if (self->unk_0xB0) {
        self->unk_0x248 = 11;
    } else {
        self->unk_0x2B0 = fn_8013CC50(self->mLayer, &self->mPos, 0x4F, 0, 0, NULL, NULL, 1, lbl_8053EDC0);
        for (i = 0; i < 3; i++) {
            self->unk_0x2B4[i] = fn_8013CC50(self->mLayer, &self->mPos, lbl_8053EDA8[i], 0, 0, NULL, NULL, 1, lbl_8053EDC0);
        }
    }
    id = self->unk_0x198;
    fn_801C0D70()->unk_0x50 = id;
}

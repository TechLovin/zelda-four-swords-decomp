// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkAnim {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ f32 unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x100 - 0x34];
} UnkAnim; // size unknown here

#pragma cplusplus on

/* same object as in text_801247C8.c */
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect mRect; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x108 - 0x70];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ UnkAnim mAnim;
    /* 0x330 */ u8 unk_0x330;
    /* 0x331 */ u8 unk_0x331;
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 unk_0x333; /* unk_0x354 is counting */
    /* 0x334 */ u8 unk_0x334;
    /* 0x335 */ u8 unk_0x335; /* unk_0x378 is counting */
    /* 0x336 */ u8 unk_0x336[0x354 - 0x336];
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ u8 unk_0x358[0x378 - 0x358];
    /* 0x378 */ s32 unk_0x378;
    /* 0x37C */ f32 unk_0x37C;
};

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053C9B4; /* 0.0f */
extern const f32 lbl_8053C9F8;

u8 fn_80121438(UnkActor* self, Vec3f* offset);
void fn_801217EC(UnkActor* self, bool arg1);
void fn_801D1C18(UnkAnim* anim);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
void fn_801F5930(UnkActor* self);
void fn_80239914(UnkRect* rect, s32 arg1, s32 arg2);
u8 fn_8030C210(void* self, Vec3f* pos);
void fn_80124278(UnkActor* self);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

void fn_80124278(UnkActor* self) {
}

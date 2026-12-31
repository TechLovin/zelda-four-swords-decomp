// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ s32 mState;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x234 - 0x10C];
    /* 0x234 */ s32 mTimers[4];
    /* 0x244 */ u8 unk_0x244[0x26C - 0x244];
    /* 0x26C */ f32 mTargetZ;
    /* 0x270 */ u8 unk_0x270[0x274 - 0x270];
    /* 0x274 */ f32 mTargetVelocityX;
    /* 0x278 */ f32 mTargetVelocityY;
} UnkActor;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053E370; // 1.0f
extern const f32 lbl_8053E374; // 0.3f
extern const f32 lbl_8053E378; // 14.0f
extern const f32 lbl_8053E37C; // 64.0f

void fn_801976E8(UnkActor* self);
void fn_801979C4(UnkActor* self);
void fn_80197EB0(UnkActor* self);
void fn_80198828(UnkActor* self);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

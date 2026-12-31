// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    u8 unk_0x0[0x131DF];
    u8 unk_0x131DF[1];
} UnkStruct_802D6A9C;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
UnkStruct_802D6A9C* fn_801F856C(void);
void fn_801F6884(UnkStruct_802D6A9C* self);

void fn_8018A588(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x108) = arg1;
}

u16 fn_8018A590(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 0x94);
}

void fn_8018A598(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x11C) = arg1;
}

void fn_8018A5A0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x98) = arg1;
}

void fn_8018A5A8(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x94) = arg1;
}

u8 fn_8018A5B0(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x11C);
}

void fn_8018A5B8(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_8018A5C8(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xBB) = arg1;
}

void fn_8018A5D0(JPABaseEmitter* self) {
    self->mStatus &= ~4;
}

void fn_8018A5E0(JPABaseEmitter* self) {
    self->mStatus |= 4;
}

JPAEmitterManager* fn_8018A5F0(void) {
    return fn_8013C824()->unk_0x0C;
}

BOOL fn_8018A614(s32 arg0) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << arg0)) != 0;
}

void fn_8018A63C(void) {
    fn_801F6884(fn_801F856C());
}

UnkStruct_802D6A9C* fn_801F856C(void);
void fn_801F68E0(UnkStruct_802D6A9C* self);
void fn_8018A660(void) {
    fn_801F68E0(fn_801F856C());
}


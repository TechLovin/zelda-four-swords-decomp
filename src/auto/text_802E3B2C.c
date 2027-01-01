// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;
typedef struct JPABaseEmitter JPABaseEmitter;

/* layout of the four parts for each type */
typedef struct UnkTable_8046EA10 {
    /* 0x000 */ f32 mPartX[6][4];
    /* 0x060 */ f32 mPartY[6][4];
    /* 0x0C0 */ f32 mEffectX[6][4]; /* from the part */
    /* 0x120 */ f32 mEffectY[6][4];
    /* 0x180 */ u16 mEffectId[6][4]; /* 0 if none */
} UnkTable_8046EA10; // used by other functions from 0x1B0 on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mType;
    /* 0x23C */ s32 mPlayerNum;
    /* 0x240 */ s32 mSwitch;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ Vec3f unk_0x24C;
    /* 0x258 */ Vec3f mPartPos[4];
    /* 0x288 */ s32 unk_0x288[4];
    /* 0x298 */ s32 unk_0x298[4];
    /* 0x2A8 */ s32 unk_0x2A8[4];
    /* 0x2B8 */ u16 mEffectId[4];
    /* 0x2C0 */ u8 unk_0x2C0[0x2C8 - 0x2C0];
    /* 0x2C8 */ JPABaseEmitter* unk_0x2C8[4];
    /* 0x2D8 */ JPABaseEmitter* unk_0x2D8[4];
    /* 0x2E8 */ JPABaseEmitter* unk_0x2E8;
    /* 0x2EC */ JPABaseEmitter* unk_0x2EC;
    /* 0x2F0 */ u8 unk_0x2F0[0x2F4 - 0x2F0];
    /* 0x2F4 */ u8 unk_0x2F4;
} UnkActor; // size unknown here

extern const UnkTable_8046EA10 lbl_8046EA10;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;
extern const f32 lbl_805411C8; /* 1.0f */
extern const f32 lbl_805411CC;
extern const f32 lbl_805411D0;
extern const f32 lbl_805411DC;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_80457E54(void* self, s32 arg1);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

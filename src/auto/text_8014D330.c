// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

/* Same actor as in text_8014CFBC.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060[4];
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x24C - 0x238];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x27C - 0x250];
    /* 0x27C */ f32 unk_0x27C; // effect scale
    /* 0x280 */ u8 unk_0x280[0x294 - 0x280];
    /* 0x294 */ JPABaseEmitter* unk_0x294;
    /* 0x298 */ JPABaseEmitter* unk_0x298;
} UnkActor;

extern void* lbl_8053AAF8;
extern void* lbl_8053AC98;
extern s32 lbl_8049F760[9];
extern const f32 lbl_8053D128; // 0.0f
extern const f32 lbl_8053D130;
extern const f32 lbl_8053D134; // 8.0f
extern const f32 lbl_8053D174; // 2.0f
extern const f32 lbl_8053D17C; // 16.0f
extern const f32 lbl_8053D180;
extern const f32 lbl_8053D184;
extern const f32 lbl_8053D188;
extern const f32 lbl_8053D1A4; // 4.0f

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8014D868(UnkActor* self, const Vec3f* pos);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_8029EDB8(void* arg0, const Vec3f* pos, s32 arg2, s32 layer, Vec3f* outPos);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

static inline s32 UnkActor_getParams(const UnkActor* self) {
    return self->mParams;
}

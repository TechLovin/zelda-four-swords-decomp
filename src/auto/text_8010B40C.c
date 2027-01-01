// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;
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

/* Constructed by fn_8010C00C. */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0xD8 - 0x30];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ u8 unk_0x0DC[0x100 - 0xDC];
    /* 0x100 */ JPABaseEmitter* unk_0x100;
    /* 0x104 */ JPABaseEmitter* unk_0x104;
    /* 0x108 */ u8 unk_0x108[0x11D - 0x108];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x230 - 0x11E];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; // reset when the state changes
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 anim[0x27C - 0x244]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x27C */ JPABaseEmitter* unk_0x27C;
} UnkActor;

extern const f32 lbl_8053C470; /* 0.0f */
extern const f32 lbl_8053C474;
extern const f32 lbl_8053C478; /* 1.0f */
extern const f32 lbl_8053C47C;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

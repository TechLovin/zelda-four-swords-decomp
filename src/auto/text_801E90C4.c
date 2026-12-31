// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8053AB10_0x28;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x3B8 - 0x250];
    /* 0x3B8 */ s32 unk_0x3B8; // actor id
    /* 0x3BC */ u8 unk_0x3BC[0x3C0 - 0x3BC];
    /* 0x3C0 */ JPABaseEmitter* unk_0x3C0;
} UnkActor;

typedef struct UnkStruct_801E6EAC UnkStruct_801E6EAC;

extern const f32 lbl_8053F600;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
void fn_801E6EAC(UnkStruct_801E6EAC* self);
void fn_801E9224(UnkActor* self);
void fn_801EE434(JPABaseEmitter* emitter);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);

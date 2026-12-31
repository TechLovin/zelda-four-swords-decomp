// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xD0];
    /* 0xD0 */ s32 unk_0xD0; /* number of particles */
    /* 0xD4 */ u8 unk_0xD4[0xDC - 0xD4];
    /* 0xDC */ s32 unk_0xDC; /* number of child particles */
    /* 0xE0 */ u8 unk_0xE0[0xF4 - 0xE0];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);

static inline s32 getParticleNumber(JPABaseEmitter* emitter) {
    return emitter->unk_0xD0 + emitter->unk_0xDC;
}

static inline u8 isEnableDeleteEmitter(JPABaseEmitter* emitter) {
    return (emitter->mFlags & 8) && getParticleNumber(emitter) == 0;
}

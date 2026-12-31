// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8013C824 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8013C824;

typedef struct UnkStruct_80438284 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, destroyed by dtor_801F593C */
    /* 0x230 */ JPABaseEmitter* mEmitters[4];
} UnkStruct_80438284;

extern u8 lbl_804B16E0[]; /* vtable */

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void* dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80084580(void* ptr);


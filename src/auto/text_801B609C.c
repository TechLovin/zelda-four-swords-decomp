// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8013C824 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8013C824;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* constructed by fn_802003C4 */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x260]; /* starts with the base class, destroyed by dtor_801F593C */
    /* 0x264 */ Vec3 unk_0x264[4];
    /* 0x294 */ JPABaseEmitter* unk_0x294[3];
    /* 0x2A0 */ JPABaseEmitter* unk_0x2A0[20];
} UnkActor;

extern u8 lbl_804A38D4[]; /* vtable */

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void* dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80084580(void* ptr);


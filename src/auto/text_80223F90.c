// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkMember_80223F90 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_80223F90;

typedef struct UnkActor_80223F90 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_80223F90 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x20];
    /* 0x2B8 */ JPABaseEmitter* unk_0x2B8;
    /* 0x2BC */ void* unk_0x2BC; /* released by fn_801EE434 */
    /* 0x2C0 */ void* unk_0x2C0; /* released by fn_801EE434 */
} UnkActor_80223F90;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */
extern u8 lbl_804A6A00[]; /* vtable */
extern u8 lbl_804A6D00[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
void fn_801CDC8C(void* self, u32 soundId);
void fn_801EE434(void* arg0);


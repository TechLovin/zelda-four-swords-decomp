// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
};

class JPAEmitterManager;
class JPABaseEmitter;

class UnkStruct_8053AB10_0x28 {
public:
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

/* The object lbl_8053AEC8 points to */
class UnkStruct_8053AEC8 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08;
    /* 0x0C */ JPABaseEmitter* unk_0x0C[8];
    /* 0x2C */ JPABaseEmitter* unk_0x2C;
    /* 0x30 */ JPABaseEmitter* unk_0x30;
    /* 0x34 */ UnkObject* unk_0x34;
};

extern "C" {
extern u8 lbl_804B17A0[]; /* UnkStruct_8053AEC8 vtable */
extern UnkStruct_8053AEC8* lbl_8053AEC8;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

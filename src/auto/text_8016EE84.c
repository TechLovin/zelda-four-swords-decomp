// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class JKRHeap;
class JUTTexture;
struct JPAEmitterManager;
struct JPABaseEmitter;

/* Only the virtual destructor (vtable slot 0x30) is known. */
class UnkClass_80191744 {
public:
    /* 0x00 */ u32 unk_0x00;
    /* 0x04 */ u32 unk_0x04;

    /* vtable pointer at 0x08 */
    /* 0x08 */ virtual void unk_vfunc_0x08();
    /* 0x0C */ virtual void unk_vfunc_0x0C();
    /* 0x10 */ virtual void unk_vfunc_0x10();
    /* 0x14 */ virtual void unk_vfunc_0x14();
    /* 0x18 */ virtual void unk_vfunc_0x18();
    /* 0x1C */ virtual void unk_vfunc_0x1C();
    /* 0x20 */ virtual void unk_vfunc_0x20();
    /* 0x24 */ virtual void unk_vfunc_0x24();
    /* 0x28 */ virtual void unk_vfunc_0x28();
    /* 0x2C */ virtual void unk_vfunc_0x2C();
    /* 0x30 */ virtual ~UnkClass_80191744();
};

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

struct UnkStruct_8016EE84_0x140 {
    /* 0x00 */ JPABaseEmitter* mEmitter;
    /* 0x04 */ u8 unk_0x04[0x14];
    /* 0x18 */ UnkClass_80191744* unk_0x18;
}; // size 0x1C

struct UnkStruct_8016EE84 {
    /* 0x000 */ JKRHeap* mHeap;
    /* 0x004 */ u8 unk_0x004[0xF0];
    /* 0x0F4 */ JUTTexture* unk_0x0F4;
    /* 0x0F8 */ JUTTexture* unk_0x0F8;
    /* 0x0FC */ JUTTexture* unk_0x0FC;
    /* 0x100 */ JUTTexture* unk_0x100;
    /* 0x104 */ JUTTexture* unk_0x104;
    /* 0x108 */ JUTTexture* unk_0x108;
    /* 0x10C */ JUTTexture* unk_0x10C;
    /* 0x110 */ JUTTexture* unk_0x110;
    /* 0x114 */ JUTTexture* unk_0x114;
    /* 0x118 */ JUTTexture* unk_0x118;
    /* 0x11C */ JUTTexture* unk_0x11C;
    /* 0x120 */ JUTTexture* unk_0x120;
    /* 0x124 */ JPABaseEmitter* unk_0x124;
    /* 0x128 */ JPABaseEmitter* unk_0x128;
    /* 0x12C */ JPABaseEmitter* unk_0x12C;
    /* 0x130 */ JPABaseEmitter* unk_0x130;
    /* 0x134 */ JPABaseEmitter* unk_0x134;
    /* 0x138 */ JPABaseEmitter* unk_0x138;
    /* 0x13C */ JPABaseEmitter* unk_0x13C;
    /* 0x140 */ UnkStruct_8016EE84_0x140 unk_0x140[4];
};

extern "C" {
void fn_8008383C(JKRHeap* heap);                                    /* virtual call, probably JKRHeap::freeAll */
void dtor_80084580(void* ptr);                                      /* operator delete */
void dtor_80092364(JUTTexture* self, s16 flag);                     /* JUTTexture::~JUTTexture */
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
}
#pragma cplusplus reset

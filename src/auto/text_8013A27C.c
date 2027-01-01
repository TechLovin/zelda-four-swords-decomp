// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JKRHeap;
class JPAEmitterManager;
struct UnkStruct_8016EE84;
struct UnkStruct_80191744;

/* JUtility::TColor */
struct JUTColor {
    JUTColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

class UnkClass_8013A27C_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8013A27C_Member();
};

class UnkClass_80529DEC_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_80529DEC_Member();
    /* 0x0C */ virtual void func_0xC();
};

class UnkClass_8013A27C {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ UnkClass_8013A27C_Member* unk_0x04;
    /* 0x08 */ UnkClass_8013A27C_Member* unk_0x08;
    /* 0x0C */ UnkClass_8013A27C_Member* unk_0x0C;
    /* 0x10 */ UnkClass_8013A27C_Member* unk_0x10;
    /* 0x14 */ UnkClass_8013A27C_Member* unk_0x14;
    /* 0x18 */ UnkClass_8013A27C_Member* unk_0x18;
    /* 0x1C */ UnkClass_8013A27C_Member* unk_0x1C;
    /* 0x20 */ UnkStruct_80191744* unk_0x20;
    /* 0x24 */ UnkStruct_8016EE84* unk_0x24;
    /* 0x28 */ u8 unk_0x28[4];
    /* 0x2C */ UnkClass_8013A27C_Member* unk_0x2C;
    /* 0x30 */ JKRHeap* mHeap;
};

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ UnkClass_80529DEC_Member* unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x4C - 0x14];
    /* 0x04C */ UnkClass_80529DEC_Member* unk_0x04C;
    /* 0x050 */ u8 unk_0x050[0x24B - 0x50];
    /* 0x24B */ u8 unk_0x24B;
    /* 0x24C */ u8 unk_0x24C[0x354 - 0x24C];
}; // size 0x354

extern "C" {
extern void* lbl_8049F080[]; /* UnkClass_8013A27C vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern JKRHeap* lbl_8053AB00;

void fn_8008383C(JKRHeap* heap); /* virtual call, probably JKRHeap::freeAll */
void fn_800839B8(JKRHeap* heap);
s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr);  /* operator delete */
void fn_800EC188(JPAEmitterManager* self);
void fn_8013A884(const JUTColor* color);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
UnkStruct_8016EE84* fn_8016EE84(UnkStruct_8016EE84* self, s16 shouldDelete); /* destructor */
UnkStruct_80191744* fn_80191744(UnkStruct_80191744* self, s16 shouldDelete); /* destructor */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_8013A27C* fn_8013A27C(UnkClass_8013A27C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mVtable = lbl_8049F080;
        JUTColor color(0xFFFFFF00);
        fn_8013A884(&color);
        fn_800EC188(fn_8013C824()->unk_0x0C);
        if (lbl_80529DEC.unk_0x24B != 0) {
            lbl_80529DEC.unk_0x24B = 0;
        }
        if (self->unk_0x2C != NULL) {
            delete self->unk_0x2C;
            self->unk_0x2C = 0;
        }
        if (self->mHeap != NULL) {
            fn_800839B8(self->mHeap);
            fn_8008383C(self->mHeap);
        }
        fn_80083A68(lbl_8053AB00);
        fn_8016EE84(self->unk_0x24, 1);
        self->unk_0x24 = 0;
        fn_80083A68(lbl_8053AB00);
        fn_80191744(self->unk_0x20, 1);
        self->unk_0x20 = 0;
        fn_80083A68(lbl_8053AB00);
        delete self->unk_0x1C;
        self->unk_0x1C = 0;
        fn_80083A68(lbl_8053AB00);
        delete self->unk_0x18;
        self->unk_0x18 = 0;
        fn_80083A68(lbl_8053AB00);
        delete self->unk_0x14;
        self->unk_0x14 = 0;
        fn_80083A68(lbl_8053AB00);
        delete self->unk_0x10;
        self->unk_0x10 = 0;
        fn_80083A68(lbl_8053AB00);
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        fn_80083A68(lbl_8053AB00);
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        fn_80083A68(lbl_8053AB00);
        delete self->unk_0x0C;
        self->unk_0x0C = 0;
        if (lbl_80529DEC.unk_0x010 != NULL) {
            lbl_80529DEC.unk_0x010->func_0xC();
            lbl_80529DEC.unk_0x010 = 0;
        }
        if (lbl_80529DEC.unk_0x04C != NULL) {
            lbl_80529DEC.unk_0x04C->func_0xC();
            lbl_80529DEC.unk_0x04C = 0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

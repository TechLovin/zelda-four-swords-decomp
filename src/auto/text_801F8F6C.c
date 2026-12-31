// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JKRHeap JKRHeap;

#pragma cplusplus on
/* sound object, constructed by fn_804578F4 */
class UnkCallBack_804578F4 {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual ~UnkCallBack_804578F4();
    /* 0x0C */ u8 unk_0x0C[0x50];
}; /* size = 0x5C */

class UnkActor_801F8F6C {
public:
    /* 0x000 */ // vtable
    /* 0x08 */ virtual ~UnkActor_801F8F6C();
};

/* The actor manager */
typedef struct UnkStruct_801F8F6C {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ JKRHeap* mHeap;
    /* 0x0008 */ UnkActor_801F8F6C* mActors[0x400];
    /* 0x1008 */ s32 mCount;
    /* 0x100C */ UnkCallBack_804578F4* unk_0x100C[0x400]; /* one for each actor */
    /* 0x200C */ UnkCallBack_804578F4* unk_0x200C;
    /* 0x2010 */ u8 unk_0x2010[0x3044 - 0x2010];
    /* 0x3044 */ s32 columnCount;
    /* 0x3048 */ s32 rowCount;
    /* 0x304C */ u32* rowKeys;
    /* 0x3050 */ void* unk_0x3050;
    /* 0x3054 */ u32* columnKeys;
    /* 0x3058 */ u32* values;
} UnkStruct_801F8F6C;

extern "C" {
extern u8 lbl_804A5800[0x10]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void fn_800845A4(void* ptr);   /* operator delete[] */
void fn_8008383C(JKRHeap* heap); /* virtual call, probably JKRHeap::freeAll */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_801F8F6C* fn_801F8F6C(UnkStruct_801F8F6C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A5800;
        delete self->unk_0x200C;
        for (s32 i = 0x3FF; i >= 0; i--) {
            delete self->unk_0x100C[i];
        }
        for (s32 i = 0x3FF; i >= 0; i--) {
            if (self->mActors[i] != 0) {
                delete self->mActors[i];
                self->mActors[i] = 0;
            }
        }
        fn_800845A4(self->rowKeys);
        fn_800845A4(self->unk_0x3050);
        fn_800845A4(self->columnKeys);
        fn_800845A4(self->values);
        fn_8008383C(self->mHeap);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

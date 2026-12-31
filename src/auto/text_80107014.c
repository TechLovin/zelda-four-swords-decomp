// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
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

typedef struct UnkActor_80107014 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x23C];
    /* 0x240 */ void* unk_0x240;
    /* 0x244 */ UnkCallBack_804578F4* unk_0x244;
} UnkActor_80107014;

extern "C" {
extern u8 lbl_8049CC98[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkActor_80107014* fn_80107014(UnkActor_80107014* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049CC98;
        fn_801EE434(self->unk_0x240);
        self->unk_0x240 = 0;
        if (self->unk_0x244 != 0) {
            delete self->unk_0x244;
            self->unk_0x244 = 0;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

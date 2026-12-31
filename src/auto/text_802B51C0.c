// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_802B51C0_230 {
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
    /* 0x30 */ virtual ~UnkClass_802B51C0_230();
};

struct UnkStruct_802B51C0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ UnkClass_802B51C0_230* unk_0x230;
    /* 0x234 */ void* unk_0x234;
    /* 0x238 */ void* unk_0x238;
    /* 0x23C */ void* unk_0x23C;
};

struct UnkStruct_8016A3AC {
    /* 0x000 */ u8 unk_0x000[0x1EE];
    /* 0x1EE */ u8 unk_0x1EE;
};

extern "C" {
extern void* lbl_804A8638[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
UnkStruct_8016A3AC* fn_8016A3AC(void);
void fn_801EE434(void* arg0);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_802B51C0* fn_802B51C0(UnkStruct_802B51C0* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A8638;

        UnkStruct_8016A3AC* temp = fn_8016A3AC();
        temp->unk_0x1EE = 0;

        if (self->unk_0x234 != NULL) {
            fn_801EE434(self->unk_0x234);
        }
        if (self->unk_0x238 != NULL) {
            fn_801EE434(self->unk_0x238);
        }
        if (self->unk_0x23C != NULL) {
            fn_801EE434(self->unk_0x23C);
        }
        if (self->unk_0x230 != NULL) {
            delete self->unk_0x230;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

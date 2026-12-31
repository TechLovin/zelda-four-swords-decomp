// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class OwnedObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~OwnedObject();
};

struct UnkStruct_8053AD78 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ OwnedObject* unk_0x04;
    /* 0x008 */ u8 unk_0x08[0x10C];
    /* 0x114 */ OwnedObject* unk_0x114[4];
    /* 0x124 */ u8 unk_0x124[0x30];
    /* 0x154 */ OwnedObject* unk_0x154;
};

extern "C" {
extern u8 lbl_804AF070[];                /* vtable */
extern UnkStruct_8053AD78* lbl_8053AD78; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AD78* fn_8038D90C(UnkStruct_8053AD78* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF070;
        if (lbl_8053AD78 != NULL) {
            for (s32 i = 0; i < 4; i++) {
                if (self->unk_0x114[i] != NULL) {
                    delete self->unk_0x114[i];
                    self->unk_0x114[i] = 0;
                }
            }
            delete self->unk_0x154;
            self->unk_0x154 = 0;
            delete self->unk_0x04;
            self->unk_0x04 = 0;
            lbl_8053AD78 = 0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

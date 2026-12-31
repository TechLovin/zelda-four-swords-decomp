// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkPlayer {
public:
    /* 0x00 vtable */
    virtual ~UnkPlayer(); /* 0x08 */
};

struct UnkPlayerManager {
    /* 0x00 */ const void* vtable;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
};

extern "C" const u8 lbl_804A6F28[];        /* vtable */
extern "C" UnkPlayerManager* lbl_8053AC90; /* the instance */
extern "C" void* lbl_8053AF80;
extern "C" void dtor_80084580(void* ptr); /* operator delete */
extern "C" void fn_8045815C(void* arg0, s32 arg1);

extern "C" UnkPlayerManager* fn_8023F7F8(UnkPlayerManager* self, s16 shouldDelete) {
    s32 i;

    if (self != 0) {
        self->vtable = lbl_804A6F28;
        fn_8045815C(lbl_8053AF80, 0);
        for (i = 0; i < 4; i++) {
            if (self->unk_0x4[i] != 0) {
                delete self->unk_0x4[i];
            }
        }
        lbl_8053AC90 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

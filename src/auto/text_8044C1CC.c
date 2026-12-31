// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

class Child_8044C1CC {
public:
    virtual ~Child_8044C1CC(); /* 0x08 */
};

struct Manager_8044C1CC {
    /* 0x0 */ void* vtbl;
    /* 0x4 */ Child_8044C1CC* children[2];
};

extern "C" {
extern u8 lbl_804B1D20[];              /* vtable */
extern Manager_8044C1CC* lbl_8053AF38; /* the instance */

void dtor_80084580(void* ptr); /* operator delete */
}

/* destructor */
extern "C" Manager_8044C1CC* fn_8044C1CC(Manager_8044C1CC* self, s16 flag) {
    if (self != 0) {
        self->vtbl = lbl_804B1D20;
        for (s32 i = 0; i < 2; i++) {
            delete self->children[i];
            self->children[i] = 0;
        }
        lbl_8053AF38 = 0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

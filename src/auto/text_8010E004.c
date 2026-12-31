// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8010E004 {
    /* 0x0 */ void* vtable;
} UnkStruct_8010E004;

extern u8 lbl_8049D140[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80118798(void* manager, void* object);

UnkStruct_8010E004* dtor_8010E004(UnkStruct_8010E004* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049D140;
        fn_80118798(fn_8011921C(), self);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

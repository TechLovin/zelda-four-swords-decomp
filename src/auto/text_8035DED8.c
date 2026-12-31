// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void* lbl_804A5958[];
extern void* lbl_804AD6F0[];
void* dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80084580(void* ptr);                                      /* operator delete */
void* fn_8035DED8(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_804AD6F0;
        if (self != NULL) {
            *self = lbl_804A5958;
            dtor_801F593C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

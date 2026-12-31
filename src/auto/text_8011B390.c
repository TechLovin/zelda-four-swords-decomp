// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void* lbl_8049DB90[];
void* dtor_8010E004(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_8011B390(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_8049DB90;
        dtor_8010E004(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

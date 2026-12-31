// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

extern void fn_8038D4A8(void);
extern void fn_8043D5F0(UnkClass_8053AED0* self);

void fn_80139C5C(void) {
    fn_8043D5F0(lbl_8053AED0);
    fn_8038D4A8();
}

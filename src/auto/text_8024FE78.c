// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern u8 fn_8024F63C(void* self);
extern u8 fn_80243C64(void* self);
u8 fn_8024FE78(void* self) {
    if (fn_8024F63C(self)) {
        return fn_80243C64(self);
    }
    return 0;
}

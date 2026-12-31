// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

f64 fn_8006FCD4(f64 x); // cos
f64 fn_8007023C(f64 x); // sin

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}


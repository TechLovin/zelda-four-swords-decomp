// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
extern f64 fn_8006F950(f64 x);                                               /* atan */
extern f64 fn_8006FCD4(f64 x);                                               /* cos */
extern f64 fn_8007023C(f64 x);                                               /* sin */
extern f64 fn_80070314(f64 x);                                               /* asin */
extern void fn_80093758(SinCosEntry* self);

extern SinCosEntry lbl_8052EBC0[2048]; /* JMath sin/cos table */
extern f32 lbl_80534C00[1025];         /* JMath atan table */
extern f32 lbl_80535C20[1025];         /* JMath asin/acos table */

/* JGeometry's TAngleConstant_<f32>::RADIAN_DEG360 */
static inline f32 RADIAN_DEG360(void) { return 6.2831855f; }

static inline void TSinCosTable_init(SinCosEntry* table) {
    s32 i;

    for (i = 0; i < 2048; i++) {
        f64 angle = i * (f64)RADIAN_DEG360() / 2048;
        table[i].sin = fn_8007023C(angle);
        table[i].cos = fn_8006FCD4(angle);
    }
}

static inline void TAtanTable_init(f32* table) {
    u32 i;

    for (i = 0; i < 1024; i++) {
        table[i] = fn_8006F950((s32)i / 1024.0);
    }
    table[0] = 0.0f;
    table[1024] = 0.7853982f;
}

static inline void TAsinAcosTable_init(f32* table) {
    s32 i;

    for (i = 0; i < 1024; i++) {
        table[i] = fn_80070314(i / 1024.0);
    }
    table[0] = 0.0f;
    table[1024] = 0.7853982f;
}

void fn_80093598(void) {
    fn_80066FFC(lbl_8052EBC0, fn_80093758, NULL, sizeof(SinCosEntry), 2048);
    TSinCosTable_init(lbl_8052EBC0);
    TAtanTable_init(lbl_80534C00);
    TAsinAcosTable_init(lbl_80535C20);
}
__declspec(section ".ctors") extern void (*const fn_80093598_reference)(void) = fn_80093598;

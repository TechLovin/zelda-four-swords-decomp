// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3_80204638 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_80204638;

/* The table of fn_80204834 and fn_80204A20. */
typedef struct SlotTable {
    /* 0x00 */ u8 unk_0x0;
    /* 0x04 */ void* unk_0x4[10][2]; /* actors */
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ Vec3_80204638 unk_0x58[10];
} SlotTable;

extern SlotTable lbl_804CADE0;
extern s8 lbl_8053AC58; /* lbl_804CADE0 is initialised */

void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

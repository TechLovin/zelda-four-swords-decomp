// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct DestructorChain {
    /* 0x0 */ struct DestructorChain* next;
    /* 0x4 */ void* destructor;
    /* 0x8 */ void* object;
} DestructorChain;

typedef struct GlobalObject {
    /* 0x0 */ u8 unk_0x0[0x10];
} GlobalObject;

typedef struct Vec3_80204638 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_80204638;

/* The table of fn_80204638 (text_80204638.c). */
typedef struct SlotTable {
    /* 0x00 */ u8 unk_0x0;
    /* 0x04 */ void* unk_0x4[10][2]; /* actors */
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ Vec3_80204638 unk_0x58[10];
} SlotTable;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void fn_80028974(GlobalObject* object);
extern void* fn_80021D0C(GlobalObject* object, s16 flag);
extern void* fn_80021CB8(GlobalObject* object, s16 flag);
extern void* fn_80021C64(GlobalObject* object, s16 flag);
extern void* fn_80021C10(GlobalObject* object, s16 flag);
extern void* fn_80021BBC(GlobalObject* object, s16 flag);
extern void* fn_80021B68(GlobalObject* object, s16 flag);
extern void* fn_80021B14(GlobalObject* object, s16 flag);
extern void* fn_80021AC0(GlobalObject* object, s16 flag);
extern void* fn_80021A6C(GlobalObject* object, s16 flag);

// This is the static initialiser of the file that holds fn_80204638 (text_80204638.c): that function's
// table comes first in the .bss.
// C++ keeps them in this order (C sorts them by first use).
#pragma cplusplus on
SlotTable lbl_804CADE0;
DestructorChain lbl_804CAEB0;
DestructorChain lbl_804CAEBC;
DestructorChain lbl_804CAEC8;
DestructorChain lbl_804CAED4;
DestructorChain lbl_804CAEE0;
DestructorChain lbl_804CAEEC;
DestructorChain lbl_804CAEF8;
DestructorChain lbl_804CAF04;
DestructorChain lbl_804CAF10;
#pragma cplusplus reset

extern GlobalObject lbl_804B21AC;
extern GlobalObject lbl_804B21BC;
extern GlobalObject lbl_804B21CC;
extern GlobalObject lbl_804B21DC;
extern GlobalObject lbl_804B21EC;
extern GlobalObject lbl_804B21FC;
extern GlobalObject lbl_804B220C;
extern GlobalObject lbl_804B221C;
extern GlobalObject lbl_804B222C;
extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;
extern s8 lbl_8053A2AF;
extern s8 lbl_8053A2B0;
extern s8 lbl_8053A2B1;
extern s8 lbl_8053A2B2;
extern s8 lbl_8053A2B3;
extern s8 lbl_8053A2B4;


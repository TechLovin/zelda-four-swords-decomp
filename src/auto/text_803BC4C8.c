// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

/* one 0x2000-byte block of the memory card file (see fn_803BAE68) */
typedef struct UnkSaveBlock_8051E2C0 {
    /* 0x0000 */ u8 unk_0x0000[3];
    /* 0x0003 */ u8 unk_0x0003;
    /* 0x0004 */ u8 unk_0x0004;
    /* 0x0005 */ u8 unk_0x0005[0x2000 - 5];
} UnkSaveBlock_8051E2C0; // size 0x2000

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

// This is a static initialiser: the .bss of its file starts with the memory card buffers.
// C++ keeps them in this order (C sorts them by first use).
#pragma cplusplus on
UnkSaveBlock_8051E2C0 lbl_8051E2C0;
u8 lbl_805202C0[0x7AAC]; // not split up yet
DestructorChain lbl_80527D6C;
DestructorChain lbl_80527D78;
DestructorChain lbl_80527D84;
DestructorChain lbl_80527D90;
DestructorChain lbl_80527D9C;
DestructorChain lbl_80527DA8;
DestructorChain lbl_80527DB4;
DestructorChain lbl_80527DC0;
DestructorChain lbl_80527DCC;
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


// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void fn_80028974(GlobalObject* object);

extern void* fn_80021D0C(GlobalObject* object, s16 flag);
extern void* fn_80021CB8(GlobalObject* object, s16 flag);
extern void* fn_80021C64(GlobalObject* object, s16 flag);
extern void* fn_80021BBC(GlobalObject* object, s16 flag);
extern void* fn_80021B68(GlobalObject* object, s16 flag);
extern void* fn_80021B14(GlobalObject* object, s16 flag);
extern void* fn_80021AC0(GlobalObject* object, s16 flag);
extern void* fn_80021A6C(GlobalObject* object, s16 flag);

// Sound ids (JAISoundID in text_8045B030.c), filled at startup.
static u32 lbl_8052DEE0[49];

static DestructorChain lbl_8052DFA4;
static DestructorChain lbl_8052DFB0;
static DestructorChain lbl_8052DFBC;
static DestructorChain lbl_8052DFC8;
static DestructorChain lbl_8052DFD4;
static DestructorChain lbl_8052DFE0;
static DestructorChain lbl_8052DFEC;
static DestructorChain lbl_8052DFF8;

extern GlobalObject lbl_804B21AC;
extern GlobalObject lbl_804B21BC;
extern GlobalObject lbl_804B21CC;
extern GlobalObject lbl_804B21EC;
extern GlobalObject lbl_804B21FC;
extern GlobalObject lbl_804B220C;
extern GlobalObject lbl_804B221C;
extern GlobalObject lbl_804B222C;

extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;
extern s8 lbl_8053A2B0;
extern s8 lbl_8053A2B1;
extern s8 lbl_8053A2B2;
extern s8 lbl_8053A2B3;
extern s8 lbl_8053A2B4;

void fn_8045B6F8(void) {
    lbl_8052DEE0[0] = 0x01000002;
    lbl_8052DEE0[1] = 0x00000003;
    lbl_8052DEE0[2] = 0x00020011;
    lbl_8052DEE0[3] = 0x00020034;
    lbl_8052DEE0[4] = 0x00000009;
    lbl_8052DEE0[5] = 0x00030009;
    lbl_8052DEE0[6] = 0x00000012;
    lbl_8052DEE0[7] = 0x000400B9;
    lbl_8052DEE0[8] = 0x00050004;
    lbl_8052DEE0[9] = 0x0005000D;
    lbl_8052DEE0[10] = 0x01000023;
    lbl_8052DEE0[11] = 0x00000042;
    lbl_8052DEE0[12] = 0x00060000;
    lbl_8052DEE0[13] = 0x00060001;
    lbl_8052DEE0[14] = 0x00060002;
    lbl_8052DEE0[15] = 0x00060003;
    lbl_8052DEE0[16] = 0x00060004;
    lbl_8052DEE0[17] = 0x00060005;
    lbl_8052DEE0[18] = 0x00060006;
    lbl_8052DEE0[19] = 0x00060007;
    lbl_8052DEE0[20] = 0x00060008;
    lbl_8052DEE0[21] = 0x00060009;
    lbl_8052DEE0[22] = 0x0006000A;
    lbl_8052DEE0[23] = 0x0006000B;
    lbl_8052DEE0[24] = 0x0006000C;
    lbl_8052DEE0[25] = 0x0006000D;
    lbl_8052DEE0[26] = 0x0006000E;
    lbl_8052DEE0[27] = 0x0006000F;
    lbl_8052DEE0[28] = 0x00060010;
    lbl_8052DEE0[29] = 0x00060011;
    lbl_8052DEE0[30] = 0x00060012;
    lbl_8052DEE0[31] = 0x00060013;
    lbl_8052DEE0[32] = 0x00060014;
    lbl_8052DEE0[33] = 0x00060015;
    lbl_8052DEE0[34] = 0x00060016;
    lbl_8052DEE0[35] = 0x00060017;
    lbl_8052DEE0[36] = 0x00060018;
    lbl_8052DEE0[37] = 0x00060019;
    lbl_8052DEE0[38] = 0x0006001A;
    lbl_8052DEE0[39] = 0x0000003A;
    lbl_8052DEE0[40] = 0x0000003B;
    lbl_8052DEE0[41] = 0x0006001B;
    lbl_8052DEE0[42] = 0x0006001C;
    lbl_8052DEE0[43] = 0x0006001D;
    lbl_8052DEE0[44] = 0x0006001E;
    lbl_8052DEE0[45] = 0x0006001F;
    lbl_8052DEE0[46] = 0x00060020;
    lbl_8052DEE0[47] = 0x00060021;
    lbl_8052DEE0[48] = 0x00060022;
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_8052DFA4);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_8052DFB0);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_8052DFBC);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_8052DFC8);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_8052DFD4);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_8052DFE0);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_8052DFEC);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_8052DFF8);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8045B6F8_reference)(void) = fn_8045B6F8;

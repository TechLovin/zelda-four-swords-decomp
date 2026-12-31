// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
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
extern void* fn_8003D584(GlobalObject* object, s16 flag);
extern void* fn_8003D530(GlobalObject* object, s16 flag);
extern void* fn_8003D4DC(GlobalObject* object, s16 flag);
extern void* fn_80021BBC(GlobalObject* object, s16 flag);
extern void* fn_8003D488(GlobalObject* object, s16 flag);
extern void* fn_80021C10(GlobalObject* object, s16 flag);
static DestructorChain lbl_804B4C28;
static DestructorChain lbl_804B214C;
static DestructorChain lbl_804B2158;
static DestructorChain lbl_804B2164;
static DestructorChain lbl_804B2170;
static DestructorChain lbl_804B217C;
static DestructorChain lbl_804B2188;
static DestructorChain lbl_804B2194;
static DestructorChain lbl_804B21A0;
extern GlobalObject lbl_804B21AC;
extern GlobalObject lbl_804B21BC;
extern GlobalObject lbl_804B21CC;
extern GlobalObject lbl_8052E78C;
extern GlobalObject lbl_8052E79C;
extern GlobalObject lbl_8052E7AC;
extern GlobalObject lbl_804B21EC;
extern GlobalObject lbl_8052E7BC;
extern GlobalObject lbl_804B21DC;
extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;
extern s8 lbl_8053A3C0;
extern s8 lbl_8053A3C1;
extern s8 lbl_8053A3C2;
extern s8 lbl_8053A2B0;
extern s8 lbl_8053A3C3;
extern s8 lbl_8053A2AF;
void fn_8003D264(void) {
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_804B4C28);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804B214C);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804B2158);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A3C0) {
        fn_80028974(&lbl_8052E78C);
        __register_global_object(&lbl_8052E78C, fn_8003D584, &lbl_804B2164);
        lbl_8053A3C0 = 1;
    }
    if (!lbl_8053A3C1) {
        fn_80028974(&lbl_8052E79C);
        __register_global_object(&lbl_8052E79C, fn_8003D530, &lbl_804B2170);
        lbl_8053A3C1 = 1;
    }
    if (!lbl_8053A3C2) {
        fn_80028974(&lbl_8052E7AC);
        __register_global_object(&lbl_8052E7AC, fn_8003D4DC, &lbl_804B217C);
        lbl_8053A3C2 = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_804B2188);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A3C3) {
        fn_80028974(&lbl_8052E7BC);
        __register_global_object(&lbl_8052E7BC, fn_8003D488, &lbl_804B2194);
        lbl_8053A3C3 = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_804B21A0);
        lbl_8053A2AF = 1;
    }
}

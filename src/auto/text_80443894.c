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

// Pointer to member function, as the compiler lays it out.
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtblOffset;
    void* func;
} MemberFuncPtr;

extern void fn_804435B8(void);
extern void fn_804434B8(void);
extern void fn_80443494(void);

// Pointer-to-member constants (one object each), copied into the state table at startup.
static MemberFuncPtr lbl_804B1AA0 = { 0, -1, fn_804435B8 };
static MemberFuncPtr lbl_804B1AAC = { 0, -1, fn_804434B8 };
static MemberFuncPtr lbl_804B1AB8 = { 0, -1, fn_80443494 };
static MemberFuncPtr lbl_804B1AC4[3] = { 0 };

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

static DestructorChain lbl_8052CC00;
static DestructorChain lbl_8052CC0C;
static DestructorChain lbl_8052CC18;
static DestructorChain lbl_8052CC24;
static DestructorChain lbl_8052CC30;
static DestructorChain lbl_8052CC3C;
static DestructorChain lbl_8052CC48;
static DestructorChain lbl_8052CC54;
static DestructorChain lbl_8052CC60;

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


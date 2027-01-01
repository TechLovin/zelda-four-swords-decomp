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

// Pointer to member function, as the compiler lays it out.
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtblOffset;
    void* func;
} MemberFuncPtr;

extern void fn_8035D6C4(void);
extern void fn_8035D4B8(void);
extern void fn_8035D1CC(void);
extern void fn_8035CF50(void);
extern void fn_8035CAF8(void);
extern void fn_8035C940(void);
extern void fn_8035CE78(void);
extern void fn_8035CDC0(void);
extern void fn_8035CD00(void);

// Pointer-to-member constants (one object each), copied into the tables at startup.
static MemberFuncPtr lbl_804AD4E0 = { 0, -1, fn_8035D6C4 };
static MemberFuncPtr lbl_804AD4EC = { 0, -1, fn_8035D4B8 };
static MemberFuncPtr lbl_804AD4F8 = { 0, -1, fn_8035D1CC };
static MemberFuncPtr lbl_804AD504 = { 0, -1, fn_8035CF50 };
static MemberFuncPtr lbl_804AD510 = { 0, -1, fn_8035CAF8 };
static MemberFuncPtr lbl_804AD51C = { 0, -1, fn_8035C940 };
static MemberFuncPtr lbl_804AD528[6] = { 0 }; // state functions, called by fn_8035DA78
static MemberFuncPtr lbl_804AD570 = { 0, -1, fn_8035CE78 };
static MemberFuncPtr lbl_804AD57C = { 0, -1, fn_8035CDC0 };
static MemberFuncPtr lbl_804AD588 = { 0, -1, fn_8035CD00 };
static MemberFuncPtr lbl_804AD594[3] = { 0 }; // path functions, called by fn_8035CF50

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

static DestructorChain lbl_8050BBF8;
static DestructorChain lbl_8050BC04;
static DestructorChain lbl_8050BC10;
static DestructorChain lbl_8050BC1C;
static DestructorChain lbl_8050BC28;
static DestructorChain lbl_8050BC34;
static DestructorChain lbl_8050BC40;
static DestructorChain lbl_8050BC4C;
static DestructorChain lbl_8050BC58;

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

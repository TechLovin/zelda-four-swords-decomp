// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

const char lbl_80475670[] = "gb_ch_obj_base_sch.szs";
const char lbl_80475688[] = "gb_ch_obj_tr_schE.szs";
const char lbl_804756A0[] = "cu_cl_obj_base_scl.szs";
const char lbl_804756B8[] = "player_sch.szs";
const char lbl_804756C8[] = "gals_sch.szs";

#pragma cplusplus on
struct JKRHeap;
struct UnkStruct_80458090;

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xA4 - 0x80];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_802F9714 {
    /* 0x0000 */ u8 unk_0x0000[0x2364];
    /* 0x2364 */ u8 unk_0x2364;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_802F9714* unk_0x20;
    /* 0x24 */ u8 unk_0x24[0x2C - 0x24];
    /* 0x2C */ void* unk_0x2C;
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u32 unk_0x58; // sound ID of the current music
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ JKRHeap* unk_0x008;
    /* 0x00C */ UnkStruct_80458090* unk_0x00C;
    /* 0x010 */ u8 unk_0x010[0x242 - 0x10];
    /* 0x242 */ u8 unk_0x242; // object graphics are loaded
    /* 0x243 */ u8 unk_0x243[0x248 - 0x243];
    /* 0x248 */ u8 unk_0x248;
}; // only the start is known

struct UnkStruct_804122F4 {
    /* 0x000 */ u8 unk_0x000[0x66C];
}; // size 0x66C

struct UnkStruct_8041787C {
    /* 0x000 */ u8 unk_0x000[0x154];
}; // size 0x154

struct UnkStruct_8053AD80 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ UnkStruct_804122F4* unk_0x4;
    /* 0x8 */ UnkStruct_8041787C* unk_0x8;
}; // allocated with size 0x10

extern "C" {
extern u8 lbl_804AF480[]; /* UnkStruct_8053AD80 vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AD80* lbl_8053AD80;
extern UnkStruct_8053AF80* lbl_8053AF80; // sound manager

s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void* fn_80084370(u32 size);    /* operator new */
void fn_80158B3C(void* self);
void fn_802F93F4(UnkStruct_802F9714* self, void* src, s32 offset, s32 index, s32 dstOffset, u32 size, u8 rotate);
void fn_802F9714(UnkStruct_802F9714* self, void* src, s32 offset, s32 index, s32 dstOffset, u32 size);
void fn_802FF798(UnkStruct_802F9714* self);
void* fn_804122F4(void* self); /* constructor */
void* fn_8041787C(void* self); /* constructor */
void fn_80458090(void* self);
u8 fn_804580DC(UnkStruct_80458090* self, u8 index);
void fn_80458408(void* self, s32 soundId, u8 enabled);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

class UnkClass_804122F4 : public UnkStruct_804122F4 {
public:
    void* operator new(u32 size) { return fn_80084370(size); }
    UnkClass_804122F4() { fn_804122F4(this); }
};

class UnkClass_8041787C : public UnkStruct_8041787C {
public:
    void* operator new(u32 size) { return fn_80084370(size); }
    UnkClass_8041787C() { fn_8041787C(this); }
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AD80* fn_8039027C(UnkStruct_8053AD80* self) {
    self->vtable = lbl_804AF480;
    fn_80083A68(lbl_80529DEC.unk_0x008);
    lbl_8053AD80 = self;
    self->unk_0x4 = 0;
    self->unk_0x8 = 0;
    fn_80158B3C(lbl_8053AB10->unk_0x2C);

    if (lbl_80529DEC.unk_0x242 == 0) {
        void* res;

        lbl_80529DEC.unk_0x242 = 1;
        fn_802FF798(lbl_8053AB10->unk_0x20);

        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_80475670);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 0, 0, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_80475688);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 0, 0x7000, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCL ', lbl_804756A0);
        fn_802F93F4(lbl_8053AB10->unk_0x20, res, 0, 0, 0, 0, 0);

        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_804756B8);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 2, 0, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCL ', lbl_804756A0);
        fn_802F93F4(lbl_8053AB10->unk_0x20, res, 0, 2, 0, 0, 0);

        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_804756C8);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 3, 0, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCL ', lbl_804756A0);
        fn_802F93F4(lbl_8053AB10->unk_0x20, res, 0, 3, 0, 0, 0);

        lbl_8053AB10->unk_0x20->unk_0x2364 = 1;
    }

    if (lbl_8053AAF8->unk_0x7F != 0) {
        self->unk_0x4 = new UnkClass_804122F4();
    } else {
        self->unk_0x8 = new UnkClass_8041787C();
    }

    if (lbl_8053AF80->unk_0x58 != 0x0100001A) {
        fn_80458FF0(lbl_8053AF80, 0x0100001A, 1, 0);
        fn_80458408(lbl_8053AF80, 0x0100001A, 1);
        lbl_80529DEC.unk_0x248 = 1;
    } else if (lbl_80529DEC.unk_0x248 != 1) {
        fn_80458408(lbl_8053AF80, 0x0100001A, 1);
        lbl_80529DEC.unk_0x248 = 1;
    }

    if (!fn_804580DC(lbl_80529DEC.unk_0x00C, 3)) {
        fn_80458090(lbl_8053AF80);
    }
    return self;
}
#pragma cplusplus reset

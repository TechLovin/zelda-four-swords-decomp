// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
typedef struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x4C0];
    /* 0x4C0 */ s8 unk_0x4C0;
    /* 0x4C1 */ u8 unk_0x4C1[0x1F];
} UnkStruct_8053ADA0; // size 0x4E0

typedef struct UnkStruct_8053ADA8 {
    /* 0x000 */ u8 unk_0x000[0x294];
    /* 0x294 */ s8 unk_0x294;
    /* 0x295 */ u8 unk_0x295[0xB];
} UnkStruct_8053ADA8; // size 0x2A0

typedef struct UnkStruct_8053ADB8 {
    /* 0x0000 */ u8 unk_0x0000[0x216C];
    /* 0x216C */ u8 unk_0x216C;
    /* 0x216D */ u8 unk_0x216D[0x13];
} UnkStruct_8053ADB8; // size 0x2180

typedef struct UnkStruct_8053ADC0 {
    /* 0x00 */ u8 unk_0x00[0x76];
    /* 0x76 */ s8 unk_0x76;
    /* 0x77 */ u8 unk_0x77[0xD];
} UnkStruct_8053ADC0; // size 0x84

typedef struct UnkStruct_8053AD68 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkStruct_8053ADA0* unk_0x04;
    /* 0x08 */ UnkStruct_8053ADA8* unk_0x08;
    /* 0x0C */ UnkStruct_8053ADC0* unk_0x0C;
    /* 0x10 */ UnkStruct_8053ADB8* unk_0x10;
    /* 0x14 */ void* unk_0x14;
    /* 0x18 */ void* unk_0x18;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
} UnkStruct_8053AD68;

struct JKRHeap;
struct UnkColorObj;

typedef struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x2C];
    /* 0x38 */ void* unk_0x38;
    /* 0x3C */ void* unk_0x3C;
    /* 0x40 */ void* unk_0x40;
    /* 0x44 */ void* unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x1FA];
    /* 0x242 */ u8 unk_0x242;
} UnkStruct_80529DEC; /* only the start is known */

/* Virtual destructor of the objects at 0x04 - 0x10 of UnkStruct_8053AD68 */
class UnkClass_8037A768_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8037A768_Member();
};

/* Virtual functions of the objects at 0x14 / 0x18 of UnkStruct_8053AD68 */
class UnkClass_8053AD68_0x14 {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8053AD68_0x14();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
};

extern "C" void dtor_80084580(void* ptr); /* operator delete */

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8; /* only the start is known */

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkColorObj* unk_0x2C;
} UnkStruct_8053AB10; /* only the start is known */

extern "C" {
extern u8 lbl_804AE9A0[]; /* UnkStruct_8053AD68 vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AD68* lbl_8053AD68;

s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void fn_80158B3C(UnkColorObj* obj);
void* fn_803B6FD8(void* self);                       /* constructor */
void* fn_803B8414(void* self);                       /* constructor */
void* fn_803D901C(void* self);                       /* constructor */
void* fn_803D58E0(void* self, void* arg1, s32 arg2); /* constructor */
}

class UnkClass_803B6FD8 : public UnkStruct_8053ADA0 {
public:
    UnkClass_803B6FD8() { fn_803B6FD8(this); }
};

class UnkClass_803B8414 : public UnkStruct_8053ADA8 {
public:
    UnkClass_803B8414() { fn_803B8414(this); }
};

class UnkClass_803D901C : public UnkStruct_8053ADC0 {
public:
    UnkClass_803D901C() { fn_803D901C(this); }
};

class UnkClass_803D58E0 : public UnkStruct_8053ADB8 {
public:
    UnkClass_803D58E0(void* arg1, s32 arg2) { fn_803D58E0(this, arg1, arg2); }
};
#pragma cplusplus reset

extern UnkStruct_8053ADA0* lbl_8053ADA0;
extern UnkStruct_8053ADA8* lbl_8053ADA8;
extern UnkStruct_8053ADB8* lbl_8053ADB8;
extern UnkStruct_8053ADC0* lbl_8053ADC0;

void fn_803A8F5C(UnkStruct_8053ADA0* arg0);
void fn_803A97A0(UnkStruct_8053ADA0* arg0);
void fn_803B31AC(UnkStruct_8053ADA0* arg0);
void fn_803B6768(UnkStruct_8053ADA0* arg0);
void fn_803B7DCC(UnkStruct_8053ADA8* arg0);
void fn_803B7E64(UnkStruct_8053ADA8* arg0);
void fn_803B8188(UnkStruct_8053ADA8* arg0);
void fn_803D82EC(UnkStruct_8053ADC0* arg0);
void fn_803D8364(UnkStruct_8053ADC0* arg0);
void fn_803D8670(UnkStruct_8053ADC0* arg0);
void fn_803D87C0(UnkStruct_8053ADC0* arg0);
void fn_803D5090(UnkStruct_8053ADB8* arg0);
void fn_803D521C(UnkStruct_8053ADB8* arg0);
void fn_803D5554(UnkStruct_8053ADB8* arg0);

void fn_8037AA7C(void);

static inline u8 getState_8053ADA0(void) {
    return lbl_8053ADA0->unk_0x4C0;
}

static inline u8 getState_8053ADA8(void) {
    return lbl_8053ADA8->unk_0x294;
}

static inline u8 getState_8053ADC0(void) {
    return lbl_8053ADC0->unk_0x76;
}

void fn_8037A580(UnkStruct_8053AD68* self) {
    if (self->unk_0x04 != NULL) {
        if (getState_8053ADA0() != 5 && getState_8053ADA0() != 8 && getState_8053ADA0() != 7) {
            fn_803A8F5C(lbl_8053ADA0);
        } else {
            fn_8037AA7C();
            fn_803B31AC(lbl_8053ADA0);
        }
    }
    if (self->unk_0x08 != NULL) {
        if (getState_8053ADA8() == 5 || getState_8053ADA8() == 8 || getState_8053ADA8() == 7) {
            fn_8037AA7C();
            fn_803B7DCC(lbl_8053ADA8);
        }
    }
    if (self->unk_0x0C != NULL) {
        if (getState_8053ADC0() == 2 || getState_8053ADC0() == 8 || getState_8053ADC0() == 7) {
            fn_803D8364(lbl_8053ADC0);
            fn_803D82EC(lbl_8053ADC0);
        }
    }
}

void fn_8037A664(UnkStruct_8053AD68* self) {
    if (self->unk_0x04 != NULL) {
        if (getState_8053ADA0() != 5 && getState_8053ADA0() != 8 && getState_8053ADA0() != 7) {
            fn_803A97A0(lbl_8053ADA0);
        }
    }
    if (self->unk_0x08 != NULL) {
        if (getState_8053ADA8() != 5 && getState_8053ADA8() != 8 && getState_8053ADA8() != 7) {
            fn_803B7E64(lbl_8053ADA8);
        }
    }
    if (self->unk_0x0C != NULL) {
        fn_803D8670(lbl_8053ADC0);
    }
}

void fn_8037A708(UnkStruct_8053AD68* self) {
    if (self->unk_0x04 != NULL) {
        fn_803B6768(self->unk_0x04);
    }
    if (self->unk_0x08 != NULL) {
        fn_803B8188(self->unk_0x08);
    }
    if (self->unk_0x0C != NULL) {
        fn_803D87C0(self->unk_0x0C);
    }
    self->unk_0x1C = 0;
}

#pragma cplusplus on
extern "C" UnkStruct_8053AD68* fn_8037A768(UnkStruct_8053AD68* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AE9A0;
        fn_80083A68(lbl_80529DEC.unk_0x08);
        lbl_80529DEC.unk_0x242 = 0;
        if (self->unk_0x04 != NULL) {
            delete (UnkClass_8037A768_Member*)self->unk_0x04;
            self->unk_0x04 = 0;
        }
        if (self->unk_0x08 != NULL) {
            delete (UnkClass_8037A768_Member*)self->unk_0x08;
            self->unk_0x08 = 0;
        }
        if (self->unk_0x0C != NULL) {
            delete (UnkClass_8037A768_Member*)self->unk_0x0C;
            self->unk_0x0C = 0;
        }
        fn_80083A68(lbl_80529DEC.unk_0x08);
        delete (UnkClass_8037A768_Member*)self->unk_0x10;
        self->unk_0x10 = 0;
        ((UnkClass_8053AD68_0x14*)self->unk_0x14)->unkVirtual_0x24();
        if (self->unk_0x18 != NULL) {
            ((UnkClass_8053AD68_0x14*)self->unk_0x18)->unkVirtual_0x24();
        }
        lbl_8053AD68 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AD68* fn_8037A8D4(UnkStruct_8053AD68* self) {
    self->vtable = lbl_804AE9A0;
    fn_80083A68(lbl_80529DEC.unk_0x08);
    lbl_8053AD68 = self;
    fn_80158B3C(lbl_8053AB10->unk_0x2C);
    self->unk_0x14 = lbl_80529DEC.unk_0x38;
    self->unk_0x18 = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x04 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    if (lbl_8053AAF8->unk_0x7F != 0) {
        if (lbl_8053AAF8->unk_0x7E != 0) {
            self->unk_0x18 = lbl_80529DEC.unk_0x44;
            lbl_80529DEC.unk_0x3C = self->unk_0x18;
            self->unk_0x04 = new UnkClass_803B6FD8();
        } else {
            self->unk_0x18 = lbl_80529DEC.unk_0x40;
            lbl_80529DEC.unk_0x3C = self->unk_0x18;
            self->unk_0x08 = new UnkClass_803B8414();
        }
    } else {
        self->unk_0x0C = new UnkClass_803D901C();
    }
    fn_80083A68(lbl_80529DEC.unk_0x08);
    self->unk_0x10 = new UnkClass_803D58E0(lbl_8053AD68->unk_0x14, 1);
    self->unk_0x1C = 0;
    return self;
}
#pragma cplusplus reset

u8 fn_8037AA28(void) {
    return lbl_8053ADB8->unk_0x216C;
}

void fn_8037AA34(void) {
    fn_803D5090(lbl_8053ADB8);
}

void fn_8037AA58(void) {
    fn_803D5554(lbl_8053ADB8);
}

void fn_8037AA7C(void) {
    fn_803D521C(lbl_8053ADB8);
}


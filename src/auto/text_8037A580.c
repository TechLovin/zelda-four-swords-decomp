// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x4C0];
    /* 0x4C0 */ s8 unk_0x4C0;
} UnkStruct_8053ADA0;

typedef struct UnkStruct_8053ADA8 {
    /* 0x000 */ u8 unk_0x000[0x294];
    /* 0x294 */ s8 unk_0x294;
} UnkStruct_8053ADA8;

typedef struct UnkStruct_8053ADB8 {
    /* 0x0000 */ u8 unk_0x0000[0x216C];
    /* 0x216C */ u8 unk_0x216C;
} UnkStruct_8053ADB8;

typedef struct UnkStruct_8053ADC0 {
    /* 0x00 */ u8 unk_0x00[0x76];
    /* 0x76 */ s8 unk_0x76;
} UnkStruct_8053ADC0;

typedef struct UnkStruct_8053AD68 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkStruct_8053ADA0* unk_0x04;
    /* 0x08 */ UnkStruct_8053ADA8* unk_0x08;
    /* 0x0C */ UnkStruct_8053ADC0* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0xC];
    /* 0x1C */ u8 unk_0x1C;
} UnkStruct_8053AD68;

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

static inline BOOL isState(u8 state, u8 value) {
    return state == value;
}

void fn_8037A580(UnkStruct_8053AD68* self) {
    if (self->unk_0x04 != NULL) {
        if ((u8) * (s8*)&lbl_8053ADA0->unk_0x4C0 != 5 && (u8) * (s8*)&lbl_8053ADA0->unk_0x4C0 != 8 &&
            (u8) * (s8*)&lbl_8053ADA0->unk_0x4C0 != 7) {
            fn_803A8F5C(lbl_8053ADA0);
        } else {
            fn_8037AA7C();
            fn_803B31AC(lbl_8053ADA0);
        }
    }
    if (self->unk_0x08 != NULL) {
        u8 state = lbl_8053ADA8->unk_0x294;
        if (isState(state, 5) || isState(state, 8) || isState(state, 7)) {
            fn_8037AA7C();
            fn_803B7DCC(lbl_8053ADA8);
        }
    }
    if (self->unk_0x0C != NULL) {
        s8 state = lbl_8053ADC0->unk_0x76;
        if ((u8)state == 2 || (u8)state == 8 || (u8)state == 7) {
            fn_803D8364(lbl_8053ADC0);
            fn_803D82EC(lbl_8053ADC0);
        }
    }
}

void fn_8037A664(UnkStruct_8053AD68* self) {
    if (self->unk_0x04 != NULL) {
        u32 state = lbl_8053ADA0->unk_0x4C0;
        u8 state2 = state;
        if (state != 5 && state2 != 8 && state2 != 7) {
            fn_803A97A0(lbl_8053ADA0);
        }
    }
    if (self->unk_0x08 != NULL) {
        if (!isState(lbl_8053ADA8->unk_0x294, 5) && !isState(lbl_8053ADA8->unk_0x294, 8) && !isState(lbl_8053ADA8->unk_0x294, 7)) {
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


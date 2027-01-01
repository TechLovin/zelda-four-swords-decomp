// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x4C0];
    /* 0x4C0 */ u8 unk_0x4C0;
} UnkStruct_8053ADA0;

typedef struct UnkStruct_8053ADA8 {
    /* 0x000 */ u8 unk_0x000[0x294];
    /* 0x294 */ u8 unk_0x294;
} UnkStruct_8053ADA8;

typedef struct UnkStruct_8053ADC0 {
    /* 0x00 */ u8 unk_0x00[0x76];
    /* 0x76 */ u8 unk_0x76;
} UnkStruct_8053ADC0;

/* constructed by fn_8037A8D4 */
typedef struct UnkStruct_8053AD68 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkStruct_8053ADA0* unk_0x04;
    /* 0x08 */ UnkStruct_8053ADA8* unk_0x08;
    /* 0x0C */ UnkStruct_8053ADC0* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0xC];
    /* 0x1C */ u8 unk_0x1C; /* state of the active object above */
} UnkStruct_8053AD68;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ s32 unk_0x120;
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ u8 unk_0x128[0x237 - 0x128];
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238[0x258 - 0x238];
} UnkStruct_80529DEC; /* size = 0x258 */

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053ADA0* lbl_8053ADA0;
extern UnkStruct_8053ADA8* lbl_8053ADA8;
extern UnkStruct_8053ADC0* lbl_8053ADC0;

void fn_80379FF4(UnkStruct_8053AD68* self); /* moves on to the next stage */
u8 fn_8037AA28(void);
void fn_8037AA34(void);
void fn_8037AA58(void);
void fn_803A9830(UnkStruct_8053ADA0* self);
void fn_803B7F6C(UnkStruct_8053ADA8* self);
void fn_803D8718(UnkStruct_8053ADC0* self);

/* returns to the saved stage after an extra one, otherwise moves on to the next */
static inline void finishStage(UnkStruct_8053AD68* self) {
    if ((lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 1 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 2 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 3 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 4 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 5 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 6 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 7 && lbl_80529DEC.unk_0x11C == 1) ||
        (lbl_80529DEC.unk_0x118 == 10 && lbl_80529DEC.unk_0x11C == 2) || lbl_80529DEC.unk_0x237 == 8) {
        if (lbl_80529DEC.unk_0x118 == 10 && lbl_80529DEC.unk_0x11C == 2) {
            lbl_80529DEC.unk_0x118 = lbl_80529DEC.unk_0x120;
            lbl_80529DEC.unk_0x11C = lbl_80529DEC.unk_0x124;
        }
    } else {
        fn_80379FF4(self);
    }
}

void fn_8037A174(UnkStruct_8053AD68* self) {
    if (self->unk_0x04 != NULL) {
        if (lbl_8053ADA0->unk_0x4C0 == 5) {
            if (self->unk_0x1C != 5) {
                fn_8037AA58();
            }
            fn_8037AA34();
            if (fn_8037AA28() == 0x1A) {
                lbl_8053ADA0->unk_0x4C0 = 8;
                finishStage(self);
            } else if (fn_8037AA28() == 0x19) {
                lbl_8053ADA0->unk_0x4C0 = 7;
            }
        }
        self->unk_0x1C = lbl_8053ADA0->unk_0x4C0;
        fn_803A9830(lbl_8053ADA0);
        if (lbl_8053ADA0->unk_0x4C0 == 9) {
            finishStage(self);
        }
    }

    if (self->unk_0x08 != NULL) {
        if (lbl_8053ADA8->unk_0x294 == 5) {
            if (self->unk_0x1C != 5) {
                fn_8037AA58();
            }
            fn_8037AA34();
            if (fn_8037AA28() == 0x1A) {
                lbl_8053ADA8->unk_0x294 = 8;
                if (lbl_80529DEC.unk_0x237 != 8) {
                    fn_80379FF4(self);
                }
            } else if (fn_8037AA28() == 0x19) {
                lbl_8053ADA8->unk_0x294 = 7;
            }
        }
        self->unk_0x1C = lbl_8053ADA8->unk_0x294;
        fn_803B7F6C(lbl_8053ADA8);
    }

    if (self->unk_0x0C != NULL) {
        self->unk_0x1C = lbl_8053ADC0->unk_0x76;
        fn_803D8718(lbl_8053ADC0);
    }
}

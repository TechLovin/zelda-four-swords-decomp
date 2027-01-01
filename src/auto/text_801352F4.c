// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkObject {
public:
    /* 0x08 */ virtual ~UnkObject();
};

static inline void deleteObject(UnkObject* object) {
    delete object;
}
#pragma cplusplus reset

typedef struct UnkObject UnkObject;

typedef struct UnkStruct_8053AAF8_0xA0 {
    /* 0x0 */ u8 unk_0x0[5];
    /* 0x5 */ u8 unk_0x5;
} UnkStruct_8053AAF8_0xA0;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ u8 unk_0x08[8];
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ u8 unk_0x14[8];
    /* 0x1C */ UnkObject* unk_0x1C;
    /* 0x20 */ UnkObject* unk_0x20;
    /* 0x24 */ UnkObject* unk_0x24;
    /* 0x28 */ UnkObject* unk_0x28;
    /* 0x2C */ UnkObject* unk_0x2C;
    /* 0x30 */ UnkObject* unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x18];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ s32 unk_0x50;
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ s32 unk_0x58;
    /* 0x5C */ s32 unk_0x5C;
    /* 0x60 */ s32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ s32 unk_0x68;
    /* 0x6C */ u8 unk_0x6C[4];
    /* 0x70 */ s32 unk_0x70;
    /* 0x74 */ s32 unk_0x74;
    /* 0x78 */ s32 unk_0x78;
    /* 0x7C */ u8 unk_0x7C[2];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80;
    /* 0x81 */ u8 unk_0x81;
    /* 0x82 */ u8 unk_0x82; // one bit per player
    /* 0x83 */ u8 unk_0x83;
    /* 0x84 */ u8 unk_0x84;
    /* 0x85 */ u8 unk_0x85;
    /* 0x86 */ u8 unk_0x86;
    /* 0x87 */ u8 unk_0x87[0xD];
    /* 0x94 */ u8 unk_0x94;
    /* 0x95 */ u8 unk_0x95;
    /* 0x96 */ u8 unk_0x96;
    /* 0x97 */ u8 unk_0x97[9];
    /* 0xA0 */ UnkStruct_8053AAF8_0xA0* unk_0xA0;
    /* 0xA4 */ u8 unk_0xA4[0x10];
    /* 0xB4 */ u32 mRandomSeed;
    /* 0xB8 */ u8 unk_0xB8[8];
    /* 0xC0 */ void* unk_0xC0; // text box
    /* 0xC4 */ void* unk_0xC4; // text box
    /* 0xC8 */ char unk_0xC8[0x28];
    /* 0xF0 */ f32 unk_0xF0;
    /* 0xF4 */ f32 unk_0xF4; // width of the text in unk_0xC8
    /* 0xF8 */ s32 unk_0xF8; // seconds
    /* 0xFC */ u8 unk_0xFC;  // frames
    /* 0xFD */ u8 unk_0xFD;
    /* 0xFE */ u8 unk_0xFE;  // timer running
    /* 0xFF */ u8 unk_0xFF;
    /* 0x100 */ u8 unk_0x100[8];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ s32 unk_0x10C;
} UnkStruct_8053AAF8;

extern const f32 lbl_8053CD7C; // 0.0f
extern const f32 lbl_8053CDA4; // 1.0f
extern const f32 lbl_8053CDA8;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053CDA4;
}

/* JUTGamePad::CRumble */
typedef struct CRumble {
    /* 0x00 */ u32 mFrame;
    /* 0x04 */ u32 mLength;
    /* 0x08 */ u8* mData;
    /* 0x0C */ u32 mFrameCount;
    /* 0x10 */ u32 unk_0x10;
} CRumble; // size 0x14

typedef struct JUTGamePad {
    /* 0x00 */ u8 unk_0x00[0x68];
    /* 0x68 */ CRumble mRumble;
    /* 0x7C */ s16 mPortNum;
} JUTGamePad;

typedef struct UnkClass_8037B0B8 {
    /* 0x0 */ void** mVtable;
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ void* unk_0x8;
    /* 0xC */ u8 unk_0xC;
} UnkClass_8037B0B8; // size 0x10

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ s32 unk_0x120;
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ u8 unk_0x128[0xF2];
    /* 0x21A */ u8 unk_0x21A;
    /* 0x21B */ u8 unk_0x21B;
    /* 0x21C */ u8 unk_0x21C[0x1B];
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238[0x11];
    /* 0x249 */ u8 unk_0x249;
    /* 0x24A */ u8 unk_0x24A;
    /* 0x24B */ u8 unk_0x24B;
    /* 0x24C */ u8 unk_0x24C[0x108];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x34];
    /* 0x00034 */ s32 unk_0x34;
    /* 0x00038 */ u8 unk_0x38[0x13254];
    /* 0x1328C */ s32 unk_0x1328C;
} UnkScene;

extern const u32 lbl_804652F0[]; // sound ids, indexed by UnkScene::unk_0x34
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053ACA0;
extern void* lbl_8053ACA8;
extern void* lbl_8053AD30;
extern void* lbl_8053AD68;

void fn_802AC8AC(void* arg0, s32 arg1);
void fn_802AC980(void* arg0);
u8 fn_8037F1E4(s32 arg0);
void fn_802B1610(void* arg0, s32 arg1, void* arg2);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
void fn_8037A708(void* arg0);

/* text_80189DEC.c has the same test as an out-of-line function. */
static inline BOOL isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

extern UnkClass_8037B0B8* lbl_8053AD70;

void fn_8008DF30(s32 port, u8 stopHard);   /* JUTGamePad::CRumble::stopMotor */
void fn_8008E2B8(CRumble* self, s16 port); /* JUTGamePad::CRumble::stopPatternedRumble */
JUTGamePad* fn_8008E328(s32 port);         /* JUTGamePad::getGamePad */
UnkScene* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);
u8 fn_802DEBF8(void);
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
u8 fn_8037ACC4(void* self);
u8 fn_8037AD34(void* self);
void fn_8037ADA4(void* self);
u8 fn_8037ADD8(void* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_804593D4(void* self);

/* fn_801365E8 */
static inline void changeStage(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2, s32 arg3) {
    self->unk_0x50 = 7;
    self->unk_0x58 = 1;
    fn_802AC8AC(lbl_8053ACA0, arg3);
    lbl_80529DEC.unk_0x118 = arg1;
    lbl_80529DEC.unk_0x11C = arg2;
    self->unk_0x84 = 1;
}

/* fn_80136798 */
static inline void changeState(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2) {
    self->unk_0x50 = arg1;
    self->unk_0x58 = 1;
    fn_802AC8AC(lbl_8053ACA0, arg2);
    self->unk_0x84 = 0;
}

/* fn_80134D20 (text_80134D20.c) */
static inline void startPause(UnkStruct_8053AAF8* self, u8 arg1) {
    JUTGamePad* pad;

    self->unk_0x4C = 9;
    fn_8037ADA4(lbl_8053AD70);
    lbl_8053AD70->unk_0xC = 1;
    fn_80458880(self->unk_0xA0, 1, -1);
    if (arg1) {
        fn_804593D4(self->unk_0xA0);
    }
    pad = fn_8008E328(0);
    self->unk_0x10C = 0;
    self->unk_0x108 = 0;
    fn_8008DF30(pad->mPortNum, FALSE);
    fn_8008E2B8(&pad->mRumble, pad->mPortNum);
}

void fn_80021840(void);
void fn_80139BE8(UnkObject* self);
void fn_801352F4(UnkStruct_8053AAF8* self, s32 arg1) {
    switch (arg1) {
        case 7:
            if (self->unk_0x04 != NULL) {
                fn_80139BE8(self->unk_0x04);
                deleteObject(self->unk_0x04);
                self->unk_0x04 = NULL;
            }
            break;
        case 12:
            if (self->unk_0x1C != NULL) {
                deleteObject(self->unk_0x1C);
                self->unk_0x1C = NULL;
            }
            break;
        case 1:
            if (self->unk_0x20 != NULL) {
                deleteObject(self->unk_0x20);
                self->unk_0x20 = NULL;
            }
            break;
        case 2:
        case 5:
            if (self->unk_0x28 != NULL) {
                deleteObject(self->unk_0x28);
                self->unk_0x28 = NULL;
            }
            break;
        case 3:
            if (self->unk_0x24 != NULL) {
                deleteObject(self->unk_0x24);
                self->unk_0x24 = NULL;
            }
            break;
        case 4:
            if (self->unk_0x2C != NULL) {
                deleteObject(self->unk_0x2C);
                self->unk_0x2C = NULL;
            }
            break;
        case 6:
            if (self->unk_0x30 != NULL) {
                deleteObject(self->unk_0x30);
                self->unk_0x30 = NULL;
            }
            break;
        case 0:
        case 8:
        case 9:
        case 10:
        case 11:
            break;
    }
}

BOOL fn_80136320(UnkStruct_8053AAF8* self) {
    if (lbl_8053AAF8 != NULL &&
        (self->unk_0x4C == 0 || self->unk_0x4C == 1 || self->unk_0x4C == 2 || self->unk_0x4C == 3 ||
         self->unk_0x4C == 4 || self->unk_0x4C == 5 || self->unk_0x4C == 6 || self->unk_0x4C == 9 ||
         self->unk_0x4C == 12)) {
        return TRUE;
    }
    return FALSE;
}

void fn_80136364(UnkStruct_8053AAF8* self) {
    if (self->unk_0xFE == 1 && !fn_802DCD0C(fn_802D6A9C()) && lbl_8053AAF8->unk_0x4C != 11 &&
        fn_80309C4C(lbl_8053AD30, 0x1000, -1) && !fn_8037AD34(lbl_8053AD70) && !fn_8037ACC4(lbl_8053AD70)) {
        if (lbl_8053AAF8->unk_0x85 == 1) {
            if (self->unk_0x54 == 7) {
                changeStage(self, self->unk_0x74, self->unk_0x78, 0);
            } else {
                changeState(self, self->unk_0x54, 0);
            }
        } else if (!fn_802DEBF8() && fn_8037ADD8(lbl_8053AD70)) {
            startPause(self, TRUE);
        }
    }
}

void fn_80136500(UnkStruct_8053AAF8* self) {
    u8 paused = lbl_8053AAF8->unk_0x94;

    if (lbl_8053AAF8->unk_0x96 != 0) {
        paused = TRUE;
    }
    if (lbl_8053AAF8->unk_0x7E == 0 && fn_8037F1E4(0)) {
        paused = TRUE;
    }
    if (self->unk_0xFE == 1 && !paused) {
        self->unk_0xFC++;
        if (self->unk_0xFC >= 60) {
            self->unk_0xFC = 0;
            self->unk_0xF8++;
        }
    }
}

void fn_801365A8(void) {
    fn_80021840();
}

void fn_801365C8(UnkStruct_8053AAF8* self, u8 arg1) {
    self->unk_0xFE = arg1;
    if (arg1 == 1) {
        self->unk_0xFC = 0;
        self->unk_0xF8 = 0;
    }
}

void fn_801365E8(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2, s32 arg3) {
    self->unk_0x50 = 7;
    self->unk_0x58 = 1;
    fn_802AC8AC(lbl_8053ACA0, arg3);
    lbl_80529DEC.unk_0x118 = arg1;
    lbl_80529DEC.unk_0x11C = arg2;
    self->unk_0x84 = 1;
}

void fn_8013665C(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2) {
    self->unk_0x50 = 7;
    self->unk_0x58 = 1;
    fn_802AC8AC(lbl_8053ACA0, 0);
    lbl_80529DEC.unk_0x118 = arg1;
    lbl_80529DEC.unk_0x11C = arg2;
    self->unk_0x84 = 1;
    if (arg1 == 10 && arg2 == 2) {
        if (self->unk_0x4C == 9) {
            lbl_80529DEC.unk_0x24B = 2;
        } else {
            lbl_80529DEC.unk_0x24B = 1;
        }
        lbl_80529DEC.unk_0x237 = 7;
    }
}

void fn_8013670C(UnkStruct_8053AAF8* self, s32 arg1) {
    self->unk_0x60 = 0;
    self->unk_0x64 = 0;
    if (lbl_80529DEC.unk_0x118 == 10 && lbl_80529DEC.unk_0x11C == 2) {
        lbl_80529DEC.unk_0x118 = lbl_80529DEC.unk_0x120;
        lbl_80529DEC.unk_0x11C = lbl_80529DEC.unk_0x124;
        lbl_80529DEC.unk_0x237 = 7;
    }
    self->unk_0x50 = arg1;
    self->unk_0x58 = 1;
    fn_802AC8AC(lbl_8053ACA0, 0);
    self->unk_0x84 = 0;
}

void fn_80136798(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2) {
    self->unk_0x50 = arg1;
    self->unk_0x58 = 1;
    fn_802AC8AC(lbl_8053ACA0, arg2);
    self->unk_0x84 = 0;
}

void fn_801367E0(UnkStruct_8053AAF8* self, s32 arg1) {
    if (arg1 == 10) {
        fn_802AC980(lbl_8053ACA0);
    }
    self->unk_0x4C = arg1;
}

s32 fn_80138A30(UnkStruct_8053AAF8* self) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (isPlayerBitSet(i)) {
            count++;
        }
    }
    return count;
}

s32 fn_80138AB0(void) {
    if (lbl_8053AAF8->unk_0x7E == 1) {
        if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0)) && fn_8030A308(lbl_8053AD30, fn_8030AAF4(1)) &&
            fn_8030A308(lbl_8053AD30, fn_8030AAF4(2)) && fn_8030A308(lbl_8053AD30, fn_8030AAF4(3))) {
            return 1;
        }
    } else if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0))) {
        return 1;
    }
    return 0;
}

UnkScene* fn_802D6A9C(void);
void fn_80458F04(void* self, u32 soundId);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
void fn_80138B7C(UnkStruct_8053AAF8* self) {
    s32 count = fn_802D6A9C()->unk_0x1328C;
    s32 index = fn_802D6A9C()->unk_0x34;

    if (index != 0x11) {
        if (lbl_8053AAF8->unk_0x7F == 1) {
            if (index == 0x14 || index == 0x1E) {
                fn_80458F04(self->unk_0xA0, lbl_804652F0[index]);
            } else {
                UnkScene* scene;
                fn_80458FF0(self->unk_0xA0, lbl_804652F0[index], 0, count);
                scene = fn_802D6A9C();
                scene->unk_0x1328C = count + 1;
            }
        } else if (index != 0x19) {
            if (self->unk_0x86 == 0) {
                fn_80458FF0(self->unk_0xA0, 0x01000004, 0, 0);
            } else {
                fn_80458FF0(self->unk_0xA0, 0x0100000D, 0, 0);
            }
        } else {
            fn_80458FF0(self->unk_0xA0, 0x01000019, 0, 0);
        }
    }
}

extern void* lbl_8053AB10;
void fn_8013BE04(void* arg0);
void fn_802ACB58(void* arg0);
void* fn_80119DD0(void);
void fn_80119D48(void* self);
void* fn_8011921C(void);
void fn_801190E4(void* self);
char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
char* fn_8009F0D0(void* textBox);              /* gets the text box's string buffer */
f32 fn_803832BC(char* dst, s32 arg1, s32 arg2, char* arg3, char* arg4);
void fn_80138C9C(UnkStruct_8053AAF8* self) {
    self->unk_0xA0->unk_0x5 = 4;
    fn_8013BE04(lbl_8053AB10);
    fn_802ACB58(self->unk_0x10);
    fn_80119D48(fn_80119DD0());
    fn_801190E4(fn_8011921C());
    self->unk_0x5C = 0;
    self->unk_0x94 = 0;
    self->unk_0x96 = 0;
    self->unk_0x10C = 0;
    self->unk_0x108 = 0;
    self->unk_0x58 = 0;
    if (lbl_80529DEC.unk_0x21A != 0xA7) {
        lbl_80529DEC.unk_0x21A = 0xA7;
        self->unk_0x4C = 1;
    } else {
        if (lbl_80529DEC.unk_0x21B != 0xA5) {
            lbl_80529DEC.unk_0x249 = 1;
            fn_80136798(self, 2, 0);
        } else {
            fn_80136798(self, 1, 0);
        }
        lbl_80529DEC.unk_0x21B = 0;
    }
    self->unk_0x60 = 0;
    self->unk_0x64 = 0;
    self->unk_0x68 = 0;
    self->mRandomSeed = 0x12D5DA0;
    self->unk_0x70 = 0;
    self->unk_0x80 = 0;
    self->unk_0x81 = 0;
    self->unk_0x7E = 1;
    self->unk_0x7F = 1;
    self->unk_0x82 = 0;
    self->unk_0x83 = 0;
    self->unk_0xFF = 0;
    self->unk_0xF0 = lbl_8053CD7C;
    self->unk_0x86 = (s32)(lbl_8053CDA8 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) & 1;
    self->unk_0xF4 = fn_803832BC(self->unk_0xC8, 0x42, 0, NULL, NULL);
    fn_8006D9C0(fn_8009F0D0(self->unk_0xC4), self->unk_0xC8);
    fn_8006D9C0(fn_8009F0D0(self->unk_0xC0), self->unk_0xC8);
}

void fn_80139958(void) {
    fn_8037A708(lbl_8053AD68);
}

s32 fn_8013997C(s32 arg0) {
    return (lbl_8053AAF8->unk_0x83 >> (arg0 * 2)) & 3;
}

void fn_80139994(s32 arg0, void* arg1) {
    fn_802B1610(lbl_8053ACA8, arg0, arg1);
}


// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_3B8 {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16 unk_0x28; /* flags */
} UnkStruct_3B8;

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s16 unk_0x4C;
} UnkStruct_8050DB0C;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x13C];
    /* 0x13C */ s32 unk_0x13C[3];
    /* 0x148 */ s32 unk_0x148;
    /* 0x14C */ s32 unk_0x14C;
    /* 0x150 */ s32 unk_0x150;
    /* 0x154 */ u8 unk_0x154[0x8];
    /* 0x15C */ s32 unk_0x15C;
    /* 0x160 */ s32 unk_0x160;
    /* 0x164 */ u8 unk_0x164[0x4];
    /* 0x168 */ s32 unk_0x168;
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x4];
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ s32 unk_0x178;
    /* 0x17C */ s32 unk_0x17C;
    /* 0x180 */ s32 unk_0x180[4];
    /* 0x190 */ s16 unk_0x190;
    /* 0x192 */ s16 unk_0x192;
    /* 0x194 */ u8 unk_0x194[0xA];
    /* 0x19E */ u8 unk_0x19E;
    /* 0x19F */ u8 unk_0x19F;
    /* 0x1A0 */ u8 unk_0x1A0;
    /* 0x1A1 */ u8 unk_0x1A1;
    /* 0x1A2 */ u8 unk_0x1A2[0x7];
    /* 0x1A9 */ u8 unk_0x1A9;
    /* 0x1AA */ u8 unk_0x1AA;
    /* 0x1AB */ u8 unk_0x1AB[0x203];
    /* 0x3AE */ u8 unk_0x3AE;
    /* 0x3AF */ u8 unk_0x3AF;
    /* 0x3B0 */ u8 unk_0x3B0;
    /* 0x3B1 */ u8 unk_0x3B1;
    /* 0x3B4 */ s32 unk_0x3B4;
    /* 0x3B8 */ UnkStruct_3B8* unk_0x3B8;
} UnkActor;

typedef struct UnkActorState {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ s32 unk_0x50;
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ s32 unk_0x58;
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5D */ u8 unk_0x5D;
    /* 0x60 */ UnkActor* mActor;
} UnkActorState;

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x44];
    /* 0x044 */ s32 unk_0x44;
    /* 0x048 */ u8 unk_0x48[0xA1];
    /* 0x0E9 */ u8 unk_0xE9;
    /* 0x0EA */ u8 unk_0xEA[0x22];
    /* 0x10C */ s32 unk_0x10C;
} UnkStruct_8053AD78;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ u16 unk_0x20;
    /* 0x22 */ u16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0xA4];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x234];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_8053AD78* lbl_8053AD78;
extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AAF8;
extern void* lbl_8053AED0;

void fn_80138B7C(void* arg0);
void* fn_802D6A9C(void);
void fn_802D7E5C(void* self, s32 arg1, s32 arg2);
void fn_802D7EB0(void* self, s32 arg1, u8 arg2, s8 arg3);
void fn_8043D874(void* self, s32 arg1, s32 arg2, s32 arg3);

static inline void UnkActor_set150(UnkActor* actor, u8 arg1, s32 arg2) {
    actor->unk_0x150 = arg2;
    actor->unk_0x19E = arg1;
}

static inline void UnkActor_reset16C(UnkActor* actor) {
    actor->unk_0x16C = 0;
    actor->unk_0x1A0 = 0;
    actor->unk_0x1A1 = 0;
    actor->unk_0x168 = -1;
}

static inline void UnkActorState_reset(UnkActorState* self) {
    self->unk_0x4C = 0;
    self->unk_0x54 = 0;
    self->unk_0x50 = 0;
    self->unk_0x58 = 0;
    self->unk_0x5D = 0;
}

extern void* lbl_8053AF80;
extern void* lbl_8053AD30;
extern UnkStruct_8050DB0C lbl_8050DB0C;
void fn_80458880(void* self, u32 arg1, s8 arg2);
u32 fn_80309C4C(void* self, u32 mask, s32 arg2);
u32 fn_80309D6C(void* self, s32 port, u32 mask);
s32 fn_8030AAF4(s32 player);
s32 fn_8037E7AC(s32 player);
void fn_803A28A8(UnkActorState* self, s32 character) {
    if (self->mActor->unk_0x1AA == 0) {
        s8 lead = (character & 0xFF00) >> 8;
        if (character == '\n') {
            self->unk_0x54++;
            if (self->unk_0x58 == 1) {
                self->unk_0x58 = 2;
            }
        }
        if (lead != 0) {
            self->unk_0x50++;
        }
        self->unk_0x50++;
        if (self->unk_0x5D == 0) {
            if (!(self->mActor->unk_0x3B8->unk_0x28 & 0x40)) {
                self->unk_0x4C = 1;
            } else {
                self->unk_0x4C = lbl_8050DB0C.unk_0x4C;
            }
        }
        fn_80458880(lbl_8053AF80, 8, -1);
        if (self->unk_0x58 == 2 || self->unk_0x54 >= 3 || self->unk_0x50 >= 255) {
            self->unk_0x4C = 99999;
            self->mActor->unk_0x3AE = 8;
        }
    } else {
        if (character == '\n') {
            self->unk_0x54++;
            if (self->unk_0x58 == 1) {
                self->unk_0x58 = 2;
            }
        }
        self->unk_0x50 += 2;
        if (self->unk_0x58 == 2 || self->unk_0x54 >= 3 || self->unk_0x50 >= 255) {
            self->unk_0x4C = 99999;
            self->mActor->unk_0x3AE = 3;
        }
    }
}

s32 fn_803A2A2C(UnkActorState* self) {
    if (self->mActor->unk_0x1AA == 0) {
        if (self->unk_0x4C == 0) {
            return 1;
        }
        if (self->unk_0x4C == 99999) {
            if (self->mActor->unk_0x19F != 0) {
                UnkActorState_reset(self);
                self->mActor->unk_0x15C++;
                self->mActor->unk_0x19F = 0;
            }
        } else {
            self->unk_0x4C--;
            if (self->unk_0x5C == 0) {
                if (self->mActor->unk_0x19E != 0) {
                    if (self->mActor->unk_0x3B8->unk_0x28 & 0x100) {
                        if (fn_80309C4C(lbl_8053AD30, 0x100, -1) != 0 || self->mActor->unk_0x1A0 != 0 ||
                            fn_8037E7AC(self->mActor->unk_0x160) != 0) {
                            self->unk_0x5D = 1;
                            self->unk_0x4C = 0;
                        }
                    } else {
                        if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(self->mActor->unk_0x160), 0x100) != 0 ||
                            self->mActor->unk_0x1A0 != 0 || fn_8037E7AC(self->mActor->unk_0x160) != 0) {
                            self->unk_0x5D = 1;
                            self->unk_0x4C = 0;
                        }
                    }
                }
            } else {
                self->unk_0x5C = 0;
            }
        }
    } else {
        if (self->unk_0x4C == 0) {
            return 1;
        }
        self->unk_0x4C--;
    }
    return 0;
}

void fn_803A2BC4(UnkActorState* self) {
    self->mActor->unk_0x3AF = 0;
    if (self->mActor->unk_0x1AA == 0) {
        self->mActor->unk_0x3AE = 8;
    } else {
        self->mActor->unk_0x3AE = 3;
    }
}

void fn_803A2BF8(UnkActorState* self) {
    self->unk_0x5C = 1;
}

void fn_803A2C04(UnkActorState* self) {
    UnkActorState_reset(self);
    UnkActor_set150(self->mActor, 0xFF, 0);
    self->mActor->unk_0x15C = 0;
    self->mActor->unk_0x3AF = 1;
    UnkActor_reset16C(self->mActor);
    self->mActor->unk_0x148 = -1;
    self->mActor->unk_0x1A9 = 0;
    self->mActor->unk_0x174 = -1;
    self->mActor->unk_0x13C[0] = -1;
    self->mActor->unk_0x13C[1] = -1;
    self->mActor->unk_0x13C[2] = -1;
    if (self->mActor->unk_0x1AA == 0) {
        self->mActor->unk_0x3AE = 7;
    } else {
        self->mActor->unk_0x3AE = 2;
    }
}

void fn_803A2CB0(UnkActorState* self, u8 arg1, s32 arg2) {
    switch (arg1) {
        case 1:
            if (arg2 == 1) {
                self->unk_0x50 += 10;
            } else {
                self->unk_0x50 += 11;
            }
            break;
        case 2:
            if (arg2 == 1) {
                self->unk_0x50 += 6;
            } else {
                self->unk_0x50 += 7;
            }
            break;
        case 3:
            if (arg2 == 1) {
                self->unk_0x50 += 6;
            } else {
                self->unk_0x50 += 8;
            }
            break;
        case 4:
            if (arg2 == 1) {
                self->unk_0x50 += 5;
            } else {
                self->unk_0x50 += 6;
            }
            break;
        case 5:
            if (arg2 == 1) {
                self->unk_0x50 += 7;
            } else {
                self->unk_0x50 += 8;
            }
            break;
        case 6:
            if (arg2 == 1) {
                self->unk_0x50 += 6;
            } else {
                self->unk_0x50 += 8;
            }
            break;
        case 7:
            if (arg2 == 1) {
                self->unk_0x50 += 5;
            } else {
                self->unk_0x50 += 6;
            }
            break;
        case 8:
            if (arg2 == 1) {
                self->unk_0x50 += 7;
            } else {
                self->unk_0x50 += 8;
            }
            break;
        case 9:
            if (arg2 == 1) {
                self->unk_0x50 += 12;
            } else {
                self->unk_0x50 += 14;
            }
            break;
        case 0:
            break;
    }
    self->unk_0x50++;
}

void fn_803A2E48(UnkActorState* self, s32 number) {
    u8 started = FALSE;
    s32 rest;
    s32 digit;

    if (number < 0) {
        number *= -1;
        self->unk_0x50++;
    }
    rest = number % 10000;
    digit = number / 10000;
    if (digit != 0) {
        started = TRUE;
        self->unk_0x50++;
    }
    digit = rest / 1000;
    rest %= 1000;
    if (digit != 0 || started) {
        started = TRUE;
        self->unk_0x50++;
    }
    digit = rest / 100;
    rest %= 100;
    if (digit != 0 || started) {
        started = TRUE;
        self->unk_0x50++;
    }
    digit = rest / 10;
    if (digit != 0 || started) {
        self->unk_0x50++;
    }
    self->unk_0x50++;
}

void fn_803A2F74(UnkActorState* self) {
    self->unk_0x4C = 0;
    self->unk_0x54 = 0;
    self->unk_0x50 = 0;
    self->unk_0x58 = 0;
    self->unk_0x5D = 0;
    self->mActor->unk_0x15C++;
    UnkActor_set150(self->mActor, 0xFF, 0);
    self->mActor->unk_0x148 = -1;
    self->mActor->unk_0x13C[0] = -1;
    self->mActor->unk_0x13C[1] = -1;
    self->mActor->unk_0x13C[2] = -1;
    self->mActor->unk_0x3AE = 2;
}

s32 fn_803A2FE0(void) {
    return lbl_8053AD78->unk_0x10C;
}

void fn_803A2FEC(void) {
    lbl_8053AD78->unk_0x44 = 0;
}

void fn_803A2FFC(void) {
    lbl_8053AD78->unk_0xE9 = 0;
}

u8 fn_803A300C(void) {
    return lbl_8053AD78->unk_0xE9;
}

u16 fn_803A3018(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x22;
}

u16 fn_803A3034(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x20;
}

s32 fn_803A3050(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x17C);
}

s32 fn_803A3058(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x178);
}

s16 fn_803A3060(void *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x192);
}

s16 fn_803A3068(void *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x190);
}

void fn_803A3070(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x174) = arg1;
}

void fn_803A3078(UnkActor* actor) {
    actor->unk_0x3B1 = 0;
}

void fn_803A3084(UnkActor* actor, s32 index, s32 arg2) {
    actor->unk_0x180[index] = arg2;
}

s32 fn_803A3094(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14C);
}

s32 fn_803A309C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x3BC);
}

void fn_803A30A4(UnkActor* actor, u8 arg1, s32 arg2) {
    UnkActor_set150(actor, arg1, arg2);
}

void fn_803A30B0(UnkActor* actor) {
    actor->unk_0x1A9 = 1;
}

s32 fn_803A30BC(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x160);
}

void fn_803A30C4(UnkActor* actor) {
    actor->unk_0x1A0 = 3;
}

void fn_803A30D0(UnkActor* actor) {
    actor->unk_0x1A1 = 1;
}

void fn_803A30DC(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x148) = arg1;
}

void fn_803A30E4(UnkActor* actor) {
    actor->unk_0x1A1 = 0;
}

void fn_803A30F0(UnkActor* actor) {
    actor->unk_0x1A0 = 2;
}

void fn_803A30FC(UnkActor* actor, s32 index, s32 arg2) {
    actor->unk_0x13C[index] = arg2;
}

s32 fn_803A310C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x16C);
}

void fn_803A3114(UnkActor* actor) {
    if (actor->unk_0x1A0 == 0) {
        actor->unk_0x168++;
    }
    actor->unk_0x16C++;
}

u8 fn_803A313C(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1AA);
}

void fn_803A3144(void) {
    fn_80138B7C(lbl_8053AAF8);
}

void fn_803A3168(s32 arg0, s32 arg1) {
    fn_802D7E5C(fn_802D6A9C(), arg0, arg1);
}

void fn_803A31AC(s32 arg0, u8 arg1, s8 arg2) {
    fn_802D7EB0(fn_802D6A9C(), arg0, arg1, arg2);
}

s32 fn_803A3200(void) {
    return lbl_80529DEC.unk_0x11C;
}

s32 fn_803A3210(void) {
    return lbl_80529DEC.unk_0x118;
}

s32 fn_803A3220(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x280);
}

void fn_803A3228(s32 arg0, s32 arg1, s32 arg2) {
    fn_8043D874(lbl_8053AED0, arg0, arg1, arg2);
}


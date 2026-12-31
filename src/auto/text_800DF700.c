/* Functions from 0x800DF700 to 0x800E2998, found by decomp-toolkit. */
#include "common.h"
extern u8 lbl_8049BD4C[]; /* JSUInputStream's vtable */;

typedef struct JSUIosBase {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 mState;
} JSUIosBase;
extern u8 lbl_8049BD74[];

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


typedef struct UnkStruct_800DF9DC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s16 unk_0x4;
    /* 0x06 */ s16 unk_0x6;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s16 unk_0x1C;
} UnkStruct_800DF9DC;

typedef struct UnkStruct_800DFA80 {
    /* 0x0 */ s16 unk_0x0;
    /* 0x2 */ s16 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_800DFA80;

typedef struct UnkStruct_800DFA98 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ s16 unk_0x4;
    /* 0x6 */ s16 unk_0x6;
    /* 0x8 */ s32 unk_0x8;
} UnkStruct_800DFA98;

typedef struct J3DShapeMtx {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 mUseMtxIndex;
} J3DShapeMtx; /* size = 0x8 */

/* fn_800E2968 returns its type, 'SMML' */
typedef struct J3DShapeMtxMulti {
    /* 0x0 */ J3DShapeMtx base;
    /* 0x8 */ u16 mUseMtxNum;
    /* 0xC */ u16* mUseMtxIndexTable;
} J3DShapeMtxMulti;

extern u8 lbl_8049AA28[];
extern u8 lbl_8049BAB0[];

extern u8 lbl_8049BA98[];
void dtor_80084580(void* ptr);
void* fn_800DF798(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049BA98;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DF9DC(UnkStruct_800DF9DC* self) {
    self->unk_0x4 = 0;
    self->unk_0x6 = 0;
    self->unk_0x8 = 0;
    self->unk_0xC = 0;
    self->unk_0x10 = 0;
    self->unk_0x14 = 0;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
}

void fn_800DFA04(UnkStruct_800DF9DC* self) {
    self->vtable = lbl_8049BAB0;
    self->unk_0x4 = 0;
    self->unk_0x6 = 0;
    self->unk_0x8 = 0;
    self->unk_0xC = 0;
    self->unk_0x10 = 0;
    self->unk_0x14 = 0;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
}

void* fn_800DFA38(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049BAB0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DFA80(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

void fn_800DFA98(UnkStruct_800DFA98* self) {
    self->vtable = lbl_8049AA28;
    self->unk_0x4 = 0;
    self->unk_0x6 = 1;
    self->unk_0x8 = 0;
}

void fn_800DFABC(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

void fn_800DFAD4(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

void fn_800DFAEC(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

u8* fn_800E1300(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

extern u8 lbl_8049BCB4[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800E2784(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049BCB4;
        if (self != NULL) {
            self->vtbl = lbl_8049BD4C;
            if (self != NULL) {
                self->vtbl = lbl_8049BD74;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800E27F0(void) {
    return 0x534D5942;
}

void fn_800E27FC(void) {

}

extern u8 lbl_8049BCDC[]; /* JSURandomInputStream's vtable */
extern u8 lbl_8049BD4C[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800E2800(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049BCDC;
        if (self != NULL) {
            self->vtbl = lbl_8049BD4C;
            if (self != NULL) {
                self->vtbl = lbl_8049BD74;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800E286C(void) {
    return 'SMBB';
}

extern u8 lbl_8049BD04[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800E2878(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049BD04;
        if (self != NULL) {
            self->vtbl = lbl_8049BD4C;
            if (self != NULL) {
                self->vtbl = lbl_8049BD74;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800E28E4(void) {
    return 'SMMC';
}

u16 fn_800E28F0(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 8);
}

u16 fn_800E28F8(J3DShapeMtxMulti* self, u16 idx) {
    return self->mUseMtxIndexTable[idx];
}

void fn_800E2908(void) {

}

extern u8 lbl_8049BD2C[];
extern u8 lbl_8049BD74[];
HandlerTable* fn_800E290C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049BD2C;
        if (self != NULL) {
            self->vtable = lbl_8049BD74;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800E2968(void) {
    return 'SMML';
}

u16 fn_800E2974(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 8);
}

u16 fn_800E297C(J3DShapeMtxMulti* self, u16 idx) {
    return self->mUseMtxIndexTable[idx];
}

s32 fn_800E298C(void) {
    return 0x534D4356;
}


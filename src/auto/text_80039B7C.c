/* Functions from 0x80039B7C to 0x8003AD90, found by decomp-toolkit. */
#include "common.h"

typedef struct Unk8053A29CEntry {
    /* 0x00 */ u8 unk_0x00[0x64];
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ s32 unk_0x68;
} Unk8053A29CEntry; // size 0x6C

typedef struct Unk8053A29C {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ Unk8053A29CEntry unk_0x14[1];
} Unk8053A29C;

typedef struct UnkNode {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ struct UnkNode* unk_0x30;
} UnkNode;

typedef struct UnkNodeOwner {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkNode* unk_0x0C;
} UnkNodeOwner;

extern void* lbl_80495408[];
extern Unk8053A29C* lbl_8053A29C;

void* fn_8003A528(void* self, s16 flag);
void dtor_80084580(void* ptr);
void fn_8003D7F4(UnkNode* node, s32 arg1, s32 arg2);
void fn_8003E818(UnkNode* node, s32 arg1);
void* fn_8003E074(UnkNode* node, void* arg1, u32 index);
void* fn_8003D990(UnkNode* node, void* data, u32 size);
void* fn_8003D65C(UnkNode* node, void* data, u32 size, u8 arg3);
BOOL fn_8003DB58(UnkNode* node, u32* id, void* dst, u32 size);

extern volatile s32 lbl_8053A3A0; // cleared by the DSP callback fn_80039BE0
extern s16 lbl_80539BE0;

u16 fn_8002D574(u32 index);
s32 fn_80039E20(u32* commands, u32 count, void (*callback)(void));

extern const f32 lbl_8053B290;
void fn_80039B80(u32 index) {
    u32 commands[2];
    u16 mask = fn_8002D574(index);

    commands[0] = (index << 16) | mask;
    fn_80039E20(commands, 0, NULL);
}

void fn_80039BE0(void) {
    lbl_8053A3A0 = 0;
}

void fn_80039C00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 commands[5];

    commands[0] = (arg0 & 0xFFFF) | 0x81000000;
    commands[1] = arg1;
    commands[2] = arg2;
    commands[3] = arg3;
    commands[4] = arg4;
    lbl_8053A3A0 = 1;
    fn_80039E20(commands, 5, fn_80039BE0);
    while (lbl_8053A3A0 != 0) {
    }
}

void fn_80039C80(f32 level) {
    lbl_80539BE0 = lbl_8053B290 * level;
}

/* Parser of the audio archive's "AA_<" command list, named after JSystem's JAUAudioArcInterpreter. */
typedef struct AudioArcInterpreter AudioArcInterpreter;

typedef struct AudioArcInterpreterVtbl {
    /* 0x00 */ void* rtti[2];
    /* 0x08 */ void* (*dtor)(AudioArcInterpreter* self, s16 flag);
    /* 0x0C */ void (*readWS)(AudioArcInterpreter* self, u32 id, const void* data, u32 flag);
    /* 0x10 */ void (*readBNK)(AudioArcInterpreter* self, u32 id, const void* data);
    /* 0x14 */ void (*readBSC)(AudioArcInterpreter* self, const void* data, u32 size);
    /* 0x18 */ void (*readBST)(AudioArcInterpreter* self, const void* data, u32 size);
    /* 0x1C */ void (*readBSTN)(AudioArcInterpreter* self, const void* data, u32 size);
    /* 0x20 */ void (*readBMS)(AudioArcInterpreter* self, u32 id, const void* data, u32 size);
    /* 0x24 */ void (*readBMS_fromArchive)(AudioArcInterpreter* self, u32 id);
    /* 0x28 */ void (*newVoiceBank)(AudioArcInterpreter* self, u32 id, u32 arg2);
    /* 0x2C */ void (*newDynamicSeqBlock)(AudioArcInterpreter* self, u32 size);
    /* 0x30 */ void (*readBSFT)(AudioArcInterpreter* self, const void* data);
    /* 0x34 */ void (*readMaxSeCategory)(AudioArcInterpreter* self, u8 arg1, u8 arg2, u8 arg3);
    /* 0x38 */ void (*beginBNKList)(AudioArcInterpreter* self, u32 arg1, u32 arg2);
    /* 0x3C */ void (*endBNKList)(AudioArcInterpreter* self);
    /* 0x40 */ void (*readCommandMore)(AudioArcInterpreter* self, u32 command);
} AudioArcInterpreterVtbl;

struct AudioArcInterpreter {
    /* 0x00 */ const AudioArcInterpreterVtbl* vtable;
    /* 0x04 */ const u32* mParsePointer;
    /* 0x08 */ const u8* mBase;
}; // size 0xC

extern const AudioArcInterpreterVtbl lbl_804953C0;
extern u8 lbl_8053A3B0;

u8 fn_8003A5E4(AudioArcInterpreter* self);

static inline u32 AudioArcInterpreter_readU32(AudioArcInterpreter* self) {
    const u32* ptr = self->mParsePointer;
    u32 value = *ptr++;

    self->mParsePointer = ptr;
    return value;
}

BOOL fn_8003A4E0(void) {
    return lbl_8053A3B0 == 1;
}

void fn_8003A500(void) {
    lbl_8053A3B0 = 1;
}

void fn_8003A50C(AudioArcInterpreter* self) {
    self->vtable = &lbl_804953C0;
    self->mBase = NULL;
    self->mParsePointer = NULL;
}

void* fn_8003A528(void* self, s16 flag) {
    if (self != NULL) {
        ((AudioArcInterpreter*)self)->vtable = &lbl_804953C0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

BOOL fn_8003A570(AudioArcInterpreter* self, const void* data) {
    const u32* command;
    u32 magic;

    self->mBase = data;
    self->mParsePointer = (const u32*)self->mBase;
    command = self->mParsePointer;
    magic = *command++;
    self->mParsePointer = command;
    if (magic != 'AA_<') {
        return FALSE;
    }
    while (fn_8003A5E4(self)) {
    }
    return TRUE;
}

BOOL fn_8003A570(AudioArcInterpreter* self, const void* data);

s32 fn_8003A5DC(void) {
    return 0;
}

u8 fn_8003A5E4(AudioArcInterpreter* self) {
    s32 command = AudioArcInterpreter_readU32(self);

    switch (command) {
        case '>_AA':
            return FALSE;
        case 'ws  ': {
            u32 id = AudioArcInterpreter_readU32(self);
            u32 offset = AudioArcInterpreter_readU32(self);
            u32 flag = AudioArcInterpreter_readU32(self);
            self->vtable->readWS(self, id, self->mBase + offset, flag);
            break;
        }
        case 'bnk ': {
            u32 id = AudioArcInterpreter_readU32(self);
            u32 offset = AudioArcInterpreter_readU32(self);
            self->vtable->readBNK(self, id, self->mBase + offset);
            break;
        }
        case 'bl_<': {
            u32 arg1 = AudioArcInterpreter_readU32(self);
            u32 arg2 = AudioArcInterpreter_readU32(self);
            self->vtable->beginBNKList(self, arg1, arg2);
            break;
        }
        case '>_bl':
            self->vtable->endBNKList(self);
            break;
        case 'bsc ': {
            u32 start = AudioArcInterpreter_readU32(self);
            u32 end = AudioArcInterpreter_readU32(self);
            self->vtable->readBSC(self, self->mBase + start, end - start);
            break;
        }
        case 'bst ': {
            u32 start = AudioArcInterpreter_readU32(self);
            u32 end = AudioArcInterpreter_readU32(self);
            self->vtable->readBST(self, self->mBase + start, end - start);
            break;
        }
        case 'bstn': {
            u32 start = AudioArcInterpreter_readU32(self);
            u32 end = AudioArcInterpreter_readU32(self);
            self->vtable->readBSTN(self, self->mBase + start, end - start);
            break;
        }
        case 'bms ': {
            u32 id = AudioArcInterpreter_readU32(self);
            u32 start = AudioArcInterpreter_readU32(self);
            u32 end = AudioArcInterpreter_readU32(self);
            self->vtable->readBMS(self, id, self->mBase + start, end - start);
            break;
        }
        case 'bmsa': {
            u32 id = AudioArcInterpreter_readU32(self);
            self->vtable->readBMS_fromArchive(self, id);
            break;
        }
        case 'vbnk': {
            u32 id = AudioArcInterpreter_readU32(self);
            u32 arg2 = AudioArcInterpreter_readU32(self);
            self->vtable->newVoiceBank(self, id, arg2);
            break;
        }
        case 'dsqb': {
            u32 size = AudioArcInterpreter_readU32(self);
            self->vtable->newDynamicSeqBlock(self, size);
            break;
        }
        case 'bsft': {
            u32 offset = AudioArcInterpreter_readU32(self);
            self->vtable->readBSFT(self, self->mBase + offset);
            break;
        }
        case 'sect': {
            u8 arg1;
            u8 arg2;
            u8 arg3;

            self->mParsePointer++;
            arg1 = *self->mParsePointer++;
            arg2 = *self->mParsePointer++;
            arg3 = *self->mParsePointer++;
            self->vtable->readMaxSeCategory(self, arg1, arg2, arg3);
            break;
        }
        default:
            self->vtable->readCommandMore(self, command);
            break;
    }
    return TRUE;
}

/* From fn_8003AA08 on: the loader class derived from AudioArcInterpreter, a separate original file
 * (it calls the interpreter's small functions). Drop the pragma once the file is split there. */
#pragma dont_inline on

BOOL fn_8003AA54(AudioArcInterpreter* self, const void* data) {
    return fn_8003A570(self, data);
}

void* fn_8003AB38(UnkNodeOwner* self, u32 index, void* arg2) {
    return fn_8003E074(self->unk_0x0C, arg2, index);
}

void* fn_8003AB68(UnkNodeOwner* self, void* data, u32 size) {
    return fn_8003D990(self->unk_0x0C, data, size);
}

void* fn_8003AB8C(UnkNodeOwner* self, void* data, u32 size) {
    return fn_8003D65C(self->unk_0x0C, data, size, 1);
}

void* fn_8003D728(UnkNode* node, void* data, u32 size, u8 arg3);
void* fn_8003ABB4(UnkNodeOwner* self, void* data, u32 size) {
    return fn_8003D728(self->unk_0x0C, data, size, 1);
}

BOOL fn_8003ABDC(UnkNodeOwner* self, u32 id, void* dst, u32 size) {
    u32 soundId = id;

    return fn_8003DB58(self->unk_0x0C, &soundId, dst, size);
}

BOOL fn_8003DBC0(UnkNode* node, u32* id, void* dst, u32 size);
BOOL fn_8003AC08(UnkNodeOwner* self, u32 id, void* dst, u32 size) {
    u32 soundId = id;

    return fn_8003DBC0(self->unk_0x0C, &soundId, dst, size);
}

void* fn_8003E188(UnkNode* node, void* arg1, u32 index);
void* fn_8003AC34(UnkNodeOwner* self, u32 index, void* arg2) {
    return fn_8003E188(self->unk_0x0C, arg2, index);
}

void fn_8003AC64(UnkNodeOwner* self, s32 arg1) {
    UnkNode* node = self->unk_0x0C;

    fn_8003E818(node->unk_0x30 == node ? node->unk_0x30 : NULL, arg1);
}

void fn_8003AC9C(UnkNodeOwner* self, s32 arg1) {
    fn_8003D7F4(self->unk_0x0C, arg1, 1);
}

void* fn_8003E2BC(UnkNode* node, void* data, u32 size);
void* fn_8003ACC4(UnkNodeOwner* self, void* data, u32 size) {
    return fn_8003E2BC(self->unk_0x0C, data, size);
}

void* fn_8003E3A4(UnkNode* node, void* data, u32 size);
void* fn_8003ACE8(UnkNodeOwner* self, void* data, u32 size) {
    return fn_8003E3A4(self->unk_0x0C, data, size);
}

void fn_8003AD0C(void* self, s32 index, s32 arg2, s32 arg3) {
    if (lbl_8053A29C != NULL) {
        Unk8053A29CEntry* entry = &lbl_8053A29C->unk_0x14[index];

        entry->unk_0x68 = arg2;
        entry->unk_0x64 = arg3;
    }
}

void* dtor_8003AD30(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80495408;
        fn_8003A528(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

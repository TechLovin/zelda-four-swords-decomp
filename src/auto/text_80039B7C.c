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
    /* 0x00 */ void** vtable;
    /* 0x04 */ u8 unk_0x04[0x8];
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
void* fn_8003DC90(UnkNode* node, u32 id, s32 arg2, s32 arg3);
void* fn_8003D65C(UnkNode* node, void* data, u32 size, u8 arg3);
BOOL fn_8003DB58(UnkNode* node, u32* id, void* dst, u32 size);

extern volatile s32 lbl_8053A3A0; // cleared by the DSP callback fn_80039BE0
extern u16 lbl_80539BE0;

u16 fn_8002D574(u32 index);

/* Queue of commands sent to the DSP and waiting for its reply. */
typedef void (*DspTaskCallback)(u16 index);

typedef struct DspTaskWork {
    /* 0x00 */ u16 command;
    /* 0x04 */ DspTaskCallback callback;
} DspTaskWork; // size 0x8

extern DspTaskWork lbl_804B4A00[16];
extern u32 lbl_8053A3A8; // read index
extern u32 lbl_8053A3AC; // write index

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
u32 fn_80051CB4(void);      // DSPCheckMailToDSP
void fn_80051CEC(u32 mail); // DSPSendMailToDSP
void fn_80051D00(void);     // DSPAssertInt

BOOL fn_8003A4E0(void);
s32 fn_80039E20(u32* commands, u32 count, DspTaskCallback callback);
s32 fn_80039F60(u32 command, DspTaskCallback callback);

typedef void (*DSPCallback)(void* task);

typedef struct DSPTaskInfo {
    /* 0x00 */ volatile u32 state;
    /* 0x04 */ volatile u32 priority;
    /* 0x08 */ volatile u32 flags;
    /* 0x0C */ u16* iram_mmem_addr;
    /* 0x10 */ u32 iram_length;
    /* 0x14 */ u32 iram_addr;
    /* 0x18 */ u16* dram_mmem_addr;
    /* 0x1C */ u32 dram_length;
    /* 0x20 */ u32 dram_addr;
    /* 0x24 */ u16 dsp_init_vector;
    /* 0x26 */ u16 dsp_resume_vector;
    /* 0x28 */ DSPCallback init_cb;
    /* 0x2C */ DSPCallback res_cb;
    /* 0x30 */ DSPCallback done_cb;
    /* 0x34 */ DSPCallback req_cb;
    /* 0x38 */ struct DSPTaskInfo* next;
    /* 0x3C */ struct DSPTaskInfo* prev;
} DSPTaskInfo;

extern u8 lbl_804936A0[]; // DSP program (IRAM)
extern u8 lbl_804B2A00[]; // DSP data (DRAM)
extern DSPTaskInfo lbl_804B29A0;

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
u32 fn_80051CC4(void);                // DSPCheckMailFromDSP
u32 fn_80051CD4(void);                // DSPReadMailFromDSP
void fn_80051D40(void);               // DSPInit
void fn_80052180(DSPTaskInfo* task);  // __DSP_insert_task
void fn_80039F20(void);
void fn_8003A0A0(DSPTaskInfo* task);
void fn_8003A500(void);

/* Dolphin SDK OSContext.c */
typedef struct OSContext {
    /* 0x000 */ u32 gpr[32];
    /* 0x080 */ u32 cr;
    /* 0x084 */ u32 lr;
    /* 0x088 */ u32 ctr;
    /* 0x08C */ u32 xer;
    /* 0x090 */ f64 fpr[32];
    /* 0x190 */ u32 fpscr_pad;
    /* 0x194 */ u32 fpscr;
    /* 0x198 */ u32 srr0;
    /* 0x19C */ u32 srr1;
    /* 0x1A0 */ u16 mode;
    /* 0x1A2 */ u16 state;
    /* 0x1A4 */ u32 gqr[8];
    /* 0x1C4 */ u32 psf_pad;
    /* 0x1C8 */ f64 psf[32];
} OSContext; // size 0x2C8

void OSClearContext(OSContext* context);
void OSSetCurrentContext(OSContext* context);

volatile u16 __DSPRegs[32] : 0xCC005000;

extern DSPTaskInfo* lbl_8053A690; // __DSP_first_task
extern DSPTaskInfo* lbl_8053A694; // __DSP_curr_task

void fn_80051E54(DSPTaskInfo* curr, DSPTaskInfo* next); // __DSP_exec_task
void fn_80052220(DSPTaskInfo* task);                    // __DSP_remove_task
void fn_8003A4A0(void);

extern volatile u8 lbl_8053A3B0;  // DSP status, 1 when running
extern BOOL lbl_8053A3B4;         // a command is waiting in lbl_804B4A80
extern DSPTaskInfo* lbl_8053A3B8; // prior task
extern u32 lbl_804B4A80[3];       // arguments of the waiting command
extern const char lbl_8045D3B0[]; // "Already inited prior DSP task\n"

void OSReport(const char* msg, ...);
void fn_80051FF4(DSPTaskInfo* task); // __DSP_boot_task

extern const f32 lbl_8053B290;

/* Up to fn_8003A4E0: the DSP task code, a separate original file built for size with 32-byte function
 * alignment (its loops aren't unrolled and are padded with nops). */
#pragma push
#pragma optimize_for_size on
#pragma function_align 32
#pragma dont_inline on /* fn_8003A4A0 calls the small fn_8003A440 */

void fn_80039B80(u32 index) {
    u32 commands[2];
    u16 mask = fn_8002D574(index);

    commands[0] = (index << 16) | mask;
    fn_80039E20(commands, 0, NULL);
}

void fn_80039BE0(u16 index) {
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

void fn_80039CC0(u32 arg0, u32 arg1, u32 arg2) {
    u32 commands[3];

    commands[0] = ((arg0 & 0xFF) << 16) | 0x82000000 | lbl_80539BE0;
    commands[1] = arg1;
    commands[2] = arg2;
    fn_80039E20(commands, 3, NULL);
}

#pragma push
#pragma optimize_for_size on
#pragma function_align 32
void fn_80039D20(void* task) {
    while (fn_80051CC4() == 0) {
    }
    fn_80051CD4();
    fn_80051CC4();
    fn_8003A500();
}
#pragma pop
void fn_80039D60(DSPCallback requestCallback) {
    fn_80039F20();
    lbl_804B29A0.priority = 0xF0;
    lbl_804B29A0.iram_mmem_addr = (u16*)(lbl_804936A0 + 0x80000000);
    lbl_804B29A0.iram_length = 0x1D20;
    lbl_804B29A0.iram_addr = 0;
    lbl_804B29A0.dram_mmem_addr = (u16*)(lbl_804B2A00 + 0x80000000);
    lbl_804B29A0.dram_length = 0x2000;
    lbl_804B29A0.dram_addr = 0;
    lbl_804B29A0.dsp_init_vector = 0;
    lbl_804B29A0.dsp_resume_vector = 0x10;
    lbl_804B29A0.init_cb = fn_80039D20;
    lbl_804B29A0.res_cb = NULL;
    lbl_804B29A0.done_cb = NULL;
    lbl_804B29A0.req_cb = requestCallback;
    fn_80051D40();
    fn_8003A0A0(&lbl_804B29A0);
}

s32 fn_80039E20(u32* commands, u32 count, DspTaskCallback callback) {
    u32 i;
    BOOL level;
    s32 result;

    while (!fn_8003A4E0()) {
    }
    level = OSDisableInterrupts();
    if (fn_80051CB4()) {
        OSRestoreInterrupts(level);
        return -1;
    }
    fn_80051CEC(count);
    fn_80051D00();
    while (fn_80051CB4()) {
    }
    if (count == 0) {
        count = 1;
    }
    if (callback != NULL) {
        result = fn_80039F60(commands[0], callback);
    }
    for (i = 0; i < count; i++) {
        fn_80051CEC(commands[i]);
        while (fn_80051CB4()) {
        }
    }
    OSRestoreInterrupts(level);
    return result;
}

#pragma push
#pragma optimize_for_size on
void fn_80039F20(void) {
    u32 i;

    for (i = 0; i < 16; i++) {
        lbl_804B4A00[i].callback = NULL;
    }
}
#pragma pop
s32 fn_80039F60(u32 command, DspTaskCallback callback) {
    u32 index = lbl_8053A3AC;
    u32 next = (index + 1) & 0xF;

    if (next == lbl_8053A3A8) {
        return 0;
    }
    lbl_804B4A00[index].command = command >> 16;
    lbl_804B4A00[index].callback = callback;
    lbl_8053A3AC = next;
    return index + 1;
}

void fn_80039FC0(u16 command) {
    if (command == lbl_804B4A00[lbl_8053A3A8].command) {
        if (lbl_804B4A00[lbl_8053A3A8].callback != NULL) {
            lbl_804B4A00[lbl_8053A3A8].callback(lbl_8053A3A8);
        }
        lbl_8053A3A8 = (lbl_8053A3A8 + 1) & 0xF;
    }
}

DSPTaskInfo* fn_8003A040(DSPTaskInfo* task) {
    BOOL enabled = OSDisableInterrupts();

    fn_80052180(task);
    task->state = 0;
    task->flags = 1;
    OSRestoreInterrupts(enabled);
    return task;
}

void fn_8003A0A0(DSPTaskInfo* task) {
    BOOL enabled;

    if (lbl_8053A3B8 != NULL) {
        OSReport(lbl_8045D3B0);
        return;
    }
    enabled = OSDisableInterrupts();
    lbl_8053A3B8 = task;
    task->state = 0;
    task->flags = 1;
    fn_80051FF4(task);
    OSRestoreInterrupts(enabled);
}

void fn_8003A120(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    u32 mail;
    u16 reg;

    reg = __DSPRegs[5];
    reg = (reg & ~0x28) | 0x80;
    __DSPRegs[5] = reg;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (lbl_8053A3B0 == 1 || lbl_8053A3B0 == 0) {
        lbl_8053A694 = lbl_8053A3B8;
    }

    while (fn_80051CC4() == 0) {
    }
    mail = fn_80051CD4();
    if ((lbl_8053A694->flags & 2) && mail == 0xDCD10002) {
        mail = 0xDCD10003;
    }

    switch (mail) {
        case 0xDCD10000:
            lbl_8053A694->state = 1;
            if (lbl_8053A694 == lbl_8053A3B8) {
                lbl_8053A3B0 = 1;
            }
            if (lbl_8053A694->init_cb != NULL) {
                lbl_8053A694->init_cb(lbl_8053A694);
            }
            break;
        case 0xDCD10001:
            lbl_8053A694->state = 1;
            if (lbl_8053A694 == lbl_8053A3B8) {
                lbl_8053A3B0 = 1;
                fn_8003A4A0();
            }
            if (lbl_8053A694->res_cb != NULL) {
                lbl_8053A694->res_cb(lbl_8053A694);
            }
            break;
        case 0xDCD10002:
            fn_80051CEC(0xCDD10001);
            while (fn_80051CB4()) {
            }
            lbl_8053A694->state = 2;
            if (lbl_8053A694->next == NULL && lbl_8053A3B4) {
                fn_80051E54(lbl_8053A694, lbl_8053A3B8);
                lbl_8053A3B4 = FALSE;
                lbl_8053A694 = lbl_8053A3B8;
            } else {
                fn_80051E54(lbl_8053A694, lbl_8053A694->next);
                lbl_8053A694 = lbl_8053A694->next;
            }
            break;
        case 0xDCD10003:
            if (lbl_8053A694->done_cb != NULL) {
                lbl_8053A694->done_cb(lbl_8053A694);
            }
            fn_80051CEC(0xCDD10001);
            while (fn_80051CB4()) {
            }
            lbl_8053A694->state = 3;
            if (lbl_8053A694->next == NULL) {
                fn_80051E54(NULL, lbl_8053A3B8);
                fn_80052220(lbl_8053A694);
                lbl_8053A694 = lbl_8053A3B8;
            } else {
                fn_80051E54(NULL, lbl_8053A694->next);
                lbl_8053A694 = lbl_8053A694->next;
                fn_80052220(lbl_8053A694->prev);
            }
            break;
        case 0xDCD10004:
            if (lbl_8053A694->req_cb != NULL) {
                lbl_8053A694->req_cb(lbl_8053A694);
            }
            break;
        case 0xDCD10005:
            if (lbl_8053A690 == NULL || lbl_8053A3B4) {
                fn_80051CEC(0xCDD10003);
                while (fn_80051CB4()) {
                }
                lbl_8053A3B4 = FALSE;
                lbl_8053A694 = lbl_8053A3B8;
                fn_8003A4A0();
            } else {
                lbl_8053A3B0 = 3;
                fn_80051CEC(0xCDD10001);
                while (fn_80051CB4()) {
                }
                fn_80051E54(lbl_8053A3B8, lbl_8053A690);
                lbl_8053A694 = lbl_8053A690;
            }
            break;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

void fn_8003A440(u32 arg0, u32 arg1, u32 arg2) {
    if (lbl_8053A3B0 != 1) {
        lbl_804B4A80[0] = arg0;
        lbl_804B4A80[1] = arg1;
        lbl_804B4A80[2] = arg2;
        lbl_8053A3B4 = TRUE;
    } else {
        fn_80039CC0(arg0, arg1, arg2);
        lbl_8053A3B4 = FALSE;
    }
}

void fn_8003A4A0(void) {
    if (lbl_8053A3B4) {
        fn_8003A440(lbl_804B4A80[0], lbl_804B4A80[1], lbl_804B4A80[2]);
    }
}

#pragma pop

/* Parser of the audio archive's "AA_<" command list, named after JSystem's JAUAudioArcInterpreter. */
extern const void* lbl_804953C0[]; /* JAUAudioArcInterpreter vtable */

BOOL fn_8003A4E0(void) {
    return lbl_8053A3B0 == 1;
}

void fn_8003A500(void) {
    lbl_8053A3B0 = 1;
}

#pragma cplusplus on
struct JAUAudioArcInterpreter {
    /* 0x08 */ virtual ~JAUAudioArcInterpreter();
    /* 0x0C */ virtual void readWS(u32 id, const void* data, u32 flag) = 0;
    /* 0x10 */ virtual void readBNK(u32 id, const void* data) = 0;
    /* 0x14 */ virtual void readBSC(const void* data, u32 size) = 0;
    /* 0x18 */ virtual void readBST(const void* data, u32 size) = 0;
    /* 0x1C */ virtual void readBSTN(const void* data, u32 size) = 0;
    /* 0x20 */ virtual void readBMS(u32 id, const void* data, u32 size) = 0;
    /* 0x24 */ virtual void readBMS_fromArchive(u32 id) = 0;
    /* 0x28 */ virtual void newVoiceBank(u32 id, u32 arg1) = 0;
    /* 0x2C */ virtual void newDynamicSeqBlock(u32 size) = 0;
    /* 0x30 */ virtual void readBSFT(const void* data) = 0;
    /* 0x34 */ virtual void readMaxSeCategory(u8 arg0, u8 arg1, u8 arg2) = 0;
    /* 0x38 */ virtual void beginBNKList(u32 arg0, u32 arg1) = 0;
    /* 0x3C */ virtual void endBNKList() = 0;
    /* 0x40 */ virtual s32 readCommandMore(u32 command); /* fn_8003A5DC */

    u32 readU32() {
        u32 value = *mParsePointer;

        mParsePointer++;
        return value;
    }

    /* 0x00 vtable */
    /* 0x04 */ const u32* mParsePointer;
    /* 0x08 */ const u8* mBase;
}; // size 0xC

extern "C" u8 fn_8003A5E4(JAUAudioArcInterpreter* self);

extern "C" void fn_8003A50C(JAUAudioArcInterpreter* self) {
    *(const void***)self = lbl_804953C0;
    self->mBase = 0;
    self->mParsePointer = 0;
}

extern "C" void* fn_8003A528(void* self, s16 flag) {
    if (self != NULL) {
        *(const void***)self = lbl_804953C0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" u8 fn_8003A570(JAUAudioArcInterpreter* self, const void* data) {
    self->mBase = (const u8*)data;
    self->mParsePointer = (const u32*)self->mBase;
    if (self->readU32() != 'AA_<') {
        return FALSE;
    }
    while (fn_8003A5E4(self)) {
    }
    return TRUE;
}

extern "C" s32 fn_8003A5DC(void) {
    return 0;
}

/* Reads and runs one command; FALSE at the end of the list. */
extern "C" u8 fn_8003A5E4(JAUAudioArcInterpreter* self) {
    const u32* ptr = self->mParsePointer;
    s32 command = *ptr++;

    self->mParsePointer = ptr;
    switch (command) {
        case '>_AA':
            return FALSE;
        case 'ws  ': {
            u32 id = self->readU32();
            u32 offset = self->readU32();
            u32 flag = self->readU32();
            self->readWS(id, self->mBase + offset, flag);
            break;
        }
        case 'bnk ': {
            u32 id = self->readU32();
            u32 offset = self->readU32();
            self->readBNK(id, self->mBase + offset);
            break;
        }
        case 'bl_<': {
            u32 arg0 = self->readU32();
            u32 arg1 = self->readU32();
            self->beginBNKList(arg0, arg1);
            break;
        }
        case '>_bl':
            self->endBNKList();
            break;
        case 'bsc ': {
            u32 start = self->readU32();
            u32 end = self->readU32();
            self->readBSC(self->mBase + start, end - start);
            break;
        }
        case 'bst ': {
            u32 start = self->readU32();
            u32 end = self->readU32();
            self->readBST(self->mBase + start, end - start);
            break;
        }
        case 'bstn': {
            u32 start = self->readU32();
            u32 end = self->readU32();
            self->readBSTN(self->mBase + start, end - start);
            break;
        }
        case 'bms ': {
            u32 id = self->readU32();
            u32 start = self->readU32();
            u32 end = self->readU32();
            self->readBMS(id, self->mBase + start, end - start);
            break;
        }
        case 'bmsa': {
            u32 id = self->readU32();
            self->readBMS_fromArchive(id);
            break;
        }
        case 'vbnk': {
            u32 id = self->readU32();
            u32 arg1 = self->readU32();
            self->newVoiceBank(id, arg1);
            break;
        }
        case 'dsqb': {
            u32 size = self->readU32();
            self->newDynamicSeqBlock(size);
            break;
        }
        case 'bsft': {
            u32 offset = self->readU32();
            self->readBSFT(self->mBase + offset);
            break;
        }
        case 'sect': {
            const u8** bytes = (const u8**)&self->mParsePointer;
            u8 arg0;
            u8 arg1;
            u8 arg2;

            (*bytes)++;
            arg0 = *(*bytes)++;
            arg1 = *(*bytes)++;
            arg2 = *(*bytes)++;
            self->readMaxSeCategory(arg0, arg1, arg2);
            break;
        }
        default:
            self->readCommandMore(command);
            break;
    }
    return TRUE;
}


#pragma cplusplus reset

/* From fn_8003AA08 on: the loader class derived from JAUAudioArcInterpreter, a separate original file
 * (it calls the interpreter's small functions). Drop the pragma once the file is split there. */
#pragma dont_inline on

UnkNodeOwner* fn_8003AA08(UnkNodeOwner* self, UnkNode* node) {
    fn_8003A50C((struct JAUAudioArcInterpreter*)self);
    self->vtable = lbl_80495408;
    self->unk_0x0C = node;
    return self;
}

u8 fn_8003AA54(struct JAUAudioArcInterpreter* self, const void* data) {
    return fn_8003A570(self, data);
}

u8 fn_8003AA74(UnkNodeOwner* self, u32 id) {
    u8 result;
    void* data = fn_8003DC90(self->unk_0x0C, id, 1, 0);

    result = FALSE;
    if (data != NULL && fn_8003A570((struct JAUAudioArcInterpreter*)self, data)) {
        result = TRUE;
    }
    return result;
}

void fn_8003DDA4(UnkNode* node, u32 id, const void* data);
void fn_8003DE70(UnkNode* node, u32 id, u32 flag);
void fn_8003AAD8(UnkNodeOwner* self, u32 id, const void* data, u32 flag) {
    fn_8003DDA4(self->unk_0x0C, id, data);
    if (flag != 0) {
        fn_8003DE70(self->unk_0x0C, id, flag);
    }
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

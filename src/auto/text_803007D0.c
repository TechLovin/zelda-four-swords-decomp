// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 pad_0x00[0x20];
} OSMessageQueue; // size 0x20

typedef struct OSThread {
    /* 0x000 */ u8 pad_0x000[0x318];
} OSThread; // size 0x318

/* header of a GBA program */
typedef struct UnkGbaProgram {
    /* 0x00 */ u8 unk_0x00[0xAC];
    /* 0xAC */ u8 mGameCode[4];
    /* 0xB0 */ u8 unk_0xB0[0xBD - 0xB0];
    /* 0xBD */ u8 mComplement; // checksum of 0xA0-0xBC
    /* 0xBE */ u8 unk_0xBE[0xC8 - 0xBE];
    /* 0xC8 */ u32 unk_0xC8; // start tick
} UnkGbaProgram;

typedef struct UnkStruct_804D6AB8 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 mPort;
    /* 0x02 */ u8 unk_0x02;
    /* 0x03 */ u8 unk_0x03;
    /* 0x04 */ u32 unk_0x04;
    /* 0x08 */ u32 unk_0x08;
    /* 0x0C */ u32 unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x10];
} UnkStruct_804D6AB8; // size 0x20

/* one entry per port */
typedef struct UnkStruct_804DB798 {
    /* 0x00 */ OSMessageQueue mMessageQueue;
    /* 0x20 */ OSMessage mMessage;
    /* 0x24 */ void (*mCallback)(struct UnkStruct_804DB798* self, u32 message);
    /* 0x28 */ UnkStruct_804D6AB8 unk_0x28;
    /* 0x48 */ u32 unk_0x48;
    /* 0x4C */ UnkGbaProgram* mProgram;
    /* 0x50 */ s32 mProgramSize;
    /* 0x54 */ u8 unk_0x54[0xD0 - 0x54];
    /* 0xD0 */ s8 mPort;
    /* 0xD1 */ u8 unk_0xD1[0xDA - 0xD1];
    /* 0xDA */ u8 unk_0xDA;
    /* 0xDB */ u8 unk_0xDB;
    /* 0xDC */ u8 unk_0xDC;
    /* 0xDD */ u8 unk_0xDD;
    /* 0xDE */ u8 unk_0xDE;
    /* 0xDF */ u8 unk_0xDF;
} UnkStruct_804DB798; // size 0xE0

// C++: virtual calls, and the .bss objects are laid out in declaration order
#pragma cplusplus on
/* names from JSystem, inferred */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual s32 getResSize(const void* resource) const;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ JKRArchive* unk_0x58;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern const char lbl_804711F0[]; /* "client_thread.bin" */
extern JKRArchive* lbl_8053ACB8;
extern UnkGbaProgram* lbl_8053ACBC;
extern s32 lbl_8053ACC0;       /* size of the program */
extern const u8* lbl_8053ACC4; /* the disc's game code */
extern u32 lbl_8053ACC8;       /* start tick */

void* memset(void* dst, int value, u32 size);
u32 OSGetTick(void);
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count); /* OSInitMessageQueue */
BOOL fn_8004581C(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority,
                 u16 attribute);   /* OSCreateThread */
s32 fn_80045D44(OSThread* thread); /* OSResumeThread */
const u8* fn_8004AE90(void);       /* DVDGetCurrentDiskID */
void fn_80075580(void);            /* GBAInit */
void fn_80300A8C(UnkStruct_804DB798* self, u32 message);
void* fn_80300E1C(void* param);
}

UnkStruct_804D6AB8 lbl_804D6AB8[4];
OSThread lbl_804D6B38[4];
u8 lbl_804D7798[4][0x1000]; // thread stacks
UnkStruct_804DB798 lbl_804DB798[4];

static inline void setGameCode(UnkGbaProgram* program, const u8* gameCode) {
    u8* header = (u8*)program;
    s32 i;
    u8 checksum = 0xE7;

    program->mGameCode[0] = gameCode[0];
    program->mGameCode[1] = gameCode[1];
    program->mGameCode[2] = gameCode[2];
    program->mGameCode[3] = gameCode[3];

    for (i = 0xA0; i < 0xBD; i++) {
        checksum -= header[i];
    }
    header[i] = checksum;
}

static inline void initPort(UnkStruct_804DB798* self, s32 port, UnkGbaProgram* program, s32 programSize) {
    memset(self, 0, sizeof(UnkStruct_804DB798));
    self->mPort = port;
    self->mCallback = fn_80300A8C;
    self->mProgram = program;
    self->mProgramSize = programSize;
    self->unk_0xDA = 0x1A;
    self->unk_0xDC = 1;
    self->unk_0xDD = 0;
    self->unk_0xDE = 0;
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
}

static inline void initPortByLocal(s32 port, UnkGbaProgram* program, s32 programSize) {
    UnkStruct_804DB798* self = &lbl_804DB798[port];

    memset(self, 0, sizeof(UnkStruct_804DB798));
    self->mPort = port;
    self->mCallback = fn_80300A8C;
    self->mProgram = program;
    self->mProgramSize = programSize;
    self->unk_0xDA = 0x1A;
    self->unk_0xDC = 1;
    self->unk_0xDD = 0;
    self->unk_0xDE = 0;
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
}

static inline void initPortByIndex(s32 port, UnkGbaProgram* program, s32 programSize) {
    memset(&lbl_804DB798[port], 0, sizeof(UnkStruct_804DB798));
    lbl_804DB798[port].mPort = port;
    lbl_804DB798[port].mCallback = fn_80300A8C;
    lbl_804DB798[port].mProgram = program;
    lbl_804DB798[port].mProgramSize = programSize;
    lbl_804DB798[port].unk_0xDA = 0x1A;
    lbl_804DB798[port].unk_0xDC = 1;
    lbl_804DB798[port].unk_0xDD = 0;
    lbl_804DB798[port].unk_0xDE = 0;
    fn_80042EBC(&lbl_804DB798[port].mMessageQueue, &lbl_804DB798[port].mMessage, 1);
}

static inline void startPort(UnkStruct_804DB798* self, OSThread* thread, u8* stacks, s32 port, UnkGbaProgram* program,
                             s32 programSize) {
    initPort(self, port, program, programSize);
    // the stack grows down from its end
    fn_8004581C(thread, fn_80300E1C, self, stacks + (port * 0x1000 + 0x1000), 0x1000, 8, 0);
    fn_80045D44(thread);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803007D0(void) {
    s32 i;

    lbl_8053ACC4 = fn_8004AE90();
    fn_80075580();

    lbl_8053ACB8 = lbl_80529DEC.unk_0x58;
    lbl_8053ACBC = (UnkGbaProgram*)lbl_8053ACB8->getResource('????', lbl_804711F0);
    lbl_8053ACC0 = lbl_8053ACB8->getResSize(lbl_8053ACB8->getResource('????', lbl_804711F0));
    lbl_8053ACC8 = OSGetTick();
    lbl_8053ACBC->unk_0xC8 = lbl_8053ACC8;
    setGameCode(lbl_8053ACBC, lbl_8053ACC4);

    for (i = 0; i < 4; i++) {
        u8* stackEnd = lbl_804D7798[0] + (i * 0x1000 + 0x1000); // the stack grows down from its end
        OSThread* thread = &lbl_804D6B38[i];
        UnkStruct_804DB798* port = &lbl_804DB798[i];

        initPort(port, i, lbl_8053ACBC, lbl_8053ACC0);
        fn_8004581C(thread, fn_80300E1C, port, stackEnd, 0x1000, 8, 0);
        fn_80045D44(thread);
    }
}
#pragma cplusplus reset

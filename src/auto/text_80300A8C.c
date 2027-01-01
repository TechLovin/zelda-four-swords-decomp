// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 pad_0x00[0x20];
} OSMessageQueue; // size 0x20

#define OS_MESSAGE_BLOCK 1

/* JOY bus status */
#define GBA_JSTAT_SEND 0x08
#define GBA_JSTAT_PSF0 0x10
#define GBA_JSTAT_PSF1 0x20
#define GBA_JSTAT_MASK (GBA_JSTAT_PSF0 | GBA_JSTAT_PSF1)

/* packet shared with the GBA */
typedef struct UnkStruct_804D6AB8 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 mPort;
    /* 0x02 */ u8 unk_0x02;
    /* 0x03 */ u8 unk_0x03;
    /* 0x04 */ u32 unk_0x04; // start tick
    /* 0x08 */ u32 unk_0x08; // tick of the last connection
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
    /* 0x4C */ void* mProgram;
    /* 0x50 */ s32 mProgramSize;
    /* 0x54 */ u8 unk_0x54[0xD0 - 0x54];
    /* 0xD0 */ s8 mPort;
    /* 0xD1 */ u8 unk_0xD1[0xD3 - 0xD1];
    /* 0xD3 */ u8 unk_0xD3;
    /* 0xD4 */ u8 mStatus;
    /* 0xD5 */ u8 unk_0xD5[0xD8 - 0xD5];
    /* 0xD8 */ u8 unk_0xD8;
    /* 0xD9 */ u8 unk_0xD9;
    /* 0xDA */ u8 unk_0xDA;
    /* 0xDB */ u8 unk_0xDB;
    /* 0xDC */ u8 unk_0xDC;
    /* 0xDD */ u8 unk_0xDD;
    /* 0xDE */ u8 unk_0xDE;
    /* 0xDF */ u8 unk_0xDF;
} UnkStruct_804DB798; // size 0xE0

extern UnkStruct_804D6AB8 lbl_804D6AB8[4];
extern u32 lbl_8053ACC8; /* start tick */

void* memset(void* dst, int value, u32 size);
u32 OSGetTick(void);
BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags); /* OSSendMessage */
int fn_8006AEE4(const void* s1, const void* s2, u32 n);                /* memcmp */
s32 fn_80075688(s32 chan, u8* status);                                 /* GBAGetStatus */
s32 fn_80076968(s32 chan, u8* dst, u8* status);                        /* GBARead */
s32 fn_80076AC0(s32 chan, u8* src, u8* status);                        /* GBAWrite */

void fn_80300A8C(UnkStruct_804DB798* self, u32 message) {
    BOOL isNew = TRUE;
    u8 old_0x02;
    u32 old_0x0C;
    u32 tick;
    BOOL isReconnect = FALSE;
    u32 sendData;
    u32 recvData;
    s32 result;

    self->unk_0xD8 = 0;
    self->unk_0xD9 = 1;
    self->unk_0xD3 = 3;

    tick = self->unk_0x28.unk_0x08;
    self->unk_0x28.unk_0x08 = lbl_804D6AB8[self->mPort].unk_0x08;

    if (self->unk_0x28.unk_0x00 == 0) {
        if (self->unk_0x28.unk_0x03 == 0) {
            UnkStruct_804D6AB8* packet = &lbl_804D6AB8[self->mPort];
            memset(packet, 0, sizeof(UnkStruct_804D6AB8));
            packet->mPort = self->mPort;
            packet->unk_0x03 = 1;
            packet->unk_0x04 = lbl_8053ACC8;
            lbl_804D6AB8[self->mPort].unk_0x02 = self->unk_0x28.unk_0x02;
            lbl_804D6AB8[self->mPort].unk_0x0C = self->unk_0x28.unk_0x0C;
            self->unk_0x48 = OSGetTick();
            lbl_804D6AB8[self->mPort].unk_0x08 = self->unk_0x48;
            fn_80042F1C(&self->mMessageQueue, (OSMessage)5, OS_MESSAGE_BLOCK);
        } else {
            if (fn_8006AEE4(&self->unk_0x28, &lbl_804D6AB8[self->mPort], sizeof(UnkStruct_804D6AB8)) == 0 &&
                self->unk_0xDD == 0 &&
                (tick == lbl_804D6AB8[self->mPort].unk_0x08 || tick == self->unk_0x48)) {
                lbl_804D6AB8[self->mPort].unk_0x08 = tick;
                self->unk_0x48 = tick;
                isNew = FALSE;
            }
            if (isNew) {
                isReconnect = TRUE;
                fn_80042F1C(&self->mMessageQueue, (OSMessage)4, OS_MESSAGE_BLOCK);
                self->unk_0xDD = 0;
            }
        }
    } else {
        old_0x02 = self->unk_0x28.unk_0x02;
        self->unk_0x28.unk_0x02 = lbl_804D6AB8[self->mPort].unk_0x02;
        old_0x0C = self->unk_0x28.unk_0x0C;
        self->unk_0x28.unk_0x0C = lbl_804D6AB8[self->mPort].unk_0x0C;

        if (fn_8006AEE4(&self->unk_0x28, &lbl_804D6AB8[self->mPort], sizeof(UnkStruct_804D6AB8)) == 0 &&
            self->unk_0xDD == 0 && (tick == lbl_804D6AB8[self->mPort].unk_0x08 || tick == self->unk_0x48)) {
            lbl_804D6AB8[self->mPort].unk_0x08 = tick;
            self->unk_0x48 = tick;
            lbl_804D6AB8[self->mPort].unk_0x02 = old_0x02;
            lbl_804D6AB8[self->mPort].unk_0x0C = old_0x0C;
            isNew = FALSE;
        }
        if (isNew) {
            fn_80042F1C(&self->mMessageQueue, (OSMessage)3, OS_MESSAGE_BLOCK);
            self->unk_0xDD = 0;
        }
    }

    if (!isNew || isReconnect) {
        if (fn_80075688(self->mPort, &self->mStatus) == 0 && self->mStatus == GBA_JSTAT_MASK) {
            if (isReconnect) {
                sendData = tick;
            } else {
                sendData = OSGetTick();
                lbl_804D6AB8[self->mPort].unk_0x08 = sendData;
            }
            if (fn_80076AC0(self->mPort, (u8*)&sendData, &self->mStatus) == 0 &&
                (self->mStatus & GBA_JSTAT_MASK) == GBA_JSTAT_MASK &&
                fn_80075688(self->mPort, &self->mStatus) == 0 &&
                self->mStatus == (GBA_JSTAT_MASK | GBA_JSTAT_SEND)) {
                result = fn_80076968(self->mPort, (u8*)&recvData, &self->mStatus);
                if (!isReconnect && result == 0 && sendData == recvData &&
                    (self->mStatus & GBA_JSTAT_MASK) == GBA_JSTAT_MASK) {
                    self->unk_0x48 = sendData;
                    self->unk_0xD8 = 1;
                    self->unk_0xD9 = 0;
                    self->unk_0xD3 = 0;
                    self->unk_0xDE = 1;
                }
            }
        }
    }
}

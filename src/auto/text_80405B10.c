// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80405B10_Child {
    /* 0x00 */ u8 unk_0x00[0x22];
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x26 - 0x24];
    /* 0x26 */ s16 unk_0x26;
} UnkStruct_80405B10_Child;

typedef struct UnkStruct_80405B10 {
    /* 0x000 */ u8 unk_0x000[0x120];
    /* 0x120 */ UnkStruct_80405B10_Child* unk_0x120;
    /* 0x124 */ UnkStruct_80405B10_Child* unk_0x124;
    /* 0x128 */ u8 unk_0x128[0x340 - 0x128];
    /* 0x340 */ s32 unk_0x340; /* row of the tables below */
    /* 0x344 */ u8 unk_0x344[0x348 - 0x344];
    /* 0x348 */ s32 unk_0x348;
    /* 0x34C */ s32 unk_0x34C; /* cursor position */
    /* 0x350 */ u8 unk_0x350[0x38C - 0x350];
    /* 0x38C */ s32 unk_0x38C; /* flags, 4 bits per row */
    /* 0x390 */ u8 unk_0x390[0x65E - 0x390];
    /* 0x65E */ u8 unk_0x65E;
} UnkStruct_80405B10;

const s32 lbl_8048C1F8[8] = { 0x120, 0x121, 0x122, 0x123, 0x124, 0x125, 0x126, 0x127 };
const s32 lbl_8048C218[8] = { 0x244, 0x245, 0x246, 0x247, 0x248, 0x249, 0x24A, 0x24B };
const s32 lbl_8048C238[4][8] = {
    { 0, 4, 8, 12, 16, 20, 24, 28 },
    { 1, 5, 9, 14, 17, 21, 25, 29 },
    { 2, 6, 10, 13, 18, 22, 26, 30 },
    { 3, 7, 11, 15, 19, 23, 27, 31 },
};

/* Pane tags */
const u64 lbl_8048C2B8[8] = {
    'Pwarea01', 'Pwarea02', 'Pwarea03', 'Pwarea04', 'Pwarea05', 'Pwarea06', 'Pwarea07', 'Pwarea08',
};
const u64 lbl_8048C2F8[64] = {
    'Ppoint01', 'Ppoint02', 'Ppoint03', 'Ppoint04', 'Ppoint05', 'Ppoint06', 'Ppoint07', 'Ppoint08',
    'Ppoint09', 'Ppoint10', 'Ppoint11', 'Ppoint12', 'Ppoint13', 'Ppoint14', 'Ppoint15', 'Ppoint16',
    'Ppoint17', 'Ppoint18', 'Ppoint19', 'Ppoint20', 'Ppoint21', 'Ppoint22', 'Ppoint23', 'Ppoint24',
    'Ppoint25', 'Ppoint26', 'Ppoint27', 'Ppoint28', 'Ppoint29', 'Ppoint30', 'Ppoint31', 'Ppoint32',
    'Ppoint33', 'Ppoint34', 'Ppoint35', 'Ppoint36', 'Ppoint37', 'Ppoint38', 'Ppoint39', 'Ppoint40',
    'Ppoint41', 'Ppoint42', 'Ppoint43', 'Ppoint44', 'Ppoint45', 'Ppoint46', 'Ppoint47', 'Ppoint48',
    'Ppoint49', 'Ppoint50', 'Ppoint51', 'Ppoint52', 'Ppoint53', 'Ppoint54', 'Ppoint55', 'Ppoint56',
    'Ppoint57', 'Ppoint58', 'Ppoint59', 'Ppoint60', 'Ppoint61', 'Ppoint62', 'Ppoint63', 'Ppoint64',
};
const u64 lbl_8048C4F8[27] = {
    'Ndata11', 'Ndata12', 'Ndata13', 'Ndata14', 'Ndata15', 'Ndata16', 'Ndata17', 'Ndata18',
    'Ptink01', 'Ptink02', 'Ptink03', 'Ptink04', 'Ptink05', 'Ptink06', 'Ptink07', 'Ptink08',
    'Ttlv11', 'Ttlv12', 'Ptlvb11', 'Ptlvbk11', 'Ptlvb12', 'Ptlvbk12', 'Ptlvb13', 'Ptlvb14',
    'Ptlvb15', 'Ptlvbk13', 'Ptlvbk14',
};
const u64 lbl_8048C5D0[17] = {
    'Penback', 'Psky', 'Pclo04', 'Pclo03', 'Pclo02', 'Pmapca', 'Pmaptou', 'Pclo01', 'Penback1',
    'Plicu01', 'Plicu02', 'Plicu07', 'Plicu08', 'Plicu03', 'Plicu04', 'Plicu05', 'Plicu06',
};
const u64 lbl_8048C658[8][3] = {
    { 'Plv1b02', 'Plv1b01', 'Tlv01' },
    { 'Plv2b02', 'Plv2b01', 'Tlv02' },
    { 'Plv3b02', 'Plv3b01', 'Tlv03' },
    { 'Plv4b02', 'Plv4b01', 'Tlv04' },
    { 'Plv5b02', 'Plv5b01', 'Tlv05' },
    { 'Plv6b02', 'Plv6b01', 'Tlv06' },
    { 'Plv7b02', 'Plv7b01', 'Tlv07' },
    { 'Plv8b02', 'Plv8b01', 'Tlv08' },
};
const u64 lbl_8048C718[15] = {
    'Pbsk01', 'Pdot03', 'Pdot02', 'Pdot01', 'Pbsbb05', 'Pbsbb04', 'Pbsbb03', 'Pbsbb02',
    'Pbsbb01', 'Pbsb05', 'Pbsb04', 'Pbsb03', 'Pbsb02', 'Pbsb01', 'Pbs01',
};
const u64 lbl_8048C790[24] = {
    'Ppl01', 'Ppl02', 'Ppl03', 'Ppl04', 'Ppl05', 'Ppl06', 'Ppl07', 'Ppl08',
    'Ppl09', 'Ppl10', 'Ppl11', 'Ppl12', 'Ppl13', 'Ppl14', 'Ppl15', 'Ppl16',
    'Ppl17', 'Ppl18', 'Ppl19', 'Ppl20', 'Ppl21', 'Ppl22', 'Ppl23', 'Ppl24',
};

const f32 lbl_8048C850[7] = { 1034.0f, 1277.0f, 1277.0f, 1034.0f, 1216.0f, 1277.0f, 1034.0f };
const s16 lbl_8048C86C[8][2] = {
    { -138, -346 }, { 22, -103 }, { 303, 365 }, { 56, 0 }, { 29, -266 }, { 235, -137 }, { 10, -268 }, { -130, 0 },
};
const s32 lbl_8048C88C[8][3] = {
    { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 2, 3 },
};
const s32 lbl_8048C8EC[8] = { 2, 6, 10, 14, 18, 22, 26, 29 };

/* Directions that move the cursor forward / back, by row and position: first for three steps, then for two */
const u8 lbl_8048C90C[8][3] = {
    { 3, 3, 3 }, { 0, 1, 0 }, { 1, 1, 1 }, { 0, 0, 3 }, { 1, 1, 2 }, { 0, 1, 0 }, { 0, 0, 0 }, { 1, 1, 0 },
};
const u8 lbl_8048C924[8][3] = {
    { 1, 1, 1 }, { 2, 3, 2 }, { 3, 3, 3 }, { 2, 2, 1 }, { 3, 3, 0 }, { 2, 3, 2 }, { 2, 2, 2 }, { 3, 3, 2 },
};
const u8 lbl_8048C93C[8][2] = {
    { 3, 3 }, { 0, 0 }, { 1, 1 }, { 0, 3 }, { 1, 2 }, { 0, 1 }, { 0, 0 }, { 1, 0 },
};
const u8 lbl_8048C94C[8][2] = {
    { 1, 1 }, { 2, 2 }, { 3, 3 }, { 2, 1 }, { 3, 0 }, { 2, 3 }, { 2, 2 }, { 3, 2 },
};

extern void* lbl_8053AF80;

void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline int countRowFlags(UnkStruct_80405B10* self) {
    int count = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (self->unk_0x38C & (1 << (self->unk_0x340 * 4 + i))) {
            count++;
        }
    }
    return count;
}

static inline void resetChildren(UnkStruct_80405B10* self) {
    if (self->unk_0x65E == 1) {
        self->unk_0x120->unk_0x22 = 0;
        self->unk_0x120->unk_0x26 = 0;
        self->unk_0x124->unk_0x26 = 0;
        self->unk_0x65E = 0;
    }
}

void fn_80405B10(UnkStruct_80405B10* self, int direction) {
    int count = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (self->unk_0x38C & (1 << (self->unk_0x340 * 4 + i))) {
            count++;
        }
    }

    if (count == 1) {
        return;
    }

    if (self->unk_0x34C < count - 1 && direction == lbl_8048C93C[self->unk_0x340][self->unk_0x34C]) {
        self->unk_0x34C++;
        self->unk_0x348 = lbl_8048C88C[self->unk_0x340][self->unk_0x34C];
        resetChildren(self);
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }

    if (self->unk_0x34C > 0 && direction == lbl_8048C94C[self->unk_0x340][self->unk_0x34C - 1]) {
        self->unk_0x34C--;
        self->unk_0x348 = lbl_8048C88C[self->unk_0x340][self->unk_0x34C];
        resetChildren(self);
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }
}

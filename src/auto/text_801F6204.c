/* Functions from 0x801F6204 to 0x801F62AC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkTable {
    /* 0x0000 */ u8 unk_0x0000[0x3044];
    /* 0x3044 */ s32 columnCount;
    /* 0x3048 */ s32 rowCount;
    /* 0x304C */ u32* rowKeys;
    /* 0x3050 */ u8 unk_0x3050[4];
    /* 0x3054 */ u32* columnKeys;
    /* 0x3058 */ u32* values;
} UnkTable;

void fn_801F6204(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x305C) = arg1;
}

u32 fn_801F620C(UnkTable* self, u32 rowKey, u32 columnKey) {
    u32 value = 0;
    u32* columnKeys = self->columnKeys;
    int column;
    int row;

    for (column = 0; column < self->columnCount; column++) {
        if (columnKey == columnKeys[column]) {
            break;
        }
    }

    if (column < self->columnCount) {
        u32* rowKeys = self->rowKeys;

        for (row = 0; row < self->rowCount; row++) {
            if (rowKey == rowKeys[row]) {
                value = self->values[column + row * self->columnCount];
                break;
            }
        }

        if (row == self->rowCount) {
            value = self->values[column];
        }
    }

    return value;
}


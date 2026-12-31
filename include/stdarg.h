/* Variable arguments (Metrowerks PowerPC EABI). */
#ifndef STDARG_H
#define STDARG_H

typedef struct __va_list_struct {
    /* 0x00 */ char gpr;
    /* 0x01 */ char fpr;
    /* 0x02 */ char reserved[2];
    /* 0x04 */ char* input_arg_area;
    /* 0x08 */ char* reg_save_area;
} va_list[1];

#define va_start(ap, last) ((void)(last), __builtin_va_info(&(ap)))
#define va_end(ap) ((void)0)

#endif

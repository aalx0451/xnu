#ifndef _PEXPERT_ARM_PROTOS_H
#define _PEXPERT_ARM_PROTOS_H

#include <stdint.h>
#include <mach/boolean.h>

extern void cninit(void);
extern int sprintf(char *str, const char *format, ...);

int switch_to_serial_console(void);
void switch_to_old_console(int);
boolean_t console_is_serial(void);
int serial_init(void);
void serial_putc(char);
int serial_getc(void);

void cnputc(char);
int cngetc(void);

extern void pe_init_debug(void);

#endif /* _PEXPERT_ARM_PROTOS_H */

#ifndef _BSD_ARM_SETJMP_H
#define _BSD_ARM_SETJMP_H

#include <sys/cdefs.h>

#if defined(KERNEL)
    #define __need_struct_sigcontext
    #include <arm/_structs.h>
typedef struct sigcontext jmp_buf[1];
    #define _JBLEN ((sizeof(struct sigcontext)) / sizeof(int))
typedef int sigjmp_buf[_JBLEN + 1];
#else
    #define _JBLEN 28
typedef int jmp_buf[_JBLEN];
typedef int sigjmp_buf[_JBLEN + 1];
#endif

__BEGIN_DECLS
int setjmp(jmp_buf);
void longjmp(jmp_buf, int);
#ifndef _ANSI_SOURCE
int _setjmp(jmp_buf);
void _longjmp(jmp_buf, int);
int sigsetjmp(sigjmp_buf, int);
void siglongjmp(sigjmp_buf, int);
#endif
#if !defined(_ANSI_SOURCE) && (!defined(_POSIX_C_SOURCE) || defined(_DARWIN_C_SOURCE))
void longjmperror(void);
#endif
__END_DECLS

#endif /* !_BSD_ARM_SETJMP_H */

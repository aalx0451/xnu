#include <string.h>
#include <mach/mach_types.h>
#include <mach/machine.h>
#include <mach/thread_status.h>
#include <kern/debug.h>
#include <kern/thread.h>
#include <kdp/kdp_internal.h>
#include <kdp/kdp_callout.h>
#include <arm/cpuid.h>
#include <arm/proc_reg.h>
#include <arm/misc_protos.h>
#include <machine/machine_routines.h>

extern void halt_all_cpus(boolean_t reboot);
extern int cnmaygetc(void);

int machine_trace_thread(thread_t thread, char *tracepos, char *tracebound, int nframes,
                         boolean_t user_p);
int machine_trace_thread64(thread_t thread, char *tracepos, char *tracebound, int nframes,
                           boolean_t user_p);
unsigned machine_read64(addr64_t srcaddr, caddr_t dstaddr, uint32_t len);
void kdp_exception(unsigned char *pkt, int *len, unsigned short *remote_port,
                   unsigned int exception, unsigned int code, unsigned int subcode);
boolean_t kdp_exception_ack(unsigned char *pkt, int len);
void print_saved_state(void *state);
void kdp_call(void);
int kdp_getc(void);
boolean_t kdp_call_kdb(void);
void kdp_ml_enter_debugger(void);

void kdp_exception(__unused unsigned char *pkt, int *len, __unused unsigned short *remote_port,
                   __unused unsigned int exception, __unused unsigned int code,
                   __unused unsigned int subcode)
{
    if (len)
        *len = 0;
}

boolean_t kdp_exception_ack(__unused unsigned char *pkt, __unused int len)
{
    return FALSE;
}

kdp_error_t kdp_machine_read_regs(__unused unsigned int cpu, __unused unsigned int flavor,
                                  __unused char *data, int *size)
{
    if (size)
        *size = 0;
    return KDPERR_BADFLAVOR;
}

kdp_error_t kdp_machine_write_regs(__unused unsigned int cpu, __unused unsigned int flavor,
                                   __unused char *data, int *size)
{
    if (size)
        *size = 0;
    return KDPERR_BADFLAVOR;
}

void kdp_machine_hostinfo(kdp_hostinfo_t *hostinfo)
{
    bzero(hostinfo, sizeof(*hostinfo));
    hostinfo->cpus_mask = 1;
    hostinfo->cpu_type = cpuid_cputype();
    hostinfo->cpu_subtype = cpuid_cpusubtype();
}

void kdp_panic(const char *msg)
{
    printf("kdp panic: %s\n", msg ? msg : "");
    halt_all_cpus(FALSE);
}

void kdp_machine_reboot(void)
{
    halt_all_cpus(TRUE);
}

int kdp_intr_disbl(void)
{
    return (int)ml_set_interrupts_enabled(FALSE);
}

void kdp_intr_enbl(int s)
{
    (void)ml_set_interrupts_enabled((boolean_t)s);
}

int kdp_getc(void)
{
    return cnmaygetc();
}

void kdp_us_spin(int usec)
{
    delay(usec);
}

void print_saved_state(__unused void *state) {}

void kdp_sync_cache(void)
{
    arm_dsb();
    arm_isb();
}

void kdp_call(void) {}

boolean_t kdp_call_kdb(void)
{
    return FALSE;
}

void kdp_machine_get_breakinsn(uint8_t *bytes, uint32_t *size)
{
    static const uint32_t bkpt = 0xe7ffdefeU;
    bcopy(&bkpt, bytes, sizeof(bkpt));
    *size = sizeof(bkpt);
}

int machine_trace_thread(__unused thread_t thread, __unused char *tracepos,
                         __unused char *tracebound, __unused int nframes, __unused boolean_t user_p)
{
    return 0;
}

int machine_trace_thread64(__unused thread_t thread, __unused char *tracepos,
                           __unused char *tracebound, __unused int nframes,
                           __unused boolean_t user_p)
{
    return 0;
}

unsigned machine_read64(__unused addr64_t srcaddr, __unused caddr_t dstaddr, __unused uint32_t len)
{
    return 0;
}

void kdp_register_callout(__unused kdp_callout_fn_t fn, __unused void *arg) {}

void kdp_ml_enter_debugger(void) {}

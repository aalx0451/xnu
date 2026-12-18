#include <sys/types.h>
#include <sys/param.h>
#include <mach/machine.h>
#include <machine/exec.h>

void md_prepare_for_shutdown(int paniced, int howto, char *command);

int grade_binary(cpu_type_t exectype, __unused cpu_subtype_t execsubtype)
{
    if (exectype == CPU_TYPE_ARM)
        return 1;
    return 0;
}

void md_prepare_for_shutdown(__unused int paniced, __unused int howto, __unused char *command) {}

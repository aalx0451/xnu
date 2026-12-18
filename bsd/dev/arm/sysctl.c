#include <sys/param.h>
#include <sys/sysctl.h>

SYSCTL_NODE(_machdep, OID_AUTO, cpu, CTLFLAG_RW | CTLFLAG_LOCKED, 0, "CPU info");

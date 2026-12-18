export MakeInc_cmd=${SRCROOT}/makedefs/MakeInc.cmd
export MakeInc_def=${SRCROOT}/makedefs/MakeInc.def
export MakeInc_rule=${SRCROOT}/makedefs/MakeInc.rule
export MakeInc_dir=${SRCROOT}/makedefs/MakeInc.dir

include $(MakeInc_cmd)
include $(MakeInc_def)

EXPORT_ONLY_FILES = \
	asm.h \
	cpu_number.h \
	cpu_capabilities.h \
	cpu_data.h \
	cpuid.h \
	hw_lock_types.h \
	io_map_entries.h \
	lock.h \
	locks.h \
	machine_routines.h \
	machine_cpu.h \
	machine_cpuid.h \
	misc_protos.h \
	pal_routines.h \
	pal_hibernate.h \
	pmap.h \
	proc_reg.h \
	rtclock_protos.h \
	setjmp.h \
	simple_lock.h \
	thread.h \
	trap.h

INSTALL_MD_DIR         = arm
INSTALL_MD_LIST        =
INSTALL_MD_LCL_LIST    = cpu_capabilities.h
INSTALL_KF_MD_LIST     = asm.h cpuid.h locks.h machine_routines.h proc_reg.h
INSTALL_KF_MD_LCL_LIST = $(filter-out cpu_data.h, $(EXPORT_ONLY_FILES))
EXPORT_MD_LIST         = ${EXPORT_ONLY_FILES}
EXPORT_MD_DIR          = arm

include $(MakeInc_rule)
include $(MakeInc_dir)

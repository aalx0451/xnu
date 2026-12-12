ifeq ($(VERBOSE),YES)
  _v       :=
  _vstdout :=
else
  _v       := @
  _vstdout := > /dev/null
endif

# Environment
export XCRUN            ?=
export SDKROOT          ?= /
export HOST_SDKROOT     ?= /
export SDKROOT_RESOLVED ?= /
export PLATFORM         ?= MacOSX

ifeq ($(origin CC),default)
  export CC := clang
endif
ifeq ($(origin CXX),default)
  export CXX := clang++
endif
export MIG      ?= mig
export MIGCC    := $(CC)
export STRIP    ?= strip
export LIPO     ?= lipo
export LIBTOOL  ?= libtool
export NM       ?= nm
export UNIFDEF  ?= unifdef
export DSYMUTIL ?= dsymutil
export NMEDIT   ?= nmedit

export HOST_CC       ?= clang
export HOST_FLEX     ?= flex
export HOST_BISON    ?= bison
export HOST_CODESIGN := true

# DTrace
export NO_DTRACE_PLEASE ?= 1

ifeq ($(NO_DTRACE_PLEASE),1)
  export DTRACE     := true
  export CTFCONVERT := true
  export CTFMERGE   := true
  export CTFSCRUB   := true
  export CTFINSERT  := true
else
  export DTRACE     ?= dtrace
  export CTFCONVERT ?= ctfconvert
  export CTFMERGE   ?= ctfmerge
  export CTFSCRUB   ?= ctfdump -r
  export CTFINSERT  ?= ctf_insert
endif

# Internal build tools
SEG_HACK               := $(OBJROOT)/SETUP/setsegname/setsegname
KEXT_CREATE_SYMBOL_SET := $(OBJROOT)/SETUP/kextsymboltool/kextsymboltool
DECOMMENT              := $(OBJROOT)/SETUP/decomment/decomment
NEWVERS                := $(SRCROOT)/config/newvers.pl
MD                     := $(OBJROOT)/SETUP/md/md

# Standard tools
RM       := /bin/rm -f
CP       := /bin/cp
MV       := /bin/mv
LN       := /bin/ln -fs
CAT      := /bin/cat
MKDIR    := /bin/mkdir -p
FIND     := find
XARGS    := xargs
INSTALL  := install
TAR      := tar
BASENAME := basename
TR       := tr

# vim: set ft=make:

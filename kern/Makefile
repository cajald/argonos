#
# makefile -- build system
#

CC= clang
LD= ld.lld

ARCH?= amd64
ARCH_TARG=

# LLVM triplet
.if "${ARCH}" == "amd64"
ARCH_TARG= x86_64-unknown-elf
.else
.error Can't find architecture. Supported: amd64
.endif

ARCH_OFILES= ${ARCH}/entry.o ${ARCH}/util.o
CFILES= main.c
SRC_OFILES= ${CFILES:.c=.o}
CFLAG_STD= -std=${STD} -
CPPFLAGS= -DARCH_${ARCH}
CFLAGS= -Wall --target=${ARCH_TARG} -std=c17
OFILES=${ARCH_OFILES} ${SRC_OFILES}
LDSCRIPT=${ARCH}/linker.lds
LDFLAGS= -T ${LDSCRIPT}
TARG=kernel.elf
VERSION=0.1.0-alpha

RELEASE?= 0
.if "${RELEASE}" == "1"
CPPFLAGS+= -DRELEASE
CFLAGS+= -O2
.else
CPPFLAGS+= -DDEBUG
CFLAGS+= -g -O0 -pedantic -Wextra
.endif
QUIET?= 1
Q= @
.if "${Q}" == "1"
Q=
.endif

#-----------------------------------------------------------------------------#

.SUFFIXES: .c .o
.PHONY: all distclean clean info

all: ${TARG}

distclean:
	rm -f ${OFILES}

clean: distclean
	rm -f ${TARG}

.c.o:
	@echo " CC ${.IMPSRC} -> ${.TARGET}"
	${Q}${CC} ${CFLAGS} ${CPPFLAGS} -c ${.IMPSRC} -o ${.TARGET}

${TARG}: ${SRC_OFILES}
	${Q}${MAKE} -C ${ARCH}
	@echo " LD ${.TARGET}"
	${Q}${LD} ${OFILES} -o ${TARG} ${LDFLAGS}


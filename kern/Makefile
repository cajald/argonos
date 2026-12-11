#
# Makefile -- kernel build system
#

CC=		clang
LD=		ld.lld

ARCH?=		amd64

# LLVM target triplet
.if "${ARCH}" == "amd64"
ARCH_TARG=	x86_64-unknown-elf
.elif "${ARCH}" == "arm64"
ARCH_TARG=	aarch64-unknown-elf
.else
.error Unsupported architecture: ${ARCH}
.endif

# Directories
BUILD=		build
ARCHDIR=	arch/${ARCH}

# Sources and objects
CFILES=		core/main.c core/drv.c

SRC_OFILES=	${CFILES:@src@${BUILD}/${src:R}.o@}

ARCH_OFILES=	${ARCHDIR}/entry.o ${ARCHDIR}/util.o
OFILES=		${ARCH_OFILES} ${SRC_OFILES}

# Compiler flags
CPPFLAGS=	-DARCH_${ARCH} -Iinclude
CFLAGS=		-Wall --target=${ARCH_TARG} -std=c17

# Linker
LDSCRIPT=	${ARCHDIR}/linker.lds
LDFLAGS=	-T ${LDSCRIPT}

TARG=		kernel.elf
VERSION=	0.1.0-alpha

# Build config
RELEASE?=	0

.if "${RELEASE}" == "1"
CPPFLAGS+=	-DRELEASE
CFLAGS+=	-O2
.else
CPPFLAGS+=	-DDEBUG
CFLAGS+=	-g -O0 -pedantic -Wextra
.endif

# verbosity control (QUIET=0 for verbose output)
QUIET?=		1
.if "${QUIET}" == "1"
Q=		@
.else
Q=
.endif

.SUFFIXES: .c .o

.PHONY: all clean distclean info arch-build

all: ${TARG}

# make sure build directory exists
${BUILD}:
	${Q}mkdir -p ${.TARGET}

.for src in ${CFILES}
obj= ${BUILD}/${src:R}.o

${obj}: ${src} ${BUILD}
	@mkdir -p ${.TARGET:H}
	@echo " CC ${src} -> ${.TARGET}"
	${Q}${CC} ${CFLAGS} ${CPPFLAGS} -c ${src} -o ${.TARGET}
.endfor

arch-build:
	${Q}${MAKE} -C ${ARCHDIR}

${TARG}: arch-build ${OFILES}
	${Q}${MAKE} -C ${ARCHDIR}
	@echo " LD ${.TARGET}"
	${Q}${LD} ${OFILES} -o ${.TARGET} ${LDFLAGS}

clean:
	${Q}rm -f ${TARG}

distclean: clean
	${Q}rm -f ${SRC_OFILES}
	${Q}${MAKE} -C ${ARCHDIR} clean

info:
	@echo "Architecture: ${ARCH}"
	@echo "Target:       ${ARCH_TARG}"
	@echo "Objects:      ${OFILES}"
	@echo "Output:       ${TARG}"


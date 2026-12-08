#
# argon.mk -- build tools
#

# Directory targets
.for DIR in ${DIRS}
.PHONY: ${DIR}
${DIR}:
	${MAKE} -C ${DIR}
.endfor

.for DTARG in ${DTARGS}
.PHONY: ${DTARG}
${DTARG}:
.for DIR in ${DIRS}
	${MAKE} -C ${DIR} ${DTARG}
.endfor
.endfor

.PHONY: all
all: ${DIRS} ${TARGS}

# Suffixes
.SUFFIXES:
.SUFFIXES: .c .asm .o

# Build configuration
.if !empty(RELEASE)
DBG_CPPFLAGS+= -DNDEBUG -D_RELEASE_
DBG_CFLAGS+= -O2
.else
DBG_CPPFLAGS+= -D_DEBUG_
DBG_CFLAGS+= -O0
.endif

.if !empty(OVER_CC)
CC= ${OVER_CC}
.elif empty(CC)
CC= cparser
.endif

.if !empty(OVER_CFLAGS)
CFLAGS= ${OVER_CFLAGS}
.elif empty(CFLAGS)
CFLAGS= -std=c99 ${DBG_CFLAGS}
.else
CFLAGS+= ${DBG_CFLAGS}
.endif

.if !empty(OVER_CPPFLAGS)
CPPFLAGS= ${OVER_CPPFLAGS} ${DBG_CPPFLAGS}
.else
CPPFLAGS+= ${DBG_CPPFLAGS}
.endif

.if !empty(OVER_LDFLAGS)
LDFLAGS= ${OVER_LDFLAGS}
.endif

.if !empty(OVER_AS)
AS= ${OVER_AS}
.elif empty(AS)
AS= fasm
.endif

.if !empty(OVER_ASFLAGS)
ASFLAGS= ${OVER_ASFLAGS}
.endif

.if !empty(CFILES)
OFILES+= ${CFILES:.c=.o}
.endif

.if !empty(ASMFILES)
OFILES+= ${ASMFILES:.asm=.o}
.endif

.c.o:
	${CC} ${CPPFLAGS} ${CFLAGS} -c -o ${.TARGET} ${.IMPSRC}

.asm.o:
	${AS} ${ASFLAGS} -o ${.TARGET} ${.IMPSRC}

.if !empty(OVER_LD)
LD= ${OVER_LD}
.elif empty(LD)
LD= ${CC}
.endif

.if !empty(OVER_LIBS)
LIBS= ${OVER_LIBS}
.endif

.if !empty(TARGS)
.for TARG in ${TARGS}
${TARG}: ${OFILES}
	${LD} ${LDFLAGS} -o ${.TARGET} ${.ALLSRC} ${LIBS}
.endfor
.endif

.o:
	${LD} ${LDFLAGS} -o ${.TARGET} ${.ALLSRC} ${LIBS}

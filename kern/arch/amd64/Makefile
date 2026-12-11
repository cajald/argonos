
#
# Makefile -- amd64 architecture
#

FASM= fasm

ASMS= entry.asm util.asm
OFILES= ${ASMS:S/.asm$/.o/}

.PHONY: all clean

all: ${OFILES}

.SUFFIXES: .asm .o

.asm.o:
	${FASM} ${.IMPSRC:Q} ${.TARGET:Q}

clean:
	rm -f ${OFILES:Q}

;
; util.asm -- utilities
;

	FORMAT ELF64
	USE64

	PUBLIC sleep
	PUBLIC hang
	PUBLIC reboot

	SECTION '.text' EXECUTABLE

sleep:
        HLT

hang:
        CLI
        HLT
        JMP hang

reboot:
        ; just triple fault
        CLI
        LIDT [bad_idtr]
        INT 0

	SECTION '.data' WRITEABLE

bad_idtr:
        DW 0
        DD 0


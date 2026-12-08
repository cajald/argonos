;
; entry.asm -- entry
;

    FORMAT ELF64
    USE64

PUBLIC _start
EXTRN kmain

SECTION '.text' EXECUTABLE

printvga:
    ; RDI = VGA text buffer
    ; RSI = string pointer
    MOV RDI, 0B8000H
    MOV AH, 0FH             ; White on black

.loop:
    LODSB                   ; Read character from [RSI]
    TEST AL, AL
    JZ .done

    MOV [RDI], AX           ; Write character + attribute
    ADD RDI, 2              ; Next VGA text cell

    ; Send character through COM1
    MOV BL, AL

.waitsp:
    MOV DX, 03FDH            ; COM1 Line Status Register
    IN AL, DX
    TEST AL, 20H             ; Transmitter holding register empty?
    JZ .waitsp

    MOV DX, 03F8H            ; COM1 Transmit Holding Register
    MOV AL, BL
    OUT DX, AL

    JMP .loop

.done:
    RET


_start:
    CLI
    CLD

    LEA RSI, [msg]
    CALL printvga

.hng:
    HLT
    JMP .hng


SECTION '.data' WRITEABLE

msg:
    DB "Kernel has returned! Something's wrong.", 10H, 0

.global
.main
.data
BIT 32
A:
    dw  VBUS, D-, D+, GND, SSRX-, SSRX+, GND_DRAIN, SSTX-, SSTX+
    ; Each element is a string constant or numeric code for the pin
    ; Example: using numeric codes for pins
    dd 1, 2, 3, 4, 5, 6, 7, 8, 9

.CODE
main PROC
    ; Example: Load the first pin code into EAX
    mov eax, A
    ; Now EAX contains the value of the first element of A
    ; You can use A as a base address for the array
    mov ebx, [A]   ; Load first element into EBX
    ; ... rest of your code ...
    ret
A: jmp #ifdef __powerpc__
main ENDP
END

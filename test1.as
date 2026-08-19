mcro    GEN_MAC
	la val1
	jmp next
mcroend
mcro    GEN_MAC1
	la val1
	jmp next
mcroend
MAIN: .asciz "cheshoki"
MAIN53: .db 43 , 5, 7, 30
 .db 43 , 5, 7, 30
 .dh 43 , 5, 7, 30
.extern WWE ;dsfsdf
ABB3c: .extern WWE ;sdfsdf
.extern val1
GEN_MAC1
code1: add $5, $3, $8
next: bne $14, $0, code1
code21: subi $4, 2, $7
EXIT: hlt
.entry code1 ;gjhk
;.extern code1
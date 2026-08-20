.entry	NEXT
.extern wNumber
STR:	.asciz "aBcd"
MAIN:	add	$3,$5,$9
mcro 	GEN_MAC
		la vall
		jmp NEXT
mcroend
LOOP:	ori	$9,-5,$2
GEN_MAC
NEXT:	move $20,$4
LIST:	.db 6,-9
		bgt $4,$2,END
		la K
		sw $0,4,$10
		bne $31,$9,LOOP
		call vall
		jmp $4
		la wNumber
.extern	vall
		.dh 27056
K:		.dw 31,-12
END:	hlt



.entry	K


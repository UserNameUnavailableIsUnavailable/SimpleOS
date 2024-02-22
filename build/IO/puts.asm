extern VTextPutString
[bits 32]
push dword hello
call VTextPutString
jmp $
hello:
	db "hello!", 0x0d, 0x0a, 0x00

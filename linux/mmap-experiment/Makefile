EXE=00-allocate 01-read 02-write 03-ipc 04-exec 04-hello 04-hello-no-elf

.PHONY: all
all: $(EXE)

%: %.c
	gcc -Wall -g -o $@ $<

# ----

hello: 04-hello.o
	ld -o 04-hello 04-hello.o

04-hello.o:
	 nasm -f elf64 -o 04-hello.o 04-hello.asm

# ----

hello-no-elf: 04-hello-no-elf.asm
	nasm -o 04-hello-no-elf 04-hello-no-elf.asm
	chmod +x 04-hello-no-elf

# ----


.PHONY: clean
clean:
	rm -rf $(EXE) 04-hello.o 04-hello-no-elf.o

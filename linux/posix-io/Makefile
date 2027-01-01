EXE=cat search-grid

.PHONY: all
all: $(EXE)

%: %.c
	gcc -Wall -Wextra -g -o $@ $<

.PHONY: clean
clean:
	rm -rf $(EXE)

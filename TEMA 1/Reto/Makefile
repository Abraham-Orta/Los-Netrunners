# Makefile - Reto Evaluado Tema 1 (Lenguajes y Compiladores)
# Grupo: Los Netrunners

CC = gcc
CFLAGS_VULN = -O0 -fno-stack-protector -Wall
CFLAGS_SAFE = -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wall -Wextra

ifeq ($(OS),Windows_NT)
	EXT = .exe
	LDFLAGS_SAFE = -lssp
	ifneq (,$(findstring cmd,$(SHELL)))
		RM_CMD = del /Q
	else
		RM_CMD = rm -f
	endif
else
	EXT =
	LDFLAGS_SAFE =
	RM_CMD = rm -f
endif

VULN_BIN = firmware_vulnerable$(EXT)
SAFE_BIN = firmware_corregido$(EXT)

all: $(VULN_BIN) $(SAFE_BIN)

$(VULN_BIN): firmware_vulnerable.c
	$(CC) $(CFLAGS_VULN) $< -o $@

$(SAFE_BIN): firmware_corregido.c
	$(CC) $(CFLAGS_SAFE) $< -o $@ $(LDFLAGS_SAFE)

clean:
	$(RM_CMD) $(VULN_BIN) $(SAFE_BIN)

.PHONY: all clean

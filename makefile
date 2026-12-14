# Лабораторные № 4 (части 1–2) и № 5 (GNU make)
# Часть 1 — чистый ассемблер (вариант 6, модификатор C).
# Часть 2 — C + ассемблерный модуль (вариант 6, N = 6).
# Целевая система — Linux x86-64.

APP_NAME ?= lab5

# Номер в списке группы = номер варианта.
N ?= 6

# IMPL=asm|ref, DATA=rand|file|stdin
IMPL ?= asm
DATA ?= rand

CC      := gcc
OBJDUMP ?= objdump

SRC_DIR  := src
TEST_DIR := tests
BIN_DIR  := bin

CONFIG   := $(IMPL)-$(DATA)-n$(N)
OBJ_DIR  := build/$(CONFIG)

ifeq ($(CONFIG),asm-rand-n6)
APP      := $(BIN_DIR)/$(APP_NAME)
TEST_APP := $(BIN_DIR)/$(APP_NAME)-test
else
APP      := $(BIN_DIR)/$(APP_NAME)-$(CONFIG)
TEST_APP := $(BIN_DIR)/$(APP_NAME)-test-$(CONFIG)
endif

ifeq ($(IMPL),asm)
IMPL_ID := 0
else ifeq ($(IMPL),ref)
IMPL_ID := 1
else
$(error IMPL должно быть asm или ref)
endif

ifeq ($(DATA),rand)
DATA_ID := 0
else ifeq ($(DATA),file)
DATA_ID := 1
else ifeq ($(DATA),stdin)
DATA_ID := 2
else
$(error DATA должно быть rand, file или stdin)
endif

CPPFLAGS += -I$(SRC_DIR) -DLAB_N=$(N) \
            -DLAB_IMPL_DEFAULT=$(IMPL_ID) \
            -DLAB_DATA_DEFAULT=$(DATA_ID)
CFLAGS   ?= -O2 -g -std=c11 -Wall -Wextra
CFLAGS   += -fPIE
ASFLAGS  ?=
LDFLAGS  += -pie
LDLIBS   ?=

LIB_OBJS  := $(OBJ_DIR)/lab5.o $(OBJ_DIR)/part2_asm.o
APP_OBJS  := $(OBJ_DIR)/main.o $(LIB_OBJS)
TEST_OBJS := $(OBJ_DIR)/test_lab5.o $(LIB_OBJS)

# Часть 1 — отдельная программа на чистом ассемблере.
P1_OBJ_DIR      := build/part1
P1_SELF_OBJ_DIR := build/part1-selfcheck
P1_OBJ          := $(P1_OBJ_DIR)/part1.o
P1_SELF_OBJ     := $(P1_SELF_OBJ_DIR)/part1.o
P1_BIN          := $(BIN_DIR)/part1
P1_SELF_BIN     := $(BIN_DIR)/part1-selfcheck

.PHONY: all part1 part2 part1-selfcheck test check run listing clean help

all: $(APP) $(P1_BIN)
part1: $(P1_BIN)
part2: $(APP)
part1-selfcheck: $(P1_SELF_BIN)

$(APP): $(APP_OBJS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(TEST_APP): $(TEST_OBJS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(P1_BIN): $(P1_OBJ) | $(BIN_DIR)
	$(CC) -nostdlib -static -no-pie -Wl,-e,_start $< -o $@

$(P1_SELF_BIN): $(P1_SELF_OBJ) | $(BIN_DIR)
	$(CC) -nostdlib -static -no-pie -Wl,-e,_start $< -o $@

$(P1_OBJ): $(SRC_DIR)/part1.S | $(P1_OBJ_DIR)
	$(CC) $(CPPFLAGS) $(ASFLAGS) -c $< -o $@

$(P1_SELF_OBJ): $(SRC_DIR)/part1.S | $(P1_SELF_OBJ_DIR)
	$(CC) $(CPPFLAGS) $(ASFLAGS) -DSELFCHECK -c $< -o $@

# .S компилируется через cpp и GNU as (AT&T); другого ассемблера нет.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.S | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(ASFLAGS) -c $< -o $@

$(OBJ_DIR) $(BIN_DIR) $(P1_OBJ_DIR) $(P1_SELF_OBJ_DIR):
	@mkdir -p $@

test: $(TEST_APP) $(P1_SELF_BIN)
	@echo == unit tests ==
	@./$(TEST_APP)
	@echo == part1 selfcheck ==
	@./$(P1_SELF_BIN)

check: test $(APP) $(P1_BIN)
	@echo == part1 ==
	@./$(P1_BIN)
	@echo == command line ==
ifeq ($(DATA),rand)
	@./$(APP) -r 0 -c 0 -s 1
	@./$(APP) -r 1 -c 1 -s 2
	@./$(APP) -r 3 -c 4 -s 3
endif
	@./$(APP) -f $(TEST_DIR)/input.txt
	@echo == ok ==

run: $(APP)
	@./$(APP) $(ARGS)

listing: $(OBJ_DIR)/lab5.o $(OBJ_DIR)/part2_asm.o $(P1_OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) -S $(SRC_DIR)/lab5.c -o $(OBJ_DIR)/lab5.s
	$(OBJDUMP) -d -Mintel $(OBJ_DIR)/lab5.o       > $(OBJ_DIR)/lab5.lst
	$(OBJDUMP) -d -Mintel $(OBJ_DIR)/part2_asm.o  > $(OBJ_DIR)/part2_asm.lst
	$(OBJDUMP) -d -Mintel $(P1_OBJ)               > $(P1_OBJ_DIR)/part1.lst
	@echo листинги: $(OBJ_DIR)/lab5.s, $(OBJ_DIR)/lab5.lst, $(OBJ_DIR)/part2_asm.lst, $(P1_OBJ_DIR)/part1.lst

clean:
	rm -rf build bin

help:
	@echo "Цели: all, part1, part2, part1-selfcheck, test, check, run, listing, clean"
	@echo "Переменные: N=$(N) IMPL=$(IMPL) DATA=$(DATA)"
	@echo "  make                 : bin/part1 и $(APP)"
	@echo "  make part1           : bin/part1"
	@echo "  make part2           : $(APP) (C + ассемблер)"
	@echo "  make part1-selfcheck : bin/part1-selfcheck"
	@echo "  make run ARGS=-r 3 -c 4 -s 1"

-include $(wildcard $(OBJ_DIR)/*.d)

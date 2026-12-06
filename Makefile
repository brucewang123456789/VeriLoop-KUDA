# Offline host build; the preserved board Makefiles use the upstream EwokOS SDK.
.DEFAULT_GOAL := all
CC ?= cc
AR ?= ar
CFLAGS ?= -O2 -g
LDLIBS ?= -lm
BUILD ?= build
CORE := projects/kuda/libs/kuda
CPPFLAGS += -I$(CORE)/include -I$(CORE)/src -I$(CORE)/ops
CORE_SRC := $(wildcard $(CORE)/src/*.c)
CORE_OBJ := $(patsubst $(CORE)/src/%.c,$(BUILD)/core/%.o,$(CORE_SRC))
OP_OBJ := $(BUILD)/ops/vec_add.o
LIB := $(BUILD)/libkuda.a
SMOKE := $(BUILD)/cpu_smoke
.PHONY: all test clean
all: $(LIB)
test: $(SMOKE)
	$(SMOKE)
$(LIB): $(CORE_OBJ)
	$(AR) rcs $@ $^
$(SMOKE): tests/cpu_smoke.c $(OP_OBJ) $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@
$(BUILD)/core/%.o: $(CORE)/src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -std=gnu11 -c $< -o $@
$(BUILD)/ops/%.o: $(CORE)/ops/%.cu
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -std=gnu11 -DKUDA_SIM -x c -c $< -o $@
clean:
	rm -f $(CORE_OBJ) $(OP_OBJ) $(CORE_OBJ:.o=.d) $(OP_OBJ:.o=.d) $(LIB) $(SMOKE)
-include $(CORE_OBJ:.o=.d) $(OP_OBJ:.o=.d)

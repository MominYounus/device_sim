CC      := gcc
TARGET  := ed_net_sim
SRC     := main.c device.c hash.c tree.c graph.c error_handling.c
HDR     := device.h hash.h tree.h graph.h error_handling.h
RUN_ARGS ?=

# ---- Compiler flags ----
STD     := -std=c89
WARN    := -Wall -Wextra -Wpedantic -Werror \
           -Wshadow -Wstrict-prototypes -Wmissing-prototypes \
           -Wold-style-definition -Wdeclaration-after-statement \
           -Wcast-qual -Wformat=2 -Wundef -Wredundant-decls
CFLAGS  := $(STD) $(WARN)
STRICT_FLAGS := -Wconversion -Wsign-conversion
SANFLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer \
            -fno-sanitize-recover=all

# ---- Build mode (overridden by sub-makes) ----
BUILD       ?= build/debug
MODE_CFLAGS ?= -g -O0
LDFLAGS     ?=

BIN     := $(BUILD)/$(TARGET)
OBJ     := $(addprefix $(BUILD)/,$(SRC:.c=.o))
DEP     := $(OBJ:.o=.d)
OBJ_LIB := $(filter-out $(BUILD)/main.o,$(OBJ))
TEST_SRC := $(wildcard tests/*.txt)
COV_DIR := build/coverage

.PHONY: all release asan strict run run-asan valgrind cppcheck tidy \
        format check-format test coverage check clean help

all: $(BIN)
	@echo '==============================='
	@echo '  	BUILD COMPLETED'
	@echo '==============================='

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) $(MODE_CFLAGS) $(LDFLAGS) -o $@ $(OBJ)

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) $(MODE_CFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	@mkdir -p $@

-include $(DEP)

# ---- Build variants ----
release:
	$(MAKE) BUILD=build/release MODE_CFLAGS='-O2 -DNDEBUG' all

asan:
	$(MAKE) BUILD=build/asan MODE_CFLAGS='-g -O1 $(SANFLAGS)' LDFLAGS='$(SANFLAGS)' all

strict:
	$(MAKE) BUILD=build/strict MODE_CFLAGS='-g -O2 $(STRICT_FLAGS)' all

# ---- Running ----
run: all
	./$(BIN) $(RUN_ARGS)

run-asan: asan
	./build/asan/$(TARGET) $(RUN_ARGS)

valgrind: all
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
		--num-callers=30 --error-exitcode=1 ./$(BIN) $(RUN_ARGS)

# ---- Static analysis ----
cppcheck:
	cppcheck --enable=warning,style,performance,portability,unusedFunction \
		--inconclusive --std=c89 --suppress=missingIncludeSystem \
		--error-exitcode=1 --quiet $(SRC) $(HDR)

tidy:
	clang-tidy --quiet $(SRC) -- $(CFLAGS)

# ---- Formatting ----
format:
	clang-format -i $(SRC) $(HDR)

check-format:
	clang-format --dry-run --Werror $(SRC) $(HDR)

# ---- Tests ----
# test: $(OBJ)
# 	@if [ -z "$(TEST_SRC)" ]; then \
# 		echo 'No tests found in tests/'; \
# 	else \
# 		$(CC) $(CFLAGS) $(MODE_CFLAGS) -I. -o $(BUILD)/tests $(TEST_SRC) $(OBJ_LIB) $(LDFLAGS) && \
# 		./$(BUILD)/tests; \
# 	fi
test: $(BIN)
	@for f in tests/graph_test.txt; do ./$(BIN) < $$f; done
# ---- Coverage ----
coverage:
	@rm -rf $(COV_DIR)
	$(MAKE) BUILD=$(COV_DIR) MODE_CFLAGS='-g -O0 --coverage' LDFLAGS='--coverage' all
	./$(COV_DIR)/$(TARGET) $(RUN_ARGS)
	lcov --capture --directory $(COV_DIR) --output-file $(COV_DIR)/coverage.info --quiet
	genhtml $(COV_DIR)/coverage.info --output-directory $(COV_DIR)/html --quiet
	@echo 'Coverage report: $(COV_DIR)/html/index.html'

# ---- Everything ----
check: check-format cppcheck tidy test asan valgrind
	@echo 'All checks passed.'

clean:
	rm -rf build

help:
	@echo 'Targets: all release asan strict run run-asan valgrind cppcheck tidy'
	@echo '         format check-format test coverage check clean'

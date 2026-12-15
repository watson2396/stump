CC       = clang
CFLAGS   = -g -std=c23 -Wall -Wextra -MMD -MP
TARGET   = build/stump
SRC_DIR  = src
BUILD_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
DEPS = $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

# Pull in the generated header dependencies (silently skipped on first build)
-include $(DEPS)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

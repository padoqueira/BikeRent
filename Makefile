CC := cc
CFLAGS := -Wall -Wextra -std=c11

BUILD_DIR := compiled
TARGET := $(BUILD_DIR)/main
SRCS := main.c bike.c input.c menus.c terminal.c rental.c
OBJS := $(addprefix $(BUILD_DIR)/,$(SRCS:.c=.o))
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

-include $(DEPS)

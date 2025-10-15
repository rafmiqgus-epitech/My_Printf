CC = epiclang
FLAGS = -I./include -L./lib -lmy

SRCS := $(wildcard *.c)
OBJS_DIR := obj
OBJS := $(SRCS:%.c=$(OBJS_DIR)/%.o)

TEST_DIR := tests
LIB := libmy.a
LIB_DIR := lib
LIB_SUB_DIR := $(LIB_DIR)/my

all: $(LIB_DIR)/$(LIB) $(OBJS)
	$(CC) $(OBJS) $(FLAGS)

$(LIB_DIR)/$(LIB):
	$(MAKE) -C $(LIB_SUB_DIR)

$(OBJS_DIR)/%.o: %.c
	@mkdir -p $(OBJS_DIR)
	$(CC) -g3 -c $< -o $@

tests_run: $(OBJS) $(LIB_DIR)/$(LIB)
	$(CC) $(OBJS) $(TEST_DIR)/*.c $(FLAGS) -lcriterion --coverage -o unit_tests
	./unit_tests; rc=$$?; gcovr -r . --gcov-executable "llvm-cov gcov"; rm -f unit_tests*; exit $$rc

clean:
	rm -rf $(OBJS_DIR)

re: clean all

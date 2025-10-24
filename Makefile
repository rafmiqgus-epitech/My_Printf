CC = epiclang
CFLAGS = -I./include -L./lib -lmy

SRCS_DIR := src
SRCS := $(SRCS_DIR)/my_printf.c \
		$(SRCS_DIR)/length/length_handlers.c \
		$(SRCS_DIR)/length/default_length_handler.c \
		$(SRCS_DIR)/length/hh_length_handler.c \
		$(SRCS_DIR)/length/h_length_handler.c \
		$(SRCS_DIR)/length/j_length_handler.c \
		$(SRCS_DIR)/length/l_length_handler.c \
		$(SRCS_DIR)/length/ll_length_handler.c \
		$(SRCS_DIR)/length/l_maj_length_handler.c \
		$(SRCS_DIR)/length/z_length_handler.c \
		$(SRCS_DIR)/parsers/fill_buffer.c \
		$(SRCS_DIR)/parsers/flags_parser.c \
		$(SRCS_DIR)/parsers/get_output_size.c \
		$(SRCS_DIR)/parsers/get_spec_content.c \
		$(SRCS_DIR)/parsers/get_spec_size.c \
		$(SRCS_DIR)/parsers/length_parser.c \
		$(SRCS_DIR)/parsers/precision_parser.c \
		$(SRCS_DIR)/parsers/specifier_parser.c \
		$(SRCS_DIR)/parsers/spec_parser.c \
		$(SRCS_DIR)/parsers/stubs_for_tests.c \
		$(SRCS_DIR)/parsers/width_parser.c \
		$(SRCS_DIR)/precision/precision_utils.c \
		$(SRCS_DIR)/specifiers/get_specifier_content.c

TEST_DIR := tests
TESTS := $(TEST_DIR)/quick_length_dispatch_test.c \
		$(TEST_DIR)/test_spec_parser.c \
		$(TEST_DIR)/full_functionality_tests/test_basic_conversions.c \
		$(TEST_DIR)/full_functionality_tests/test_combinations.c \
		$(TEST_DIR)/full_functionality_tests/test_edge_cases.c \
		$(TEST_DIR)/full_functionality_tests/test_flags.c \
		$(TEST_DIR)/full_functionality_tests/test_length_modifiers.c \
		$(TEST_DIR)/full_functionality_tests/test_precision.c \
		$(TEST_DIR)/full_functionality_tests/test_special_formats.c \
		$(TEST_DIR)/full_functionality_tests/test_width.c

HEADER_DIR := include
HEADER_SRCS := $(HEADER_DIR)/my_printf.h \

LIB := libmy.a
LIB_DIR := lib/my
MY_PRINTF_LIB_DIR := $(LIB_DIR)/my_printf

TARGET_MY_PRINTF_SRCS := $(SRCS:$(SRCS_DIR)/%=$(MY_PRINTF_LIB_DIR)/%)
TARGET_HEADER_SRCS := $(HEADER_SRCS:$(HEADER_DIR)/%=$(MY_PRINTF_LIB_DIR)/%)

all: $(TARGET_MY_PRINTF_SRCS) $(TARGET_HEADER_SRCS)
	$(MAKE) -C $(LIB_DIR)
	@cp $(LIB_DIR)/libmy.a .

# Copy sources to MY_PRINTF_LIB_DIR if they changed
$(MY_PRINTF_LIB_DIR)/%.c: $(SRCS_DIR)/%.c
	@mkdir -p $(dir $@)
	cp -r $< $@

# Copy headers to MY_PRINTF_LIB_DIR if they changed
$(MY_PRINTF_LIB_DIR)/%.h: $(HEADER_DIR)/%.h
	@mkdir -p $(dir $@)
	cp $< $@

$(OBJS_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) -g3 -c $< -o $@

tests_run: all
	clang $(TESTS) $(CFLAGS) -lcriterion --coverage -o unit_tests
	# ./unit_tests; rc=$$?; gcovr -r . --gcov-executable "llvm-cov gcov"; rm -f unit_tests*; exit $$rc

clean:
	rm -rf $(MY_PRINTF_LIB_DIR)
	rm -f $(TARGET_HEADER_SRCS)
	$(MAKE) -C $(LIB_DIR) clean
	rm -f libmy.a

re: clean all

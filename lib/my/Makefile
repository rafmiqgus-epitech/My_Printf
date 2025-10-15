NAME = libmy.a
CC = epiclang
CFLAGS =

SRC_DIR = .
OBJ_DIR = obj
HEADERS_DIR = .
LIB_OUT_DIR = ..
INCLUDE_DIR = ../../include

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
HEADERS = $(wildcard $(HEADERS_DIR)/*.h)

all: $(NAME) $(HEADERS:%=$(INCLUDE_DIR)/%)

$(NAME): $(OBJS)
	ar rc $(NAME) $(OBJS)
	cp $(NAME) $(LIB_OUT_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(INCLUDE_DIR)/%: %
	@mkdir -p $(INCLUDE_DIR)
	cp $< $@

clean:
	rm -rf $(OBJ_DIR)
	rm -f $(NAME)

fclean:
	rm -f $(NAME)
	rm -f $(LIB_OUT_DIR)/$(NAME)
	rm -rf $(OBJ_DIR)
	rm -f $(HEADERS:%=$(INCLUDE_DIR)/%)

re: fclean all

.PHONY: all clean fclean re

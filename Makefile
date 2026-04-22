# **************************************************************************** #
#                                CONFIG                                        #
# **************************************************************************** #

NAME        = woody_woodpacker

CC          = cc
CFLAGS      = #-Wall -Wextra -Werror

RM          = rm -f

ASM         = nasm
ASMFLAGS64    = -f elf64

LD          = ld

STUB_SRC64    = $(SRC_DIR)/stub/stub64.s
STUB_OBJ64    = $(OBJ_DIR)/stub/stub64.o
STUB_BIN64    = $(OBJ_DIR)/stub/stub64.bin

ASMFLAGS32    = -f elf32

STUB_SRC32    = $(SRC_DIR)/stub/stub32.s
STUB_OBJ32    = $(OBJ_DIR)/stub/stub32.o
STUB_BIN32    = $(OBJ_DIR)/stub/stub32.bin

# **************************************************************************** #
#                                PATHS                                         #
# **************************************************************************** #

SRC_DIR     = src
OBJ_DIR     = obj
# INC_DIR     = include

# **************************************************************************** #
#                                SOURCES                                       #
# **************************************************************************** #

SRC = \
$(SRC_DIR)/main.c \
$(SRC_DIR)/elf/elf_parse.c \
$(SRC_DIR)/elf/elf_segment.c \
$(SRC_DIR)/elf/elf_inject.c \
$(SRC_DIR)/crypto/encrypt.c \
$(SRC_DIR)/crypto/decrypt.c \
$(SRC_DIR)/crypto/keygen.c \
$(SRC_DIR)/crypto/compress.c \
$(SRC_DIR)/stub/stub_builder.c \
$(SRC_DIR)/util/string.c \
$(SRC_DIR)/run64.c\
$(SRC_DIR)/run32.c\
$(SRC_DIR)/cleanup_binary.c\


OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
OBJ := $(OBJ:$(SRC_DIR)/%.s=$(OBJ_DIR)/%.o)

# **************************************************************************** #
#                                RULES                                         #
# **************************************************************************** #

all: $(NAME)

$(NAME): $(OBJ) $(STUB_BIN64) $(STUB_BIN32)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

# compile .c
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# compile .s (assembly)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.s
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# **************************************************************************** #
#                                STUB BUILD                                    #
# **************************************************************************** #

# assemble
$(STUB_OBJ64): $(STUB_SRC64)
	@mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS64) $< -o $@

# convert to raw binary (สำคัญ 🔥)
$(STUB_BIN64): $(STUB_OBJ64)
	objcopy -O binary $< $@

# assemble 32-bit
$(STUB_OBJ32): $(STUB_SRC32)
	@mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS32) $< -o $@

# convert to raw binary (32-bit)
$(STUB_BIN32): $(STUB_OBJ32)
	objcopy -O binary $< $@

# **************************************************************************** #
#                                CLEAN                                         #
# **************************************************************************** #

clean:
	$(RM) -r $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

# **************************************************************************** #
#                                PHONY                                         #
# **************************************************************************** #

.PHONY: all clean fclean re

ifeq ($(HOSTTYPE),)
    HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

NAME        = libft_malloc_$(HOSTTYPE).so
LINK        = libft_malloc.so

CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -fPIC -g
LDFLAGS     = -shared

SRC         = ./src/malloc.c ./src/malloc_alloc.c ./src/malloc_free.c ./src/malloc_realloc.c ./src/utils.c
OBJ         = $(SRC:.c=.o)

TEST_BIN    = test_malloc
TEST_SRC    = ./src/main.c

# Couleurs
GREEN       = \033[32m
BLUE        = \033[34m
YELLOW      = \033[33m
BOLD        = \033[1m
RESET       = \033[0m

all: $(NAME) $(LINK)

$(NAME): $(OBJ)
	@printf "$(BOLD)$(BLUE)[LD]$(RESET) Linking $@\n"
	@$(CC) $(LDFLAGS) -o $@ $^
	@printf "$(GREEN)✓ Library created: $(NAME)$(RESET)\n"

$(LINK): $(NAME)
	@ln -sf $(NAME) $(LINK)
	@printf "$(BOLD)$(BLUE)[LN]$(RESET) $(LINK) -> $(NAME)\n"

%.o: %.c
	@printf "$(BOLD)$(BLUE)[CC]$(RESET) Compiling $<\n"
	@$(CC) $(CFLAGS) -c $< -o $@

# Compilation du test (linkage dynamique contre notre lib)
test: all
	@printf "$(BOLD)$(BLUE)[TEST]$(RESET) Building test binary\n"
	@$(CC) $(CFLAGS) -o $(TEST_BIN) $(TEST_SRC) -L. -lft_malloc -Wl,-rpath,$(PWD)
	@printf "$(GREEN)✓ Test binary compiled: $(TEST_BIN)$(RESET)\n"

# Lancement du test avec la lib chargée
run: test
	@printf "\n$(BOLD)$(YELLOW)Running tests...$(RESET)\n\n"
	@LD_PRELOAD=./$(LINK) ./$(TEST_BIN)

# Sur macOS remplacer LD_PRELOAD par :
# DYLD_INSERT_LIBRARIES=./$(LINK) DYLD_FORCE_FLAT_NAMESPACE=1 ./$(TEST_BIN)

clean:
	@printf "$(BOLD)$(BLUE)[CLEAN]$(RESET) Removing object files\n"
	@rm -f $(OBJ)
	@printf "$(GREEN)✓ Cleaned$(RESET)\n"

fclean: clean
	@printf "$(BOLD)$(BLUE)[FCLEAN]$(RESET) Removing all generated files\n"
	@rm -f $(NAME) $(LINK) $(TEST_BIN)
	@printf "$(GREEN)✓ Full clean$(RESET)\n"

re: fclean all

.PHONY: all test run clean fclean re
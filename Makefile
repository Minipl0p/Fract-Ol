# ============================================================================#
# 									Makefile								  #
# ============================================================================#

# --- Couleurs ANSI -----------------------------------------------------------
RED   := \033[0;31m
GREEN := \033[0;32m
YELLOW:= \033[0;33m
BLUE  := \033[0;34m
NC    := \033[0m # No Color

# --- Configuration -----------------------------------------------------------
NAME   := fractol
CC     := cc
CFLAGS := -Wall -Wextra -Werror $(INCDIR)
AR     := ar rcs

# --- Chemins -----------------------------------------------------------------
SRCDIR := src
INCDIR := header
OBJDIR := obj
LIBFTDIR := libft
LIBXDIR := mlx
LIBFTNAME:= libft.a
LIBXNAME:= libmlx.a
LIBFT    := $(LIBFTDIR)/$(LIBFTNAME)
LIBX    := $(LIBXDIR)/$(LIBXNAME)

# --- Sources et objets -------------------------------------------------------
SRCS :=	src/main.c \
		src/interact/utils.c \
		src/interact/hook.c \
		src/init/init.c \
		src/init/palettes.c \
		src/init/palettes_tools.c \
		src/fractals/draw.c \
		src/fractals/fractals.c \

OBJS := $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# --- Commandes utiles --------------------------------------------------------
LIBFTMAKE := $(MAKE) --no-print-directory -C $(LIBFTDIR) -j
LIBXMAKE := $(MAKE) --no-print-directory -C $(LIBXDIR) -j
RM      := rm -rf
MKDIR   := mkdir -p

# --- Phony targets -----------------------------------------------------------
.PHONY: all clean fclean re libs libclean help

# --- Règles ------------------------------------------------------------------
all: libs $(NAME)

$(NAME): $(OBJS) $(LIB)
	@printf "$(BLUE)🔗 Linking $@...$(NC)\n"
	@$(CC) $(CFLAGS) $(OBJS) -L$(LIBXDIR) -l:$(LIBXNAME) -lX11 -lm -lXext -L$(LIBFTDIR) -l:$(LIBFTNAME) -o $@
	@printf "$(GREEN)✅ Built $@$(NC)\n"

libs:
	@printf "$(BLUE)📦 Building library in $(LIBFTDIR)...$(NC)\n"
	@$(LIBFTMAKE)
	@test -d "$(LIBXDIR)" || git clone https://github.com/42paris/minilibx-linux.git mlx --depth=1
	@printf "$(BLUE)📦 Building library in $(LIBXDIR)...$(NC)\n"
	@$(LIBXMAKE)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@$(MKDIR) $(dir $@)
	@printf "$(YELLOW)🔨 Compiling $< -> $@$(NC)\n"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "$(RED)🧹 Cleaning objects...$(NC)\n"
	@$(RM) $(OBJDIR)
	@$(RM) $(LIBXDIR)

libclean:
	@printf "$(RED)🧹 Cleaning lib in $(LIBDIR)...$(NC)\n"
	@$(LIBFTMAKE) clean

fclean: clean libclean
	@printf "$(RED)🗑️ Removing binary $(NAME) and library $(LIBNAME)...$(NC)\n"
	@$(RM) $(NAME) $(LIB)

re: fclean all

run: re
	$(shell valgrind --show-leak-kinds=all --leak-check=full ./push_swap 1 4 2 3)

help:
	@echo "$(BLUE)=== Makefile Help ===$(NC)"
	@echo "$(BLUE)NAME:$(NC) $(NAME)"
	@echo "$(BLUE)SRCS:$(NC) $(SRCS)"
	@echo "$(BLUE)OBJS:$(NC) $(OBJS)"
	@echo "$(BLUE)LIB:$(NC) $(LIB)"

PROJECT_NAME = Nintendont
LCC          = lcc
OBJ_DIR      = obj
SRC_DIR      = src

# --- Hardware & Banking Flags ---
CFLAGS = -Iinclude -Isrc
LDFLAGS = -autobank -Wl-yo4 -Wl-ya1 -Wl-yt0x1B -Wl-j
EXTRA_CFLAGS =
EXTRA_LDFLAGS =

# --- File Discovery ---
SRCS = $(shell find $(SRC_DIR) -name "*.c")
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# --- Cores Locations ---
GAMBATTE_PATHS = /usr/lib/libretro/gambatte_libretro.so \
                 /usr/lib/x86_64-linux-gnu/libretro/gambatte_libretro.so \
                 $(HOME)/.config/retroarch/cores/gambatte_libretro.so

SAMEBOY_PATHS  = /usr/lib/libretro/sameboy_libretro.so \
                 /usr/lib/x86_64-linux-gnu/libretro/sameboy_libretro.so \
                 $(HOME)/.config/retroarch/cores/sameboy_libretro.so

GAMBATTE_CORE = $(firstword $(wildcard $(GAMBATTE_PATHS)))
SAMEBOY_CORE  = $(firstword $(wildcard $(SAMEBOY_PATHS)))

# --- Rules ---

all: $(PROJECT_NAME).gb

$(PROJECT_NAME).gb: $(OBJS)
	$(LCC) $(LDFLAGS) $(EXTRA_LDFLAGS) -o $(PROJECT_NAME).gb $(OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(LCC) $(CFLAGS) $(EXTRA_CFLAGS) -c -o $@ $<

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

bear: clean
	bear -- make all

# Lance RetroArch avec Gambatte (Performances fluides)
run: all
	@if [ -z "$(GAMBATTE_CORE)" ]; then \
		echo "ERROR: Gambatte core not found!"; exit 1; \
	fi
	retroarch -L $(GAMBATTE_CORE) ./$(PROJECT_NAME).gb

# Lance RetroArch avec SameBoy (Précision matérielle et Lags réels)
debug: all
	@if [ -z "$(SAMEBOY_CORE)" ]; then \
		echo "ERROR: SameBoy core not found!"; exit 1; \
	fi
	retroarch -L $(SAMEBOY_CORE) ./$(PROJECT_NAME).gb

debug_build:
	$(MAKE) clean all EXTRA_CFLAGS='-debug' EXTRA_LDFLAGS='-debug -Wm-yS'

debug_pro: debug_build
	sameboy ./$(PROJECT_NAME).gb

clean:
	rm -rf $(OBJ_DIR)
	rm -f *.ihx *.map *.sym *.noi *.cdb *.adb *.sav

fclean: clean
	rm -f $(PROJECT_NAME).gb

re: fclean all

.PHONY: all clean fclean re bear run debug debug_build debug_pro

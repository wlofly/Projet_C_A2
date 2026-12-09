CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LIBS = -lSDL -lSDL_gfx -lm
DIST = dist
vpath %.c src
vpath %.h src

all: monster_fight
monster_fight: $(DIST)/monster_fight
test_display: $(DIST)/test_display

# full game
$(DIST)/monster_fight: $(addprefix $(DIST)/, main.o fight.o files.o display.o)
	$(CC) $^ -o $@ $(LIBS)
# test
$(DIST)/test_display: $(addprefix $(DIST)/, test_display.o display.o)
	$(CC) $^ -o $@ $(LIBS)

$(DIST)/%.o: %.c game.h display.h | $(DIST)
	$(CC) $(CFLAGS) -c $< -o $@

$(DIST):
	mkdir -p $(DIST)

clean:
	rm -rf $(DIST)

.PHONY: all clean monster_fight test_display

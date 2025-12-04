CFLAGS = $(shell sdl2-config --cflags) -O2
LIBS = -lSDL2_image -lSDL2_mixer -lSDL2_ttf $(shell sdl2-config --libs) -lm

main: main.cpp
	g++ $(CFLAGS) main.cpp -o output $(LIBS)

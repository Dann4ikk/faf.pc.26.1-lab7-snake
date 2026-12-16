RAYLIB := raylib-6.2_linux_amd64
RAYLIB_URL := https://github.com/raysan5/raylib/releases/download/6.2/$(RAYLIB).tar.gz
RAYLIB_SHA256 := 586bbc32f3596d439382b1c5dbc6c1c573eb7e1d00fe92be7d4deb116883720d

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g
LDLIBS := -l:libX11.so.6 -lm -ldl -pthread

.PHONY: all run clean
all: build/snake

build/snake: src/main.c src/field.c src/field.h src/render.c src/render.h src/snake.c src/snake.h src/food.c src/food.h src/highscore.c src/highscore.h src/game.c src/game.h src/input.c src/input.h src/audio.c src/audio.h src/globals.h build/$(RAYLIB)/lib/libraylib.a
	$(CC) $(CFLAGS) -Ibuild/$(RAYLIB)/include $(filter-out %.h,$^) -o $@ $(LDLIBS)

build/$(RAYLIB)/lib/libraylib.a:
	mkdir -p build
	curl -fsSL $(RAYLIB_URL) -o build/raylib.tar.gz
	echo "$(RAYLIB_SHA256)  build/raylib.tar.gz" | sha256sum -c -
	tar -xzf build/raylib.tar.gz -C build

run: build/snake
	./build/snake

clean:
	rm -rf build

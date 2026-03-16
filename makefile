CC = gcc

CFLAGS = -Wall -Wextra -O0 -Isrc -Iengine -Iengine/external/glad/include -fsanitize=address,undefined -g
SDL_FLAGS = -lSDL3
GL_FLAGS = -lGL -DGLAD_GL_IMPLEMENTATION
LD_FLAGS = -lm -fsanitize=address -fsanitize=undefined -g

# Automatically find all C files
SRC = $(shell find src engine -name "*.c")
OBJ = $(patsubst %.c,obj/%.o,$(SRC))

TARGET = program

# Tells Make where to search for .c files
vpath %.c src:engine

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(GL_FLAGS) $(SDL_FLAGS) $(LD_FLAGS) -o $@

# Compile any .c file into obj/
obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj $(TARGET)

run: $(TARGET)
	./$(TARGET)

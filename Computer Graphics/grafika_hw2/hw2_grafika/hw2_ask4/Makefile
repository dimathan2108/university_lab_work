CC = g++
CFLAGS = -Wall -g
LDFLAGS = -lGL -lGLU -lglut -lm
TARGET = ask4
SRC = ask4.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)


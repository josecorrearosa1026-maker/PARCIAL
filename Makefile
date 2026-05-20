CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
TARGET = DungeonGame.exe

SRC = src/main.cpp src/game.cpp src/room.cpp src/player.cpp src/enemy.cpp src/item.cpp src/projectile_system.cpp src/dynamic_maze.cpp src/light_system.cpp src/portal_system.cpp src/guardian_system.cpp src/boss_system.cpp
OBJ = build/main.o build/game.o build/room.o build/player.o build/enemy.o build/item.o build/projectile_system.o build/dynamic_maze.o build/light_system.o build/portal_system.o build/guardian_system.o build/boss_system.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ) $(LDFLAGS)

build/main.o: src/main.cpp include/game.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o build/main.o

build/game.o: src/game.cpp include/game.h include/enemy.h include/item.h include/player.h include/room.h include/projectile_system.h include/dynamic_maze.h include/light_system.h include/portal_system.h include/guardian_system.h include/boss_system.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/game.cpp -o build/game.o

build/room.o: src/room.cpp include/room.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/room.cpp -o build/room.o

build/player.o: src/player.cpp include/player.h include/item.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/player.cpp -o build/player.o

build/enemy.o: src/enemy.cpp include/enemy.h include/room.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/enemy.cpp -o build/enemy.o

build/item.o: src/item.cpp include/item.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/item.cpp -o build/item.o

build/projectile_system.o: src/projectile_system.cpp include/projectile_system.h include/room.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/projectile_system.cpp -o build/projectile_system.o

build/dynamic_maze.o: src/dynamic_maze.cpp include/dynamic_maze.h include/room.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/dynamic_maze.cpp -o build/dynamic_maze.o

build/light_system.o: src/light_system.cpp include/light_system.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/light_system.cpp -o build/light_system.o

build/portal_system.o: src/portal_system.cpp include/portal_system.h include/room.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/portal_system.cpp -o build/portal_system.o

build/guardian_system.o: src/guardian_system.cpp include/guardian_system.h include/room.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/guardian_system.cpp -o build/guardian_system.o

build/boss_system.o: src/boss_system.cpp include/boss_system.h include/projectile_system.h include/room.h include/position.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c src/boss_system.cpp -o build/boss_system.o

clean:
	rm -rf build
	rm -f $(TARGET)
	rm -f dungeon_sfml.exe

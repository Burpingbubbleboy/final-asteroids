CXX = g++
WIN_CXX = x86_64-w64-mingw32-g++

SFML_LINUX = $(HOME)/School/graphics_programming/SFML-2.5.1
SFML_WINDOWS = $(HOME)/School/graphics_programming/SFML-2.5.1-Windows

SOURCES = $(wildcard src/*.cpp)

LINUX_TARGET = build/asteroids
WINDOWS_TARGET = build/asteroids.exe

linux:
	$(CXX) $(SOURCES) -o $(LINUX_TARGET) \
		-I$(SFML_LINUX)/include \
		-L$(SFML_LINUX)/lib \
		-Wl,-rpath,'$$ORIGIN/lib-linux/' \
		-lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

windows:
	$(WIN_CXX) $(SOURCES) -o $(WINDOWS_TARGET) \
		-I$(SFML_WINDOWS)/include \
		-L$(SFML_WINDOWS)/lib \
		-lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
	cp $(SFML_WINDOWS)/bin/*.dll build/

.PHONY: linux windows

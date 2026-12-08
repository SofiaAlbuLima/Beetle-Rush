all:
	mkdir -p build
	g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o build/beetle-rush -pthread -lncurses

run:
	./build/beetle-rush

clean:
	rm -rf build

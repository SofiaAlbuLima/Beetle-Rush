all:
	mkdir -p build
	g++ -Iinclude src/*.cpp -o build/beetle-rush

run:
	./build/beetle-rush

clean:
	rm -rf build
run: build
	./build/HelloGL

build: init-cmake
	cd build && make

init-cmake:
	cmake -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -B ./build

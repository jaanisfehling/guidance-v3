INC := -I/usr/local/include -I/opt/homebrew/Cellar/boost/1.84.0_1/include -I./include
LIB := -L/usr/local/lib
COMPFLAGS := -lixblue_stdbin_decoder -lGeographicLib
STD := c++20

build: clean
	g++ -std=${STD} ${INC} ${LIB} ${COMPFLAGS} src/*.cpp -o bin/server.o

clean:
	rm -f bin/*.o
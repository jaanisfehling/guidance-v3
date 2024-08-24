INC := -I/usr/local/include -I/opt/homebrew/Cellar/boost/1.84.0_1/include -I./include
LIB := -L/usr/local/lib
STD := c++20

COMPFLAGS := -std=${STD} ${INC} ${LIB}
LIBFLAGS := -lixblue_stdbin_decoder -lGeographicLib

build: clean
	g++ ${COMPFLAGS} ${LIBFLAGS} src/*.cpp -o bin/server.o

clean:
	rm -f bin/*.o
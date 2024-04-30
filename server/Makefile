INC := -I/usr/local/include -I/opt/homebrew/Cellar/boost/1.84.0_1/include
LIB := -L/usr/local/lib
COMPFLAGS := -lixblue_stdbin_decoder
STD := c++11

build: clean
	g++ -std=${STD} ${INC} ${LIB} ${COMPFLAGS} -o bin/server.o src/server.cpp

clean:
	rm -f bin/*.o
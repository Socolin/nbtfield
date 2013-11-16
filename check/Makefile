CXX=clang++
LDLIBS=-L ../ -lnbtfield_static -lz
CXXFLAGS=-Wall -Wextra -std=c++11 -g3
TARGET=testnbt
CPPFLAGS=-I../include/

FILES=testnbt.cpp NBTPrettyPrinter.cpp
SRC=$(addprefix src/, $(FILES))
OBJS=$(SRC:.cpp=.o)

all:$(TARGET)

$(TARGET):$(OBJS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

clean:
	$(RM) $(TARGET) $(OBJS)

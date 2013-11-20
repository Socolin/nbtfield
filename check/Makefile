CXX=clang++
#LDLIBS=-L ../ -lnbtfield_static -lz
LDLIBS=-lnbtfield_static -lz
CXXFLAGS=-Wall -Wextra -std=c++11
TARGET=testnbt
#CPPFLAGS=-I../include/

include ../Makefile.mk

FILES=NBTPrettyPrinter.cpp

SRC=$(addprefix src/, $(FILES))
OBJS=$(SRC:.cpp=.o)

all:$(TARGET) benchmark nbttotext nbtedit

$(TARGET):$(OBJS) src/testnbt.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

benchmark:$(OBJS) src/benchmark.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@
nbttotext:$(OBJS) src/nbttotext.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@
nbtedit:$(OBJS) src/nbtedit.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@
clean:
	$(RM) $(TARGET) $(OBJS) src/benchmark.o src/testnbt.o

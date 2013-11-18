# Compiler
CXX= clang++
# Preprocessor flags
CPPFLAGS=-MMD -Iinclude/
# Compiler flags
CXXFLAGS=-Wall -Wextra -std=c++11
# ar flags
ARFLAGS=rsc

include Makefile.mk

TARGET=libnbtfield
TARGET_STA=$(TARGET)_static.a
TARGET_DYN=$(TARGET).so
# File to compile
FILES= Tag.cpp File.cpp NbtException.cpp NbtVisitor.cpp SaveLoadSystem.cpp \
       Buffer.cpp                                                          \
       Tags/TagEnd.cpp Tags/TagByte.cpp Tags/TagByte.cpp Tags/TagShort.cpp \
       Tags/TagInt.cpp Tags/TagLong.cpp                                    \
       Tags/TagFloat.cpp Tags/TagDouble.cpp Tags/TagByteArray.cpp          \
       Tags/TagString.cpp Tags/TagList.cpp Tags/TagCompound.cpp            \
       Tags/TagIntArray.cpp

SRC=$(addprefix src/, $(FILES))
OBJS=$(SRC:.cpp=.o)
OBJS_DYN=$(SRC:.cpp=.o.fpic)
DEPS=$(SRC:.cpp=.d)
DEPS_DYN=$(SRC:.cpp=.o.d)
LDFLAGS=-shared

all:$(TARGET_STA) $(TARGET_DYN)

$(TARGET_STA): $(OBJS)
	$(AR) $(ARFLAGS) $@ $^

%.o.fpic: %.cpp
	$(COMPILE.cc) $(OUTPUT_OPTION) $<

$(TARGET_DYN): CXXFLAGS += -fPIC
$(TARGET_DYN): $(OBJS_DYN)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

-include $(DEPS)

clean:
	$(RM) $(TARGET_STA) $(TARGET_DYN)
	$(RM) $(DEPS) $(DEPS_DYN) $(OBJS) $(OBJS_DYN)


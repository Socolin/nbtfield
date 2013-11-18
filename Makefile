# Compileri
CXX= clang++
# Preprocessor flags
CPPFLAGS=-MMD -Iinclude/
# Compiler flags
CXXFLAGS=-Wall -Wextra -std=c++11
# ar flags
ARFLAGS=rsc

LIB_NAME=NBTField
#install variables
CP=cp
MKDIR=mkdir
PREFIX=/usr/local/

include Makefile.mk

TARGET=libnbtfield
TARGET_STA=$(TARGET)_static.a
TARGET_DYN=$(TARGET).so
# File to compile
FILES= Tag.cpp File.cpp NBTException.cpp NBTVisitor.cpp SaveLoadSystem.cpp \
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

install: $(TARGET_STA) $(TARGET_DYN) uninstall
	@($(MKDIR) $(PREFIX)/include/$(LIB_NAME)/ && echo Creating include directory ) \
	    || (printf "\033[31mRun this command as root\033[0m\n" && false)
	@$(CP) include/* $(PREFIX)/include/$(LIB_NAME)/ && echo Copy includes in $(PREFIX)/include
	@$(CP) $(TARGET_DYN) $(PREFIX)/lib && echo Copy $(TARGET_STA) in $(PREFIX)/lib
	@$(CP) $(TARGET_STA) $(PREFIX)/lib && echo Copy $(TARGET_DYN) in $(PREFIX)/lib
	@printf "\033[32mInstall done\033[0m\n"
	ldconfig

uninstall:
	@($(RM) -r $(PREFIX)/include/$(LIB_NAME) && echo Removing include directory ) \
	    || (printf "\033[31mRun this command as root\033[0m\n" && false)
	@$(RM) $(PREFIX)/$(TARGET_STA) && echo Removing $(TARGET_STA)
	@$(RM) $(PREFIX)/$(TARGET_DYN) && echo Removing $(TARGET_DYN)
	ldconfig

.PHONY: clean install uninstall

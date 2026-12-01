CXX = g++
CXXFLAGS = -g -std=c++26
TARGET = Calc.exe
SRCS = $(wildcard *.cpp)
OBJ := icon.o

# all: $(TARGET)

# $(TARGET): $(SRCS)
# 	$(CXX) $(CXXFLAGS) $^ -o $@

# clean:
# 	-$(RM) $(TARGET)

all: $(TARGET)

$(TARGET): $(OBJ) $(SRCS)
	$(CXX) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

icon.o: icon.rc icon.ico
	$(WINDRES) -i icon.rc -O coff -o $@

clean:
	-$(RM) $(TARGET)

.PHONY: all clean
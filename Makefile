# Ten file thuc thi
TARGET = indexer

# Compiler va cac flag
CXX = g++
CXXFLAGS = -Wall -O2

# File nguon
SRC = Bai1.cpp

# --------------------------------------
# Luat mac dinh: build
# --------------------------------------
all: $(TARGET)

# --------------------------------------
# Compile file C++ thanh executable
# --------------------------------------
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

# --------------------------------------
# Xoa file thuc thi va file object
# --------------------------------------
clean:
	rm -f $(TARGET)

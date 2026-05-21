CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = main
SOURCES = main.cpp src/Product.cpp src/PhysicalProduct.cpp src/DigitalProduct.cpp src/Cart.cpp src/Order.cpp src/Payment.cpp src/Inventory.cpp src/Customer.cpp src/Validation.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all run clean

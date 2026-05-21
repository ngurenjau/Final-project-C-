#!/bin/bash

# Build and Run E-Commerce CLI Application
# This script compiles the project and runs the interactive application

echo "====== E-Commerce System ======"
echo "Building the project..."
echo ""

# Compile the project
g++ -std=c++17 -I. \
    src/Product.cpp \
    src/PhysicalProduct.cpp \
    src/DigitalProduct.cpp \
    src/Cart.cpp \
    src/Customer.cpp \
    src/Order.cpp \
    src/Payment.cpp \
    src/Inventory.cpp \
    main.cpp \
    -o ecommerce_app

# Check if compilation was successful
if [ $? -eq 0 ]; then
    echo "✓ Build successful!"
    echo ""
    echo "Starting the E-Commerce CLI application..."
    echo "======================================"
    echo ""
    
    # Run the application interactively
    ./ecommerce_app
    
    # Cleanup
    rm -f ecommerce_app
else
    echo "✗ Build failed! Please check for compilation errors."
    exit 1
fi

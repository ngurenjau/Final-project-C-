#!/bin/bash

echo "Building E-Commerce System..."
make clean
make

if [ $? -eq 0 ]; then
    echo ""
    echo "Build successful! Running the program..."
    echo "========================================"
    ./main
else
    echo "Build failed!"
    exit 1
fi

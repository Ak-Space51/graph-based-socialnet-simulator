#!/bin/bash

echo "############################################################"
echo "------------------------------------------------------------"
echo "LONG-ASSIGNMENT 2 : SOCIALNET SIMULATOR by- Aakarsh Antriksh"
echo "------------------------------------------------------------"
echo "#############################################################"

echo "Compiling a localised social net simulator..."

g++ -std=c++11 -Wall -Wextra -O2 -o LongAssignment_2 main.cpp

if [ $? -eq 0 ]; then
  echo ""
  echo "Successfully Compiled"
  echo "Executable: ./LongAssignment_2"
  echo ""
  echo "To initiate the SOCIALNET, refer to the README.md instructions."
  echo ""
  echo "Or simply use: "
  echo " ./LongAssignment_2"
  echo "============================================================="
  exit 0
else
  echo ""
  echo "COMPILATION FAILED"
  echo "============================================================="
  exit 1
fi

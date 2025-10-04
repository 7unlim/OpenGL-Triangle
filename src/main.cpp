#include <string>
#include <iostream>
#include "triangle.h"
#include "rectangle.h"

int main(int argc, char** argv) {
    std::string shape = "rectangle"; // default
    if (argc > 1) {
        std::string a = argv[1];
        if (a == "triangle" || a == "--triangle" || a == "--shape=triangle") shape = "triangle";
        if (a == "rectangle" || a == "--rectangle" || a == "--shape=rectangle") shape = "rectangle";
    }

    if (shape == "triangle")   return run_triangle();
    if (shape == "rectangle")  return run_rectangle();

    std::cerr << "Usage: " << argv[0] << " [triangle|rectangle]\n";
    return 2;
}

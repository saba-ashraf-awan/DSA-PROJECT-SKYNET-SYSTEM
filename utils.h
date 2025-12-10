#ifndef UTILS_H
#define UTILS_H

#include "headers.h"

// Color output functions using ANSI escape codes
void setColor(int color);
void resetColor();

// Custom math functions (no STL math library)
double power(double base, int exp);
double squareRoot(double n);

// Clear screen function
void clearScreen();

// Animation functions (no prebuilt libraries)
void delay(int milliseconds);
void showLoadingAnimation(string message);
void showProgressBar(int percentage, string message);
void showSpinner(int count);
void animateText(string text, int speed);
void showPlaneAnimation();

#endif


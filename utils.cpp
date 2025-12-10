#include "utils.h"

// Set text color using ANSI escape codes
void setColor(int color) {
    const char* codes[] = {
        "\033[30m", "\033[34m", "\033[32m", "\033[36m", "\033[31m", "\033[35m", "\033[33m", "\033[37m",
        "\033[90m", "\033[94m", "\033[92m", "\033[96m", "\033[91m", "\033[95m", "\033[93m", "\033[97m"
    };
    if (color >= 0 && color <= 15) {
        cout << codes[color];
    }
}

// Reset color to default
void resetColor() {
    cout << "\033[0m";
}

// Clear screen
void clearScreen() {
    system("cls");
}

// Calculate power (only for exp=2)
double power(double base, int exp) {
    if (exp == 2) return base * base;
    return 0;
}

// Calculate square root using Babylonian method
double squareRoot(double n) {
    if (n < 0 || n == 0) return 0;
    double x = n;
    double y = 1.0;
    double epsilon = 0.000001;
    while ((x > y ? x - y : y - x) > epsilon) {
        x = (x + y) / 2;
        y = n / x;
    }
    return x;
}

// Simple delay using loop (approximate milliseconds)
void delay(int milliseconds) {
    // Approximate delay: adjust based on system speed
    int iterations = milliseconds * 10000;
    for (int i = 0; i < iterations; i++) {
        // Busy wait loop
    }
}

// Loading animation with spinner
void showLoadingAnimation(string message) {
    setColor(BRIGHT_CYAN);
    cout << message;
    resetColor();
    char spinner[] = {'|', '/', '-', '\\'};
    for (int i = 0; i < 8; i++) {
        cout << "\r" << message << " " << spinner[i % 4] << " ";
        cout.flush();
        delay(150);
    }
    cout << "\r" << message << "   " << endl;
}

// Progress bar animation
void showProgressBar(int percentage, string message) {
    if (percentage > 100) percentage = 100;
    if (percentage < 0) percentage = 0;
    
    setColor(BRIGHT_YELLOW);
    cout << message << " [";
    resetColor();
    
    int barWidth = 30;
    int filled = (percentage * barWidth) / 100;
    
    setColor(BRIGHT_GREEN);
    for (int i = 0; i < filled; i++) {
        cout << "=";
    }
    resetColor();
    
    setColor(GRAY);
    for (int i = filled; i < barWidth; i++) {
        cout << " ";
    }
    resetColor();
    
    setColor(BRIGHT_YELLOW);
    cout << "] " << percentage << "%\r";
    cout.flush();
    resetColor();
}

// Spinner animation
void showSpinner(int count) {
    char spinner[] = {'|', '/', '-', '\\'};
    for (int i = 0; i < count; i++) {
        cout << "\r" << spinner[i % 4] << " ";
        cout.flush();
        delay(100);
    }
    cout << "\r  " << endl;
}

// Animate text character by character
void animateText(string text, int speed) {
    for (int i = 0; i < text.length(); i++) {
        cout << text[i];
        cout.flush();
        delay(speed);
    }
}

// Plane flying animation
void showPlaneAnimation() {
    string plane = "->";
    string spaces = "                    ";
    
    for (int i = 0; i < 20; i++) {
        clearScreen();
        setColor(BRIGHT_CYAN);
        cout << "\n\n";
        for (int j = 0; j < i; j++) {
            cout << " ";
        }
        setColor(BRIGHT_RED);
        cout << plane;
        resetColor();
        cout << "\n\n";
        delay(50);
    }
    clearScreen();
}


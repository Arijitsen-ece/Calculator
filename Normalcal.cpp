#include <iostream>
#include <cmath>
#include <limits>
#include <iomanip>   // for setprecision
#include <string>

using namespace std;

// Try to enable UTF-8 on Windows so emojis display (harmless on other systems)
void enableUtf8OnWindows() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
}

// Safely read a double from cin with prompt and validation
double readDouble(const string &prompt) {
    double x;
    while (true) {
        cout << prompt;
        cin >> x;
        if (!cin.fail()) {
            // valid number
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear rest of line
            return x;
        } else {
            cout << "❌ Invalid number. Please enter a valid numeric value.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Safely read a single char choice (like 'y'/'n')
char readCharOption(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) {
            // should not happen normally; clear and continue
            cin.clear();
            continue;
        }
        if (s.size() == 0) continue;
        return s[0];
    }
}

// Binary operations
double performBinaryOperation(char op, double a, double b, bool &ok) {
    ok = true;
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0.0) { ok = false; return NAN; }
            return a / b;
        case '^': return pow(a, b);
        default: ok = false; return NAN;
    }
}

// Advanced operations menu (keeps your advanced features)
void advancedMenu() {
    cout << "\n--- Advanced Operations ---\n";
    cout << "1. Power (x^y)\n";
    cout << "2. Square Root\n";

    int advChoice;
    while (true) {
        cout << "Enter your choice (1-2): ";
        if (cin >> advChoice) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        } else {
            cout << "❌ Invalid choice. Enter 1 or 2.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    if (advChoice == 1) {
        double base = readDouble("Enter base: ");
        double exponent = readDouble("Enter exponent: ");
        cout << "Result: " << base << " ^ " << exponent << " = "
             << fixed << setprecision(6) << pow(base, exponent) << '\n';
    } else if (advChoice == 2) {
        double num = readDouble("Enter number: ");
        if (num < 0) {
            cout << "❌ Error: Cannot take square root of a negative number.\n";
        } else {
            cout << "Square root of " << num << " = "
                 << fixed << setprecision(6) << sqrt(num) << '\n';
        }
    } else {
        cout << "❌ Invalid advanced option.\n";
    }
}

int main() {
    enableUtf8OnWindows();

    cout << "🔢 Simple C++ Calculator\n\n";

    char repeat = 'y';
    while (repeat == 'y' || repeat == 'Y') {
        double num1 = readDouble("Enter first number: ");
        
        // read operator
        char op;
        while (true) {
            cout << "Enter operator (+, -, *, /, ^ for power): ";
            string line;
            if (!getline(cin, line)) { cin.clear(); continue; }
            if (line.size() > 0) {
                op = line[0];
                if (op=='+'||op=='-'||op=='*'||op=='/'||op=='^') break;
            }
            cout << "❌ Invalid operator. Try again.\n";
        }

        double num2 = readDouble("Enter second number: ");
        bool ok;
        double result = performBinaryOperation(op, num1, num2, ok);
        if (!ok) {
            if (op == '/' && num2 == 0.0) {
                cout << "❌ Cannot divide by zero!\n";
            } else {
                cout << "❌ Invalid operation.\n";
            }
        } else {
            cout << "✅ Result: " << num1 << " " << op << " " << num2
                 << " = " << fixed << setprecision(6) << result << '\n';
        }

        // advanced
        char advChoice = readCharOption("\nDo you want to use advanced features? (y/n): ");
        if (advChoice == 'y' || advChoice == 'Y') {
            advancedMenu();
        }

        repeat = readCharOption("\nDo you want to perform another calculation? (y/n): ");
        cout << '\n';
    }

    cout << "👋 Thanks for using the calculator!\n";
    return 0;
}

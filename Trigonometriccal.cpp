#include <iostream>
#include <cmath>
using namespace std;

// Function declarations
void showMenu();
double performUnaryOperation(int choice, double num);
double performBinaryOperation(char op, double num1, double num2);

int main() {
    int choice;
    char repeat;

    do {
        showMenu();
        cout << "Choose an operation (1-11): ";
        cin >> choice;

        double num1, num2, result;

        if (choice >= 1 && choice <= 5) {
            // Binary operations
            cout << "Enter first number: ";
            cin >> num1;
            cout << "Enter second number: ";
            cin >> num2;

            char op;
            switch (choice) {
                case 1: op = '+'; break;
                case 2: op = '-'; break;
                case 3: op = '*'; break;
                case 4: op = '/'; break;
                case 5: op = '^'; break;
            }

            result = performBinaryOperation(op, num1, num2);
            if (!isnan(result))
                cout << "✅ Result: " << num1 << " " << op << " " << num2 << " = " << result << endl;

        } else if (choice >= 6 && choice <= 11) {
            // Unary operations
            cout << "Enter the number (in degrees for trigonometric functions): ";
            cin >> num1;
            result = performUnaryOperation(choice, num1);
            if (!isnan(result))
                cout << "✅ Result: " << result << endl;

        } else {
            cout << "❌ Invalid option selected!\n";
        }

        cout << "\nDo you want to perform another calculation? (y/n): ";
        cin >> repeat;
        cout << endl;

    } while (repeat == 'y' || repeat == 'Y');

    cout << "👋 Thanks for using the scientific calculator!\n";
    return 0;
}

// Show menu options
void showMenu() {
    cout << "🔢 Scientific C++ Calculator\n";
    cout << "1. Addition (+)\n";
    cout << "2. Subtraction (-)\n";
    cout << "3. Multiplication (*)\n";
    cout << "4. Division (/)\n";
    cout << "5. Power (x^y)\n";
    cout << "6. Sine (sin x)\n";
    cout << "7. Cosine (cos x)\n";
    cout << "8. Tangent (tan x)\n";
    cout << "9. Logarithm base 10 (log x)\n";
    cout << "10. Natural log (ln x)\n";
    cout << "11. Square Root (√x)\n";
}

// Unary operations: trig, log, sqrt
double performUnaryOperation(int choice, double num) {
    // Convert degrees to radians for trig functions
    double rad = num * M_PI / 180.0;

    switch (choice) {
        case 6: return sin(rad);
        case 7: return cos(rad);
        case 8: return tan(rad);
        case 9: return (num > 0) ? log10(num) : NAN;
        case 10: return (num > 0) ? log(num) : NAN;
        case 11: return (num >= 0) ? sqrt(num) : NAN;
        default: return NAN;
    }
}

// Binary operations: + - * / ^
double performBinaryOperation(char op, double num1, double num2) {
    switch (op) {
        case '+': return num1 + num2;
        case '-': return num1 - num2;
        case '*': return num1 * num2;
        case '/': return (num2 != 0) ? num1 / num2 : (cout << "❌ Cannot divide by zero!\n", NAN);
        case '^': return pow(num1, num2);
        default: return NAN;
    }
}

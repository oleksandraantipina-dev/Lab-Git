#include <iostream>
#include <cmath>
#include <fstream>
using namespace std;

void checkValidInput() {
    if (cin.fail()) {
        throw "Incorrect input";
    }
}

void checkValidParams(int n, double a, double b, double h) {
    if (n < 1) {
        throw "Input correct data (n >= 1)";
    }
    if (h <= 0) {
        throw "Input correct data (h > 0)";
    }
    if (a > b) {
        throw "Input correct data (a !> b)";
    }
}

double calculateY(double x, int n) {
    double y = 0;
    if (x < 0) {
        for (int i = 1; i <= n; i++) {
            y += pow(i + x, 2);
        }
    } else {
        for (int i = 0; i <= n - 1; i++) {
            double product = 1.0;
            for (int j = 1; j <= n; j++) {
                if (i != j) {
                    product *= (x + i) / (i - j);
                }
            }
            y += product;
        }
    }
    return y;
}

void inputParameters(int &n, double &a, double &b, double &h, char &save_choice) {
    cout << "Enter value n: ";
    cin >> n; checkValidInput();

    cout << "Enter interval start a: ";
    cin >> a; checkValidInput();

    cout << "Enter interval end b: ";
    cin >> b; checkValidInput();

    cout << "Enter step h: ";
    cin >> h; checkValidInput();

    cout << "Save results to a file? (y/n): ";
    cin >> save_choice; checkValidInput();
}

void processAndOutputResults(int n, double a, double b, double h, char save_choice) {
    ofstream fout;
    bool saveToFile = (save_choice == 'y' || save_choice == 'Y');

    if (saveToFile) {
        fout.open("results.txt");
        if (!fout.is_open()) {
            cout << "Error opening file" << endl;
            return;
        }
        fout << "x\t\ty\n";
    }

    cout << "Calculation results:\n";
    cout << "x\t\ty\n";

    for (double x = a; x <= b + 1e-9; x += h) {
        double y = calculateY(x, n);
        cout << x << "\t\t" << y << endl;
        if (saveToFile) {
            fout << x << "\t\t" << y << endl;
        }
    }

    if (saveToFile) {
        fout.close();
        cout << "Data successfully written to 'results.txt'" << endl;
    }
}
// функція findMinMax переглядає усі результати, знаходить найменше та найбільше значення у і показує,
// при якому саме х вони вийшли.
void findMinMax(int n, double a, double b, double h) {
    double minX = a, maxX = a;
    double minY = calculateY(a, n);
    double maxY = minY;

    for (double x = a + h; x <= b + 1e-9; x += h) {
        double y = calculateY(x, n);
        if (y < minY) {
            minY = y;
            minX = x;
        }
        if (y > maxY) {
            maxY = y;
            maxX = x;
        }
    }

    cout << "Minimum value: y(" << minX << ") = " << minY << endl;
    cout << "Maximum value: y(" << maxX << ") = " << maxY << endl;
}

int main() {
    int n;
    double a, b, h;
    char save_choice;

    try {
        inputParameters(n, a, b, h, save_choice);
        checkValidParams(n, a, b, h);
        processAndOutputResults(n, a, b, h, save_choice);
        findMinMax(n, a, b, h);
    }
    catch (const char* ex) {
        cout << ex << endl;
        return -1;
    }
    catch (...) {
        cout << "Unknown error" << endl;
        return -2;
    }

    return 0;
} // test branch commit
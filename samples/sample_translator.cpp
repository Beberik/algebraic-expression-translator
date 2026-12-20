#include "translator.h"
#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <string>
using namespace std;

string generateRandomEquation(int stepsToRun, int delta = 100)
{
    string fakeInput = "";
    std::random_device rd;
    std::mt19937 gen(rd());

    uniform_int_distribution<> dist(1, 13);

    const char signs[] = { '+', '-', '*', '/'};
    bool prevS = true;
    for (int i = 0; i < stepsToRun; ++i) {
        int r = dist(gen);

        if (r < 10 || prevS || i == stepsToRun - 1) {
            // случайная цифра
            int rc = r % 10;
            if (rc == 0) rc = 1;
            cout << rc;
            fakeInput += to_string(rc);
            prevS = false;
        }
        else {
            // случайный знак
            cout << signs[r - 10];
            fakeInput += signs[r-10];
            prevS = true;
        }
        cout << flush;

        this_thread::sleep_for(chrono::milliseconds(delta));
    }
    cout << '\n';
    return fakeInput;
}
int main() {
    cout << "Expression (only + - * / and brackets):\n";
    // заменить на false для ручной проверки
    while (true) {
        Translator translator(generateRandomEquation(20, 200));
        try {
            cout << "Result: " << translator.calculate() << '\n';
        }
        catch (const exception& error) {
            cerr << "Error: " << error.what() << '\n';
        }
    }
    while (true) {
        string expression;
        if (!getline(cin, expression)) return 1;
        Translator translator(expression);
        try {
            cout << "Result: " << translator.calculate() << '\n';
        }
        catch (const exception& error) {
            cerr << "Error: " << error.what() << '\n';
        }
    }
}



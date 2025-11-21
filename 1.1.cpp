#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
using namespace std;

bool checkValidParams(double a, double b, double h, int n)
{
    if (a > b) return false;
    if (h <= 0) return false;
    if (n <= 0) return false;
    return true;
}

void checkValidInput()
{
    if (cin.fail()) // перевіряє чи кор. ввів не число
    {
        cin.clear(); // очищуємо стан помилки
        throw invalid_argument("Incorrect input");
    }
}

double calculate(double x, int n)
{
    double y = 0.0;

    if (x < 0)
    {
        for (int i = 1; i <= n; i++)
            y += pow(i + x, 2);
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            double prod = 1.0;
            for (int j = 1; j <= n; j++)
                prod *= (x + i) / (i + j);
            y += prod;
        }
    }

    return y;
}


int main()
{
    double a, b, h;
    int n;
    string answer;

    cout << "Enter a, b, h, n: ";
    cin >> a >> b >> h >> n;

    try {
        checkValidInput();
    }
    catch (exception& e) { // ловить помилку: e інформ. про помилку
        cout << e.what() << endl; // повертає текстове повідомлення про помилку
        return 0;
    }

    if (!checkValidParams(a, b, h, n))
    {
        cout << "Wrong parameters" << endl;
        return 0;
    }

    cout << "Save results to file? (yes/no): ";
    cin >> answer;

    ofstream fout;
    bool saveToFile = false;

    if (answer == "yes")
    {
        fout.open("results.txt");
        saveToFile = true;
    }

    cout << "\nResults:\n";

    for (double x = a; x <= b; x += h)
    {
        double y = calculate(x, n);

        cout << "x = " << x << ", y = " << y << endl;

        if (saveToFile)
            fout << "x = " << x << ", y = " << y << endl;
    }

    if (saveToFile)
    {
        fout.close();
        cout << "Results saved to 'results.txt'" << endl;
    }

    return 0;
}
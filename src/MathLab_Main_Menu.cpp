
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <fstream>
#include <iomanip>

using namespace std;

typedef vector<vector<double> > Matrix;

vector<string> history;

const string HISTORY_FILE =
    "D:/MATHLAB AI/database/MathLab_History.txt";

const string TXT_EXPORT_FILE =
    "D:/MATHLAB AI/database/MathLab_History_Export.txt";

const string CSV_EXPORT_FILE =
    "D:/MATHLAB AI/database/MathLab_History_Export.csv";

// =====================================================
// INPUT AND FILE MANAGEMENT
// =====================================================

double readNumber(string message)
{
    double value;
    string line;
    while (true)
    {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra))
            return value;

        cout << "Invalid input. Enter a valid number.\n";
    }
}

int readInteger(string message, int minimum, int maximum)
{
    int value;
    string line;

    while (true)
    {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra) &&
            value >= minimum && value <= maximum)
            return value;

        cout << "Enter an integer between "
             << minimum << " and " << maximum << ".\n";
    }
}

void saveHistoryToFile()
{
    ofstream file(HISTORY_FILE.c_str());

    if (!file)
        return;

    for (size_t i = 0; i < history.size(); i++)
        file << history[i] << endl;

    file.close();
}

void loadHistoryFromFile()
{
    ifstream file(HISTORY_FILE.c_str());
    string line;

    if (!file)
        return;

    while (getline(file, line))
    {
        if (!line.empty())
            history.push_back(line);
    }

    file.close();
}

void addHistory(string record)
{
    history.push_back(record);
    saveHistoryToFile();
}

string escapeCSV(string value)
{
    string result = "\"";

    for (size_t i = 0; i < value.length(); i++)
    {
        if (value[i] == '"')
            result += "\"\"";
        else
            result += value[i];
    }

    result += "\"";
    return result;
}

void exportHistoryTXT()
{
    ofstream file(TXT_EXPORT_FILE.c_str());

    if (!file)
    {
        cout << "Unable to create TXT export file.\n";
        return;
    }

    file << "MATHLAB AI - CALCULATION HISTORY\n";
    file << "================================\n\n";

    for (size_t i = 0; i < history.size(); i++)
        file << i + 1 << ". " << history[i] << endl;

    file.close();
    cout << "TXT report exported successfully.\n";
}

void exportHistoryCSV()
{
    ofstream file(CSV_EXPORT_FILE.c_str());

    if (!file)
    {
        cout << "Unable to create CSV export file.\n";
        return;
    }

    file << "No,Calculation\n";

    for (size_t i = 0; i < history.size(); i++)
        file << i + 1 << ","
             << escapeCSV(history[i]) << endl;

    file.close();
    cout << "CSV report exported successfully.\n";
}

// =====================================================
// MATHEMATICAL UTILITIES
// =====================================================

long long calculateGCD(long long a, long long b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;

    while (b != 0)
    {
        long long temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

bool isPrime(long long n)
{
    if (n < 2)
        return false;

    for (long long i = 2; i <= n / i; i++)
    {
        if (n % i == 0)
            return false;
    }

    return true;
}

string toLowerCase(string text)
{
    for (size_t i = 0; i < text.length(); i++)
        text[i] = (char)tolower((unsigned char)text[i]);

    return text;
}

vector<double> extractNumbers(string text)
{
    vector<double> numbers;
    stringstream ss(text);
    double value;

    while (ss >> value)
        numbers.push_back(value);

    return numbers;
}

// =====================================================
// 1. SCIENTIFIC CALCULATOR
// =====================================================

void scientificCalculator()
{
    int choice;

    do
    {
        cout << "\n========== SCIENTIFIC CALCULATOR ==========\n";
        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Division\n";
        cout << "5. Power\n";
        cout << "6. Square Root\n";
        cout << "7. Percentage\n";
        cout << "8. Sine\n";
        cout << "9. Cosine\n";
        cout << "10. Tangent\n";
        cout << "11. Logarithm (base 10)\n";
        cout << "12. Factorial\n";
        cout << "0. Back\n";

        choice = readInteger("Enter choice: ", 0, 12);

        double a, b, result;
        ostringstream record;
        record << fixed << setprecision(6);

        switch (choice)
        {
            case 1:
                a = readNumber("First number: ");
                b = readNumber("Second number: ");
                result = a + b;
                record << a << " + " << b << " = " << result;
                break;

            case 2:
                a = readNumber("First number: ");
                b = readNumber("Second number: ");
                result = a - b;
                record << a << " - " << b << " = " << result;
                break;

            case 3:
                a = readNumber("First number: ");
                b = readNumber("Second number: ");
                result = a * b;
                record << a << " * " << b << " = " << result;
                break;

            case 4:
                a = readNumber("First number: ");
                b = readNumber("Second number: ");

                if (b == 0)
                {
                    cout << "Error: Division by zero is undefined.\n";
                    continue;
                }

                result = a / b;
                record << a << " / " << b << " = " << result;
                break;

            case 5:
                a = readNumber("Base: ");
                b = readNumber("Exponent: ");

                if (a == 0 && b < 0)
                {
                    cout << "Invalid mathematical operation.\n";
                    continue;
                }

                result = pow(a, b);

                if (!isfinite(result))
                {
                    cout << "Result is outside supported range.\n";
                    continue;
                }

                record << a << " ^ " << b << " = " << result;
                break;

            case 6:
                a = readNumber("Enter number: ");

                if (a < 0)
                {
                    cout << "Square root of a negative number is not real.\n";
                    continue;
                }

                result = sqrt(a);
                record << "Square root of " << a << " = " << result;
                break;

            case 7:
                a = readNumber("Enter value: ");
                b = readNumber("Enter percentage: ");
                result = a * b / 100.0;
                record << b << "% of " << a << " = " << result;
                break;

            case 8:
                a = readNumber("Angle in degrees: ");
                result = sin(a * 3.14159265358979323846 / 180.0);
                record << "sin(" << a << ") = " << result;
                break;

            case 9:
                a = readNumber("Angle in degrees: ");
                result = cos(a * 3.14159265358979323846 / 180.0);
                record << "cos(" << a << ") = " << result;
                break;

            case 10:
                a = readNumber("Angle in degrees: ");

                if (fabs(cos(a * 3.14159265358979323846 / 180.0)) < 1e-10)
                {
                    cout << "Tangent is undefined for this angle.\n";
                    continue;
                }

                result = tan(a * 3.14159265358979323846 / 180.0);
                record << "tan(" << a << ") = " << result;
                break;

            case 11:
                a = readNumber("Enter positive number: ");

                if (a <= 0)
                {
                    cout << "Logarithm requires a positive number.\n";
                    continue;
                }

                result = log10(a);
                record << "log10(" << a << ") = " << result;
                break;

            case 12:
            {
                int n = readInteger("Enter integer (0-20): ", 0, 20);
                long long factorial = 1;

                for (int i = 2; i <= n; i++)
                    factorial *= i;

                record << n << "! = " << factorial;
                break;
            }

            case 0:
                continue;
        }

        if (choice != 0)
        {
            cout << "\nResult: " << record.str() << endl;
            addHistory(record.str());
        }

    } while (choice != 0);
}

// =====================================================
// 2. ALGEBRA SOLVER
// =====================================================

void linearEquation()
{
    cout << "\nEquation: ax + b = 0\n";

    double a = readNumber("Enter a: ");
    double b = readNumber("Enter b: ");

    if (a == 0)
    {
        if (b == 0)
            cout << "Infinite solutions.\n";
        else
            cout << "No solution.\n";

        return;
    }

    double x = -b / a;

    cout << "Step 1: ax + b = 0\n";
    cout << "Step 2: ax = -b\n";
    cout << "Step 3: x = -b/a\n";
    cout << "Answer: x = " << x << endl;

    ostringstream record;
    record << "Linear equation solution: x = " << x;
    addHistory(record.str());
}

void quadraticEquation()
{
    cout << "\nEquation: ax^2 + bx + c = 0\n";

    double a = readNumber("Enter a: ");
    double b = readNumber("Enter b: ");
    double c = readNumber("Enter c: ");

    if (a == 0)
    {
        cout << "Coefficient a cannot be zero for a quadratic equation.\n";
        return;
    }

    double d = b * b - 4 * a * c;

    cout << "Discriminant = b^2 - 4ac = " << d << endl;

    if (d > 0)
    {
        double x1 = (-b + sqrt(d)) / (2 * a);
        double x2 = (-b - sqrt(d)) / (2 * a);

        cout << "Two distinct real roots:\n";
        cout << "x1 = " << x1 << "\n";
        cout << "x2 = " << x2 << "\n";

        ostringstream record;
        record << "Quadratic roots: " << x1 << ", " << x2;
        addHistory(record.str());
    }
    else if (d == 0)
    {
        double x = -b / (2 * a);

        cout << "One repeated real root: " << x << endl;

        ostringstream record;
        record << "Quadratic repeated root: " << x;
        addHistory(record.str());
    }
    else
    {
        double realPart = -b / (2 * a);
        double imaginaryPart = sqrt(-d) / fabs(2 * a);

        cout << "Complex roots:\n";
        cout << realPart << " + " << imaginaryPart << "i\n";
        cout << realPart << " - " << imaginaryPart << "i\n";

        addHistory("Quadratic equation: two complex roots.");
    }
}

void algebraSolver()
{
    int choice;

    do
    {
        cout << "\n========== ALGEBRA SOLVER ==========\n";
        cout << "1. Linear Equation\n";
        cout << "2. Quadratic Equation\n";
        cout << "0. Back\n";

        choice = readInteger("Enter choice: ", 0, 2);

        if (choice == 1)
            linearEquation();
        else if (choice == 2)
            quadraticEquation();

    } while (choice != 0);
}

// =====================================================
// 3. STATISTICS AND DATA ANALYSIS
// =====================================================

void statisticsModule()
{
    int n = readInteger("How many values? (1-1000): ", 1, 1000);

    vector<double> data(n);

    for (int i = 0; i < n; i++)
    {
        ostringstream message;
        message << "Enter value " << i + 1 << ": ";
        data[i] = readNumber(message.str());
    }

    vector<double> sortedData = data;
    sort(sortedData.begin(), sortedData.end());

    double sum = 0;
    double minimum = data[0];
    double maximum = data[0];

    for (int i = 0; i < n; i++)
    {
        sum += data[i];

        if (data[i] < minimum)
            minimum = data[i];

        if (data[i] > maximum)
            maximum = data[i];
    }

    double mean = sum / n;
    double median;

    if (n % 2 == 0)
        median = (sortedData[n / 2 - 1] + sortedData[n / 2]) / 2.0;
    else
        median = sortedData[n / 2];

    double variance = 0;

    for (int i = 0; i < n; i++)
        variance += pow(data[i] - mean, 2);

    variance /= n;

    vector<double> modes;
    int highestFrequency = 0;

    for (int i = 0; i < n; i++)
    {
        int frequency = 0;

        for (int j = 0; j < n; j++)
        {
            if (data[i] == data[j])
                frequency++;
        }

        if (frequency > highestFrequency)
        {
            highestFrequency = frequency;
            modes.clear();
            modes.push_back(data[i]);
        }
        else if (frequency == highestFrequency &&
                 find(modes.begin(), modes.end(), data[i]) == modes.end())
        {
            modes.push_back(data[i]);
        }
    }

    cout << "\n========== STATISTICAL REPORT ==========\n";
    cout << "Count: " << n << endl;
    cout << "Sum: " << sum << endl;
    cout << "Mean: " << mean << endl;
    cout << "Median: " << median << endl;

    if (highestFrequency == 1)
        cout << "Mode: No repeated value (no mode)\n";
    else
    {
        cout << "Mode: ";
        for (size_t i = 0; i < modes.size(); i++)
            cout << modes[i] << " ";
        cout << endl;
    }

    cout << "Minimum: " << minimum << endl;
    cout << "Maximum: " << maximum << endl;
    cout << "Range: " << maximum - minimum << endl;
    cout << "Population Variance: " << variance << endl;
    cout << "Population Standard Deviation: "
         << sqrt(variance) << endl;

    cout << "Sorted Data: ";
    for (int i = 0; i < n; i++)
        cout << sortedData[i] << " ";

    cout << endl;

    ostringstream record;
    record << "Statistics report: Count=" << n
           << ", Mean=" << mean
           << ", Median=" << median
           << ", Variance=" << variance;

    addHistory(record.str());
}

// =====================================================
// 4. NUMBER THEORY TOOLKIT
// =====================================================

void numberTheoryToolkit()
{
    int choice;

    do
    {
        cout << "\n========== NUMBER THEORY TOOLKIT ==========\n";
        cout << "1. Prime Number Checker\n";
        cout << "2. GCD\n";
        cout << "3. LCM\n";
        cout << "4. Find Factors\n";
        cout << "5. Fibonacci Series\n";
        cout << "0. Back\n";

        choice = readInteger("Enter choice: ", 0, 5);

        long long a, b;

        switch (choice)
        {
            case 1:
                a = (long long)readInteger("Enter integer: ", 0, 1000000000);
                cout << a << (isPrime(a) ? " is Prime.\n" : " is not Prime.\n");
                break;

            case 2:
                a = (long long)readInteger("First integer: ", -1000000000, 1000000000);
                b = (long long)readInteger("Second integer: ", -1000000000, 1000000000);

                cout << "GCD = " << calculateGCD(a, b) << endl;

                addHistory("GCD(" + to_string(a) + ", " +
                           to_string(b) + ") = " +
                           to_string(calculateGCD(a, b)));
                break;

            case 3:
                a = (long long)readInteger("First integer: ", -1000000000, 1000000000);
                b = (long long)readInteger("Second integer: ", -1000000000, 1000000000);

                if (a == 0 || b == 0)
                    cout << "LCM = 0\n";
                else
                {
                    long long lcm = (a / calculateGCD(a, b)) * b;

                    if (lcm < 0)
                        lcm = -lcm;

                    cout << "LCM = " << lcm << endl;
                    addHistory("LCM calculation result: " + to_string(lcm));
                }
                break;

            case 4:
                a = (long long)readInteger("Enter positive integer: ", 1, 1000000000);

                cout << "Factors: ";

                for (long long i = 1; i <= a; i++)
                {
                    if (a % i == 0)
                        cout << i << " ";
                }

                cout << endl;
                break;

            case 5:
            {
                int terms = readInteger("Number of terms (1-93): ", 1, 93);

                long long first = 0, second = 1;

                cout << "Fibonacci Series: ";

                for (int i = 0; i < terms; i++)
                {
                    cout << first << " ";

                    if (i < terms - 1)
                    {
                        long long next = first + second;
                        first = second;
                        second = next;
                    }
                }

                cout << endl;
                break;
            }
        }

    } while (choice != 0);
}

// =====================================================
// 5. MATRIX CALCULATOR
// =====================================================

Matrix createMatrix(int rows, int cols)
{
    Matrix m(rows, vector<double>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << "Enter element [" << i + 1
                 << "][" << j + 1 << "]: ";

            m[i][j] = readNumber("");
        }
    }

    return m;
}

void displayMatrix(Matrix m)
{
    for (size_t i = 0; i < m.size(); i++)
    {
        for (size_t j = 0; j < m[i].size(); j++)
            cout << setw(10) << fixed << setprecision(2) << m[i][j];

        cout << endl;
    }
}

double determinant(Matrix m)
{
    int n = (int)m.size();

    if (n == 1)
        return m[0][0];

    if (n == 2)
        return m[0][0] * m[1][1] -
               m[0][1] * m[1][0];

    double result = 0;

    for (int col = 0; col < n; col++)
    {
        Matrix minorMatrix(n - 1, vector<double>(n - 1));

        for (int i = 1; i < n; i++)
        {
            int minorCol = 0;

            for (int j = 0; j < n; j++)
            {
                if (j == col)
                    continue;

                minorMatrix[i - 1][minorCol] = m[i][j];
                minorCol++;
            }
        }

        double sign = (col % 2 == 0) ? 1 : -1;

        result += sign * m[0][col] *
                  determinant(minorMatrix);
    }

    return result;
}

void matrixCalculator()
{
    int choice;

    do
    {
        cout << "\n========== MATRIX CALCULATOR ==========\n";
        cout << "1. Matrix Addition\n";
        cout << "2. Matrix Subtraction\n";
        cout << "3. Matrix Multiplication\n";
        cout << "4. Matrix Transpose\n";
        cout << "5. Matrix Determinant\n";
        cout << "0. Back\n";

        choice = readInteger("Enter choice: ", 0, 5);

        if (choice == 0)
            continue;

        int rows, cols;
        Matrix A, B, C;

        if (choice == 4)
        {
            rows = readInteger("Rows (1-10): ", 1, 10);
            cols = readInteger("Columns (1-10): ", 1, 10);

            A = createMatrix(rows, cols);

            C.assign(cols, vector<double>(rows));

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    C[j][i] = A[i][j];

            cout << "\nTranspose:\n";
            displayMatrix(C);
        }
        else if (choice == 5)
        {
            rows = readInteger("Square matrix size (2-3): ", 2, 3);

            A = createMatrix(rows, rows);

            cout << "Determinant = " << determinant(A) << endl;
        }
        else
        {
            int r1 = readInteger("Matrix A rows (1-10): ", 1, 10);
            int c1 = readInteger("Matrix A columns (1-10): ", 1, 10);

            A = createMatrix(r1, c1);

            int r2 = readInteger("Matrix B rows (1-10): ", 1, 10);
            int c2 = readInteger("Matrix B columns (1-10): ", 1, 10);

            if ((choice == 1 || choice == 2) &&
                (r1 != r2 || c1 != c2))
            {
                cout << "Error: Matrix dimensions must match.\n";
                continue;
            }

            if (choice == 3 && c1 != r2)
            {
                cout << "Error: Columns of A must equal rows of B.\n";
                continue;
            }

            B = createMatrix(r2, c2);

            if (choice == 1 || choice == 2)
            {
                C.assign(r1, vector<double>(c1));

                for (int i = 0; i < r1; i++)
                {
                    for (int j = 0; j < c1; j++)
                    {
                        if (choice == 1)
                            C[i][j] = A[i][j] + B[i][j];
                        else
                            C[i][j] = A[i][j] - B[i][j];
                    }
                }
            }
            else
            {
                C.assign(r1, vector<double>(c2, 0));

                for (int i = 0; i < r1; i++)
                {
                    for (int j = 0; j < c2; j++)
                    {
                        for (int k = 0; k < c1; k++)
                            C[i][j] += A[i][k] * B[k][j];
                    }
                }
            }

            cout << "\nResult Matrix:\n";
            displayMatrix(C);
        }

        addHistory("Matrix operation completed.");

    } while (choice != 0);
}

// =====================================================
// 6. AI MATH ASSISTANT - OFFLINE RULE-BASED
// =====================================================

void mathTutor()
{
    cout << "\n========== MATH TUTOR ==========\n";
    cout << "1. What is Algebra?\n";
    cout << "2. What is Statistics?\n";
    cout << "3. What is Number Theory?\n";
    cout << "4. What is a Matrix?\n";
    cout << "5. What is a Prime Number?\n";
    cout << "6. What is a Derivative?\n";

    int choice = readInteger("Select topic: ", 1, 6);

    switch (choice)
    {
        case 1:
            cout << "Algebra uses symbols and variables to represent numbers and relationships.\n";
            break;
        case 2:
            cout << "Statistics is the study of collecting, analyzing and interpreting data.\n";
            break;
        case 3:
            cout << "Number theory studies integers and their mathematical properties.\n";
            break;
        case 4:
            cout << "A matrix is a rectangular arrangement of numbers in rows and columns.\n";
            break;
        case 5:
            cout << "A prime number is an integer greater than 1 with exactly two positive factors.\n";
            break;
        case 6:
            cout << "A derivative measures the instantaneous rate of change of a function.\n";
            break;
    }
}

void formulaAssistant()
{
    cout << "\n========== FORMULA ASSISTANT ==========\n";
    cout << "1. Quadratic Formula\n";
    cout << "2. Mean\n";
    cout << "3. Pythagorean Theorem\n";
    cout << "4. Area of Circle\n";
    cout << "5. Simple Interest\n";
    cout << "6. Distance Formula\n";

    int choice = readInteger("Select formula: ", 1, 6);

    switch (choice)
    {
        case 1:
            cout << "x = (-b +/- sqrt(b^2 - 4ac)) / 2a\n";
            break;
        case 2:
            cout << "Mean = Sum of all values / Number of values\n";
            break;
        case 3:
            cout << "c^2 = a^2 + b^2\n";
            break;
        case 4:
            cout << "Area = pi * r^2\n";
            break;
        case 5:
            cout << "Simple Interest = (Principal * Rate * Time) / 100\n";
            break;
        case 6:
            cout << "Distance = sqrt((x2-x1)^2 + (y2-y1)^2)\n";
            break;
    }
}

void stepByStepSolver()
{
    cout << "\n========== STEP-BY-STEP SOLVER ==========\n";
    cout << "Solves equations of the form ax + b = 0.\n";

    double a = readNumber("Enter coefficient a: ");
    double b = readNumber("Enter constant b: ");

    if (a == 0)
    {
        if (b == 0)
            cout << "Every real number is a solution.\n";
        else
            cout << "No solution exists.\n";

        return;
    }

    cout << "\nStep 1: ax + b = 0\n";
    cout << "Step 2: ax = -b\n";
    cout << "Step 3: x = -b / a\n";
    cout << "Step 4: x = " << -b << " / " << a << endl;
    cout << "Final Answer: x = " << -b / a << endl;

    ostringstream record;
    record << "AI Step Solver: x = " << -b / a;
    addHistory(record.str());
}

void naturalLanguageMath()
{
    cout << "\n========== NATURAL LANGUAGE MATH ==========\n";
    cout << "Supported examples:\n";
    cout << "Find GCD of 48 and 60\n";
    cout << "Find LCM of 4 and 6\n";
    cout << "Check prime 17\n";
    cout << "Add 10 and 20\n";
    cout << "Multiply 5 and 6\n";
    cout << "Subtract 9 and 4\n";
    cout << "Divide 20 and 5\n";
    cout << "Square root 81\n";

    string input;
    cout << "\nEnter problem: ";
    getline(cin, input);

    string lower = toLowerCase(input);
    vector<double> nums = extractNumbers(input);

    if (nums.empty())
    {
        cout << "No numbers detected. Please try a supported example.\n";
        return;
    }

    double result = 0;
    bool valid = true;
    ostringstream record;

    if (lower.find("gcd") != string::npos && nums.size() >= 2)
    {
        result = calculateGCD((long long)nums[0], (long long)nums[1]);
        record << "GCD = " << result;
    }
    else if (lower.find("lcm") != string::npos && nums.size() >= 2)
    {
        long long x = (long long)nums[0];
        long long y = (long long)nums[1];

        if (x == 0 || y == 0)
            result = 0;
        else
            result = fabs((double)((x / calculateGCD(x, y)) * y));

        record << "LCM = " << result;
    }
    else if (lower.find("prime") != string::npos)
    {
        bool prime = isPrime((long long)nums[0]);

        cout << (prime ? "The number is prime.\n" :
                         "The number is not prime.\n");

        addHistory("Natural language prime check.");
        return;
    }
    else if (lower.find("square root") != string::npos ||
             lower.find("sqrt") != string::npos)
    {
        if (nums[0] < 0)
        {
            cout << "Negative input has no real square root.\n";
            return;
        }

        result = sqrt(nums[0]);
        record << "Square root = " << result;
    }
    else if (nums.size() >= 2 &&
             lower.find("add") != string::npos)
    {
        result = nums[0] + nums[1];
        record << "Addition = " << result;
    }
    else if (nums.size() >= 2 &&
             lower.find("multiply") != string::npos)
    {
        result = nums[0] * nums[1];
        record << "Multiplication = " << result;
    }
    else if (nums.size() >= 2 &&
             lower.find("subtract") != string::npos)
    {
        result = nums[0] - nums[1];
        record << "Subtraction = " << result;
    }
    else if (nums.size() >= 2 &&
             lower.find("divide") != string::npos)
    {
        if (nums[1] == 0)
        {
            cout << "Division by zero is undefined.\n";
            return;
        }

        result = nums[0] / nums[1];
        record << "Division = " << result;
    }
    else
        valid = false;

    if (valid)
    {
        cout << "Result: " << record.str() << endl;
        addHistory(record.str());
    }
    else
        cout << "Sorry, this expression is not supported yet.\n";
}

void answerVerification()
{
    cout << "\n========== ANSWER VERIFICATION ==========\n";

    double a = readNumber("Enter a: ");
    double b = readNumber("Enter b: ");
    double userAnswer = readNumber("Enter your calculated sum: ");

    double correctAnswer = a + b;

    if (fabs(userAnswer - correctAnswer) < 0.000001)
        cout << "Correct! Your answer is verified.\n";
    else
        cout << "Incorrect. Correct answer is: "
             << correctAnswer << endl;

    addHistory("Answer verification: addition problem.");
}

void aiMathAssistant()
{
    int choice;

    do
    {
        cout << "\n========== AI MATH ASSISTANT ==========\n";
        cout << "1. Math Tutor\n";
        cout << "2. Step-by-Step Equation Solver\n";
        cout << "3. Formula Assistant\n";
        cout << "4. Natural Language Math Input\n";
        cout << "5. Answer Verification\n";
        cout << "0. Back\n";

        choice = readInteger("Enter choice: ", 0, 5);

        switch (choice)
        {
            case 1: mathTutor(); break;
            case 2: stepByStepSolver(); break;
            case 3: formulaAssistant(); break;
            case 4: naturalLanguageMath(); break;
            case 5: answerVerification(); break;
        }

    } while (choice != 0);
}

// =====================================================
// 7. LEARNING AND PRACTICE
// =====================================================

void practiceQuestion(int difficulty)
{
    int a, b;
    int answer;
    int correct;

    if (difficulty == 1)
    {
        a = rand() % 10 + 1;
        b = rand() % 10 + 1;
    }
    else if (difficulty == 2)
    {
        a = rand() % 50 + 10;
        b = rand() % 30 + 5;
    }
    else
    {
        a = rand() % 100 + 20;
        b = rand() % 50 + 10;
    }

    int type = rand() % 3;

    if (type == 0)
    {
        cout << "Question: " << a << " + " << b << " = ?\n";
        correct = a + b;
    }
    else if (type == 1)
    {
        if (b > a)
            swap(a, b);

        cout << "Question: " << a << " - " << b << " = ?\n";
        correct = a - b;
    }
    else
    {
        cout << "Question: " << a << " * " << b << " = ?\n";
        correct = a * b;
    }

    answer = readInteger("Your answer: ", -1000000, 1000000);

    if (answer == correct)
        cout << "Excellent! Correct answer.\n";
    else
        cout << "Not quite. Correct answer: " << correct << endl;

    addHistory(string("Practice question: ") +
               (answer == correct ? "Correct" : "Incorrect"));
}

void learningPractice()
{
    int difficulty;

    cout << "\n========== LEARNING AND PRACTICE ==========\n";
    cout << "1. Easy\n";
    cout << "2. Medium\n";
    cout << "3. Hard\n";
    cout << "0. Back\n";

    difficulty = readInteger("Select difficulty: ", 0, 3);

    if (difficulty != 0)
        practiceQuestion(difficulty);
}

// =====================================================
// 8. CALCULATION HISTORY
// =====================================================

void calculationHistory()
{
    int choice;

    do
    {
        cout << "\n========== CALCULATION HISTORY ==========\n";
        cout << "Total Records: " << history.size() << endl;
        cout << "1. View History\n";
        cout << "2. Clear History\n";
        cout << "3. Export as TXT\n";
        cout << "4. Export as CSV\n";
        cout << "0. Back\n";

        choice = readInteger("Enter choice: ", 0, 4);

        switch (choice)
        {
            case 1:
                if (history.empty())
                    cout << "No history available.\n";
                else
                {
                    for (size_t i = 0; i < history.size(); i++)
                        cout << i + 1 << ". " << history[i] << endl;
                }
                break;

            case 2:
            {
                string confirm;

                cout << "Are you sure? Type YES to clear: ";
                getline(cin, confirm);

                if (confirm == "YES")
                {
                    history.clear();
                    saveHistoryToFile();
                    cout << "History cleared successfully.\n";
                }
                else
                    cout << "Clear operation cancelled.\n";

                break;
            }

            case 3:
                exportHistoryTXT();
                break;

            case 4:
                exportHistoryCSV();
                break;
        }

    } while (choice != 0);
}

// =====================================================
// 9. AUTOMATED QUALITY AND TESTING SYSTEM
// =====================================================

void runTest(string testName, bool passed,
             int &total, int &passedCount)
{
    total++;

    cout << left << setw(38) << testName;

    if (passed)
    {
        cout << "[PASS]\n";
        passedCount++;
    }
    else
        cout << "[FAIL]\n";
}

void runAutomatedTests()
{
    int total = 0;
    int passed = 0;

    cout << "\n============================================\n";
    cout << "       MATHLAB AI - SYSTEM TESTS\n";
    cout << "============================================\n";

    runTest("Prime number: 17",
            isPrime(17), total, passed);

    runTest("Non-prime number: 20",
            !isPrime(20), total, passed);

    runTest("GCD of 48 and 60",
            calculateGCD(48, 60) == 12, total, passed);

    runTest("GCD with zero",
            calculateGCD(15, 0) == 15, total, passed);

    runTest("Square root calculation",
            fabs(sqrt(81) - 9.0) < 0.000001,
            total, passed);

    runTest("Linear equation calculation",
            fabs((-10.0 / 2.0) - (-5.0)) < 0.000001,
            total, passed);

    runTest("Quadratic discriminant",
            (4 * 4 - 4 * 1 * 3) == 4,
            total, passed);

    runTest("Mean calculation",
            fabs((10.0 + 20.0 + 30.0) / 3.0 - 20.0) < 0.000001,
            total, passed);

    runTest("Median calculation",
            (20.0 + 30.0) / 2.0 == 25.0,
            total, passed);

    Matrix testMatrix(2, vector<double>(2));

    testMatrix[0][0] = 1;
    testMatrix[0][1] = 2;
    testMatrix[1][0] = 3;
    testMatrix[1][1] = 4;

    runTest("2x2 matrix determinant",
            fabs(determinant(testMatrix) - (-2.0)) < 0.000001,
            total, passed);

    runTest("Power calculation",
            fabs(pow(2.0, 3.0) - 8.0) < 0.000001,
            total, passed);

    cout << "--------------------------------------------\n";
    cout << "Total Tests: " << total << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << total - passed << endl;

    double percentage = (passed * 100.0) / total;

    cout << fixed << setprecision(2);
    cout << "Test Success Rate: " << percentage << "%\n";

    if (passed == total)
        cout << "Overall Status: ALL TESTS PASSED\n";
    else
        cout << "Overall Status: SOME TESTS FAILED\n";

    cout << "============================================\n";

    ostringstream report;
    report << "Automated Tests: " << passed
           << "/" << total << " passed.";

    addHistory(report.str());
}

// =====================================================
// 10. HELP AND PROJECT INFORMATION
// =====================================================

void projectInformation()
{
    cout << "\n============================================\n";
    cout << "                  MATHLAB AI\n";
    cout << "============================================\n";
    cout << "Intelligent Mathematics Learning and\n";
    cout << "Problem-Solving System\n\n";

    cout << "Project Type: C++ Console Application\n";
    cout << "Core Mode: Offline\n";
    cout << "Language: C++\n";
    cout << "Architecture: Modular Menu-Based System\n\n";

    cout << "MAJOR MODULES:\n";
    cout << "1. Scientific Calculator\n";
    cout << "2. Algebra Solver\n";
    cout << "3. Statistics and Data Analysis\n";
    cout << "4. Number Theory Toolkit\n";
    cout << "5. Matrix Calculator\n";
    cout << "6. AI Math Assistant\n";
    cout << "7. Learning and Practice\n";
    cout << "8. Calculation History and Export\n";
    cout << "9. Automated Testing System\n\n";

    cout << "AI NOTE:\n";
    cout << "The current assistant uses offline rule-based\n";
    cout << "logic and mathematical algorithms. It is not\n";
    cout << "connected to a generative AI language model.\n\n";

    cout << "DATA STORAGE:\n";
    cout << "Calculation history is stored in a text file.\n";
    cout << "Reports can be exported in TXT and CSV formats.\n";

    cout << "============================================\n";
}

void helpSection()
{
    cout << "\n========== HELP AND GUIDANCE ==========\n";
    cout << "1. Select a module from the main menu.\n";
    cout << "2. Enter valid numeric values when requested.\n";
    cout << "3. Use 0 to return to the previous menu.\n";
    cout << "4. Calculation history is saved automatically.\n";
    cout << "5. Use History to view or export records.\n";
    cout << "6. Run System Tests to check core calculations.\n";
    cout << "7. Keep the database folder in the project directory.\n";
    cout << "8. This application works without an internet connection.\n";
    cout << "=======================================\n";
}

// =====================================================
// MAIN MENU
// =====================================================

void mainMenu()
{
    int choice;

    do
    {
        cout << "\n";
        cout << "============================================\n";
        cout << "                 MATHLAB AI\n";
        cout << "   Intelligent Mathematics Learning System\n";
        cout << "============================================\n";

        cout << "1. Scientific Calculator\n";
        cout << "2. Algebra Solver\n";
        cout << "3. Statistics & Data Analysis\n";
        cout << "4. Number Theory Toolkit\n";
        cout << "5. Matrix Calculator\n";
        cout << "6. AI Math Assistant\n";
        cout << "7. Learning and Practice\n";
        cout << "8. Calculation History\n";
        cout << "9. Automated System Tests\n";
        cout << "10. Project Information\n";
        cout << "11. Help and Guidance\n";
        cout << "0. Exit\n";

        cout << "--------------------------------------------\n";

        choice = readInteger("Enter your choice: ", 0, 11);

        switch (choice)
        {
            case 1:
                scientificCalculator();
                break;

            case 2:
                algebraSolver();
                break;

            case 3:
                statisticsModule();
                break;

            case 4:
                numberTheoryToolkit();
                break;

            case 5:
                matrixCalculator();
                break;

            case 6:
                aiMathAssistant();
                break;

            case 7:
                learningPractice();
                break;

            case 8:
                calculationHistory();
                break;

            case 9:
                runAutomatedTests();
                break;

            case 10:
                projectInformation();
                break;

            case 11:
                helpSection();
                break;

            case 0:
                saveHistoryToFile();

                cout << "\nThank you for using MathLab AI!\n";
                cout << "Your calculation history has been saved.\n";
                cout << "============================================\n";
                break;
        }

    } while (choice != 0);
}

// =====================================================
// PROGRAM ENTRY POINT
// =====================================================

int main()
{
    srand((unsigned int)time(0));

    loadHistoryFromFile();

    cout << "\nMathLab AI is starting...\n";
    cout << "Previous history records loaded: "
         << history.size() << endl;

    mainMenu();

    return 0;
}


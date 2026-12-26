# MathLab AI
### Intelligent Mathematics Learning & Problem-Solving System

**An Interactive Mathematical Computing and Learning System**

## 1. Project Overview

MathLab AI is a modular, offline C++ console application designed to support mathematical calculations, problem-solving, learning, and practice.

The system combines mathematical algorithms, interactive learning tools, calculation history, report export, and automated testing in one application.

## 2. Main Features

1. **Scientific Calculator**
   - Basic arithmetic operations
   - Power and square root
   - Percentage calculations
   - Trigonometric functions
   - Logarithms and factorials

2. **Algebra Solver**
   - Linear equations
   - Quadratic equations
   - Discriminant calculation
   - Real and complex roots

3. **Statistics & Data Analysis**
   - Mean, median, and mode
   - Minimum and maximum
   - Range
   - Population variance and standard deviation
   - Sorted datasets

4. **Number Theory Toolkit**
   - Prime number checking
   - Greatest Common Divisor (GCD)
   - Least Common Multiple (LCM)
   - Factor calculation
   - Fibonacci sequence

5. **Matrix Calculator**
   - Matrix addition and subtraction
   - Matrix multiplication
   - Matrix transpose
   - Determinant calculation

6. **AI Math Assistant**
   - Mathematical learning assistant
   - Step-by-step equation solving
   - Formula reference
   - Natural-language mathematical input
   - Answer verification

7. **Learning & Practice**
   - Easy, Medium, and Hard difficulty levels
   - Random mathematical questions
   - Instant answer feedback

8. **Calculation History**
   - Automatic history storage
   - View previous calculations
   - Clear history
   - Export reports to TXT and CSV

9. **Automated Testing**
   - Mathematical function tests
   - Prime and GCD validation
   - Algebra and statistics tests
   - Matrix determinant tests
   - Pass/Fail test report

## 3. Technologies Used

- Programming Language: C++
- Standard Libraries: iostream, vector, string, algorithm, cmath, fstream and others
- Development Environment: Dev-C++
- Data Storage: Text files
- Report Formats: TXT and CSV

## 4. Project Architecture

The application follows a modular, menu-driven architecture.

Each mathematical feature is implemented as a separate module or group of functions. The main menu provides navigation between modules.

## 5. Data Storage

Calculation history is stored locally in a text file.

The application also supports exporting calculation records into:

- TXT reports
- CSV reports

The core application does not require an internet connection.

## 6. AI Approach and Limitations

The current AI Math Assistant uses offline rule-based logic and mathematical algorithms.

It supports selected mathematical queries and provides predefined learning explanations.

It is not currently connected to a generative AI language model or an external AI API.

## 7. Testing

The project includes an automated testing module.

It checks selected mathematical operations, including:

- Prime number validation
- GCD calculations
- Square root calculations
- Algebra-related calculations
- Statistical calculations
- Matrix determinant calculations
- Power calculations

The testing module displays the total number of tests, passed tests, failed tests, and success rate.

## 8. Project Structure

```text
MATHLAB AI/
│
├── src/
│   └── MathLab_Main_Menu.cpp
│
├── include/
├── modules/
├── database/
├── tests/
├── documentation/
├── assets/
└── README.md
```

## 9. How to Run

1. Open `MathLab_Main_Menu.cpp` in Dev-C++.
2. Select a compatible C++ compiler standard.
3. Compile and run the program.
4. Navigate through the main menu.
5. Select option 9 to run automated system tests.

The `database` folder must exist for history storage and report exports.

## 10. Future Improvements

- Integration with a generative AI service
- Graphical user interface
- Advanced mathematical equation solving
- Graph plotting and visualization
- More comprehensive automated tests
- Advanced learning analytics
- Expanded natural-language processing

## 11. Learning Outcomes

This project demonstrates practical application of:

- C++ programming
- Functions and modular programming
- Vectors and data structures
- Mathematical algorithms
- File handling
- Input validation
- Problem-solving
- Software testing
- Menu-driven application design

## 12. Conclusion

MathLab AI demonstrates how programming and mathematical concepts can be combined to develop an interactive educational computing system.

The project aims to make mathematical calculations, learning, and practice more accessible through a single offline application.

---

**Project:** MathLab AI  
**Category:** Educational Software / Mathematical Computing  
**Language:** C++  
**Platform:** Windows Console Application

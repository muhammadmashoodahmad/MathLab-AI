# MathLab AI
### Intelligent Mathematics Learning & Problem-Solving System

**An Interactive Mathematical Computing and Learning System**

## 1. Project Overview

MathLab AI is a modular, offline C++ console application designed to support mathematical calculations, problem-solving, learning, and practice.

The system combines mathematical algorithms, interactive learning tools, calculation history, report export, and automated testing in one application.

## 2. Main Features

1. **Scientific Calculator** — Arithmetic, powers, roots, percentages, trigonometry, logarithms, and factorials.
2. **Algebra Solver** — Linear and quadratic equations, discriminants, and real or complex roots.
3. **Statistics & Data Analysis** — Mean, median, mode, range, variance, standard deviation, and sorted datasets.
4. **Number Theory Toolkit** — Prime checking, GCD, LCM, factors, and Fibonacci sequence.
5. **Matrix Calculator** — Addition, subtraction, multiplication, transpose, and determinant.
6. **AI Math Assistant** — Offline rule-based mathematical assistance, formula reference, selected natural-language queries, and answer verification.
7. **Learning & Practice** — Random mathematical questions with different difficulty levels and instant feedback.
8. **Calculation History** — Local history storage, viewing, clearing, and TXT/CSV export.
9. **Automated Testing** — Built-in mathematical function tests with Pass/Fail results.

## 3. Technologies Used

- Programming Language: C++
- Development Environment: Dev-C++
- Standard Libraries: iostream, vector, string, algorithm, cmath, fstream, and others
- Data Storage: Local text files
- Export Formats: TXT and CSV

## 4. Project Screenshots

### Main Menu
![MathLab AI Main Menu](assets/01_Main_Menu.png)

### Scientific Calculator
![Scientific Calculator](assets/02_Scientific_Calculator.png)

### AI Math Assistant
![AI Math Assistant](assets/03_AI_Math_Assistant.png)

### Automated System Tests
![Automated Tests](assets/04_Automated_Tests.png)

### Calculation History
![Calculation History](assets/05_Calculation_History.png)

## 5. Project Architecture

The application follows a menu-driven architecture. Its mathematical features are implemented through separate functions and logical modules, with navigation provided by the main menu.

## 6. Data Storage

Calculation history is stored locally in a text file. Users can view previous calculations and export records into TXT and CSV formats.

The core application works offline. The database folder must exist for history storage and report exports.

## 7. AI Approach and Limitations

The current AI Math Assistant uses offline rule-based logic and mathematical algorithms.

It supports selected mathematical queries and predefined learning explanations. It is not currently connected to a generative AI model or external AI API.

## 8. Automated Testing

The project includes an internal automated testing module that checks selected mathematical operations, including:

- Prime number validation
- GCD calculations
- Square root calculations
- Algebra-related calculations
- Statistical calculations
- Matrix determinant calculations
- Power calculations

The module reports total tests, passed tests, failed tests, and success rate.

## 9. How to Run

1. Open `src/MathLab_Main_Menu.cpp` in Dev-C++.
2. Select a compatible C++11 or later compiler standard.
3. Compile and run the program.
4. Navigate through the main menu.
5. Select option 9 to run automated system tests.

The `database` folder must exist for history storage and report exports.

## 10. Project Structure

```text
MathLab-AI/
├── assets/
│   ├── 01_Main_Menu.png
│   ├── 02_Scientific_Calculator.png
│   ├── 03_AI_Math_Assistant.png
│   ├── 04_Automated_Tests.png
│   └── 05_Calculation_History.png
├── src/
│   └── MathLab_Main_Menu.cpp
├── Project_Demo_Guide.txt
├── Project_Report.txt
└── README.md
```

## 11. Future Improvements

- Generative AI integration
- Graphical user interface
- Advanced mathematical equation solving
- Graph plotting and visualization
- Expanded automated testing
- Advanced learning analytics
- Improved natural-language processing

## 12. Learning Outcomes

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

## 13. Conclusion

MathLab AI demonstrates how programming and mathematical concepts can be combined to develop an interactive educational computing system.

The project aims to make mathematical calculations, learning, and practice more accessible through a single offline application.

---

**Project:** MathLab AI  
**Category:** Educational Software / Mathematical Computing  
**Language:** C++  
**Platform:** Windows Console Application  
**Status:** Completed Working Prototype

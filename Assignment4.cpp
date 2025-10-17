#include <iostream>
#include <limits>

using namespace std;

// Constants
const int MAX_GRADES = 100;

// Function declarations (as provided in the starter)
void displayGrades(int grades[], int size, int index = 0);
int sumGrades(int grades[], int size);
int countFailing(int grades[], int size);
int findMax(int grades[], int size, int index = 0, int currentMax = -1);

// Internal recursive helpers (not exposed in starter, used by wrappers)
int sumGradesRec(int grades[], int index, int size);
int countFailingRec(int grades[], int index, int size);
int findMaxRec(int grades[], int index, int size, int currentMax);

// Utility
void clearInput();

int main() {
    int grades[MAX_GRADES] = { 0 };
    int gradeCount = 0;

    cout << "******** Welcome to Recursive Grade Analyzer ********\n";

    while (true) {
        cout << "\nPlease choose one of the following operations:\n";
        cout << "1. Enter Grades\n";
        cout << "2. Display Grades\n";
        cout << "3. Calculate Average Grade (using Recursion)\n";
        cout << "4. Count Failing Grades (using Recursion)\n";
        cout << "5. Find Highest Grade (using Recursion)\n";
        cout << "6. Exit\n";
        cout << "-> ";

        int choice;
        if (!(cin >> choice)) {
            clearInput();
            cout << "Invalid input. Please enter a number from 1 to 6.\n";
            continue;
        }

        if (choice == 1) {
            cout << "How many grades do you want to enter? \n-> ";
            int n;
            if (!(cin >> n)) {
                clearInput();
                cout << "Invalid number. Try again.\n";
                continue;
            }
            if (n < 0) {
                cout << "Count cannot be negative.\n";
                continue;
            }
            if (n > MAX_GRADES) {
                cout << "Maximum allowed is " << MAX_GRADES << ". Truncating to " << MAX_GRADES << ".\n";
                n = MAX_GRADES;
            }

            for (int i = 0; i < n; ++i) {
                cout << "Enter grade #" << (i + 1) << ": ";
                int g;
                while (!(cin >> g)) {
                    clearInput();
                    cout << "Please enter an integer grade (0-100). Try again: ";
                }
                grades[i] = g;
            }
            gradeCount = n;
            cout << "Grades successfully saved!\n";
        }
        else if (choice == 2) {
            if (gradeCount == 0) {
                cout << "No grades to display. Enter grades first.\n";
            }
            else {
                cout << "Grades entered:\n-> ";
                displayGrades(grades, gradeCount);
                cout << "\n";
            }
        }
        else if (choice == 3) {
            if (gradeCount == 0) {
                cout << "No grades available. Enter grades first.\n";
            }
            else {
                int sum = sumGrades(grades, gradeCount);
                double avg = static_cast<double>(sum) / static_cast<double>(gradeCount);
                cout.setf(std::ios::fixed);
                cout.precision(2);
                cout << "The average grade is: " << avg << "\n";
                cout.unsetf(std::ios::fixed);
                cout.precision(6);
            }
        }
        else if (choice == 4) {
            if (gradeCount == 0) {
                cout << "No grades available. Enter grades first.\n";
            }
            else {
                int fails = countFailing(grades, gradeCount);
                cout << "Number of failing grades: " << fails << "\n";
            }
        }
        else if (choice == 5) {
            if (gradeCount == 0) {
                cout << "No grades available. Enter grades first.\n";
            }
            else {
                int mx = findMax(grades, gradeCount);
                cout << "Highest grade: " << mx << "\n";
            }
        }
        else if (choice == 6) {
            cout << "Thank you for using Recursive Grade Analyzer!\n";
            break;
        }
        else {
            cout << "Please enter a number from 1 to 6.\n";
        }
    }

    return 0;
}

// ---------------- Recursion implementations ----------------

// Recursively print grades with space separation.
void displayGrades(int grades[], int size, int index) {
    if (index >= size) return;                // base case
    cout << grades[index];                    // visit
    if (index != size - 1) cout << " ";      // spacing (no trailing space at end)
    displayGrades(grades, size, index + 1);   // recurse
}

// Public wrapper: uses a private recursive helper
int sumGrades(int grades[], int size) {
    return sumGradesRec(grades, 0, size);
}

int sumGradesRec(int grades[], int index, int size) {
    if (index >= size) return 0;                      // base case
    return grades[index] + sumGradesRec(grades, index + 1, size);
}

// Public wrapper: uses a private recursive helper
int countFailing(int grades[], int size) {
    return countFailingRec(grades, 0, size);
}

int countFailingRec(int grades[], int index, int size) {
    if (index >= size) return 0;                      // base case
    int isFail = (grades[index] < 60) ? 1 : 0;
    return isFail + countFailingRec(grades, index + 1, size);
}

// Public wrapper: default args are per starter; defers to helper
int findMax(int grades[], int size, int index, int currentMax) {
    return findMaxRec(grades, index, size, currentMax);
}

int findMaxRec(int grades[], int index, int size, int currentMax) {
    if (index >= size) {
        return currentMax;
    }
    int nextMax = (currentMax < 0) ? grades[index] : std::max(currentMax, grades[index]);
    return findMaxRec(grades, index + 1, size, nextMax);
}

// Clears bad input from the input stream
void clearInput() {
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
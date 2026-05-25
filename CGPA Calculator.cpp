#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Course {
public:
    string name;
    float  marks;
    int    creditHours;
    float  gradePoints;
    string letterGrade;

    Course(string n, float m, int c) : name(n), marks(m), creditHours(c) {
        // Convert marks to grade points
        if      (m >= 90) { gradePoints = 4.0; letterGrade = "A+"; }
        else if (m >= 85) { gradePoints = 4.0; letterGrade = "A";  }
        else if (m >= 80) { gradePoints = 3.7; letterGrade = "A-"; }
        else if (m >= 75) { gradePoints = 3.3; letterGrade = "B+"; }
        else if (m >= 70) { gradePoints = 3.0; letterGrade = "B";  }
        else if (m >= 65) { gradePoints = 2.7; letterGrade = "B-"; }
        else if (m >= 60) { gradePoints = 2.3; letterGrade = "C+"; }
        else if (m >= 55) { gradePoints = 2.0; letterGrade = "C";  }
        else if (m >= 50) { gradePoints = 1.7; letterGrade = "C-"; }
        else if (m >= 45) { gradePoints = 1.0; letterGrade = "D";  }
        else              { gradePoints = 0.0; letterGrade = "F";  }
    }

    float weightedPoints() const {
        return gradePoints * creditHours;
    }
};

class CGPACalculator {
private:
    vector<Course> courses;

public:
    void addCourses() {
        int n;
        cout << "\n  How many courses? ";
        cin >> n;
        cin.ignore();

        for (int i = 0; i < n; i++) {
            string name;
            float  marks;
            int    credits;

            cout << "\n  --- Course " << i + 1 << " ---\n";
            cout << "  Course name  : ";
            getline(cin, name);

            cout << "  Credit hours : ";
            cin >> credits;

            cout << "  Marks (0-100): ";
            cin >> marks;
            cin.ignore();

            if (marks < 0 || marks > 100) {
                cout << "  Invalid marks! Enter between 0 and 100.\n";
                i--; continue;
            }
            if (credits < 1 || credits > 6) {
                cout << "  Invalid credit hours! Enter between 1 and 6.\n";
                i--; continue;
            }

            courses.emplace_back(name, marks, credits);
            cout << "  Grade: " << courses.back().letterGrade
                 << " (" << courses.back().gradePoints << " points)\n";
        }
    }

    void displayResults() {
        if (courses.empty()) {
            cout << "  No courses added yet.\n";
            return;
        }

        float totalWeighted = 0;
        int   totalCredits  = 0;

        cout << "\n  " << string(60, '-') << "\n";
        cout << "  " << left
             << setw(20) << "Course"
             << setw(8)  << "Marks"
             << setw(8)  << "Grade"
             << setw(8)  << "Points"
             << setw(8)  << "Credits"
             << "Weighted\n";
        cout << "  " << string(60, '-') << "\n";

        for (const auto& c : courses) {
            cout << "  " << left
                 << setw(20) << c.name
                 << setw(8)  << fixed << setprecision(1) << c.marks
                 << setw(8)  << c.letterGrade
                 << setw(8)  << fixed << setprecision(1) << c.gradePoints
                 << setw(8)  << c.creditHours
                 << fixed << setprecision(2) << c.weightedPoints() << "\n";

            totalWeighted += c.weightedPoints();
            totalCredits  += c.creditHours;
        }

        cout << "  " << string(60, '-') << "\n";
        cout << "  Total Credits  : " << totalCredits << "\n";
        cout << "  Total Weighted : " << fixed << setprecision(2) << totalWeighted << "\n";

        float cgpa = totalWeighted / totalCredits;

        cout << "\n  ================================\n";
        cout << "  YOUR CGPA : " << fixed << setprecision(2) << cgpa << " / 4.00\n";
        cout << "  ================================\n";

        if      (cgpa >= 3.7) cout << "  Result: Excellent!\n";
        else if (cgpa >= 3.0) cout << "  Result: Very Good!\n";
        else if (cgpa >= 2.0) cout << "  Result: Satisfactory\n";
        else                  cout << "  Result: Needs Improvement\n";
    }

    void clearCourses() {
        courses.clear();
        cout << "  All courses cleared!\n";
    }
};

void showMenu() {
    cout << "\n  ==================================\n";
    cout << "         CGPA CALCULATOR\n";
    cout << "  ==================================\n";
    cout << "  1. Add Courses\n";
    cout << "  2. View CGPA Result\n";
    cout << "  3. Clear All Courses\n";
    cout << "  0. Exit\n";
    cout << "  ==================================\n";
    cout << "  Your choice: ";
}

int main() {
    CGPACalculator calc;
    int choice;

    cout << "\n  Welcome to the CodeAlpha CGPA Calculator!\n";
    cout << "  Just enter your marks (0-100) and credit hours.\n";

    do {
        showMenu();
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Enter a valid number: ";
        }
        switch (choice) {
            case 1: calc.addCourses();    break;
            case 2: calc.displayResults(); break;
            case 3: calc.clearCourses();  break;
            case 0: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "  Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
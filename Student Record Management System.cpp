#include <iostream>
#include <string>
using namespace std;

//Student Structure 
struct Student {
    int roll;
    string name;
    float marks[3];      // marks in 3 subjects
    float total;
    float percentage;
    char grade;
};

const int MAX_STUDENTS = 100;
Student students[MAX_STUDENTS];
int count = 0;   // how many students currently stored

//  Function Declarations 
void showMenu();
void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void displayClassAverage();
void displayTopper();

bool isDuplicateRoll(int roll);
int findStudentIndex(int roll);
bool isValidMarks(float m);
void calculateResult(Student &s);   // computes total, percentage, grade

//  Main 
int main() {
    int choice;

    do {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: displayClassAverage(); break;
            case 7: displayTopper(); break;
            case 8: cout << "Exiting program. Goodbye!\n"; break;
            default: cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 8);

    return 0;
}

// Menu 
void showMenu() {
    cout << "\n---------- Student Record Management System ----------\n";
    cout << "1. Add Student\n";
    cout << "2. View All Students\n";
    cout << "3. Search Student by Roll Number\n";
    cout << "4. Update Student Record\n";
    cout << "5. Delete Student Record\n";
    cout << "6. Display Class Average\n";
    cout << "7. Display Top-Scoring Student\n";
    cout << "8. Exit\n";
}

//  check duplicate roll number 
bool isDuplicateRoll(int roll) {
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) return true;
    }
    return false;
}

// find index of a student by roll number
int findStudentIndex(int roll) {
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) return i;
    }
    return -1;   // not found
}

//  validate a single mark (0-100) 
bool isValidMarks(float m) {
    return (m >= 0 && m <= 100);
}

//  calculate total, percentage, grade 
void calculateResult(Student &s) {
    s.total = s.marks[0] + s.marks[1] + s.marks[2];
    s.percentage = s.total / 3.0f;   // 3 subjects, each out of 100

    if (s.percentage >= 80) s.grade = 'A';
    else if (s.percentage >= 70) s.grade = 'B';
    else if (s.percentage >= 60) s.grade = 'C';
    else if (s.percentage >= 50) s.grade = 'D';
    else s.grade = 'F';
}

//  Add Student 
void addStudent() {
    if (count >= MAX_STUDENTS) {
        cout << "Student list is full!\n";
        return;
    }

    int roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    if (isDuplicateRoll(roll)) {
        cout << "Error: Roll number already exists!\n";
        return;
    }

    Student s;
    s.roll = roll;

    cout << "Enter Name: ";
    cin >> s.name;

    for (int i = 0; i < 3; i++) {
        float m;
        while (true) {
            cout << "Enter Marks in Subject " << (i + 1) << " (0-100): ";
            cin >> m;
            if (isValidMarks(m)) {
                s.marks[i] = m;
                break;
            } else {
                cout << "Invalid marks! Marks must be between 0 and 100.\n";
            }
        }
    }

    calculateResult(s);
    students[count] = s;
    count++;

    cout << "Student added successfully!\n";
}

// 2. View All Students 
void viewAllStudents() {
    if (count == 0) {
        cout << "No student records available.\n";
        return;
    }

    cout << "\nRoll\tName\t\tM1\tM2\tM3\tTotal\t%\tGrade\n";
    for (int i = 0; i < count; i++) {
        Student s = students[i];
        cout << s.roll << "\t" << s.name << "\t\t"
             << s.marks[0] << "\t" << s.marks[1] << "\t" << s.marks[2] << "\t"
             << s.total << "\t" << s.percentage << "\t" << s.grade << endl;
    }
}

// 3. Search Student by Roll Number 
void searchStudent() {
    int roll;
    cout << "Enter Roll Number to search: ";
    cin >> roll;

    int idx = findStudentIndex(roll);
    if (idx == -1) {
        cout << "Student not found.\n";
        return;
    }

    Student s = students[idx];
    cout << "\nRoll: " << s.roll << "\nName: " << s.name
         << "\nMarks: " << s.marks[0] << ", " << s.marks[1] << ", " << s.marks[2]
         << "\nTotal: " << s.total
         << "\nPercentage: " << s.percentage
         << "\nGrade: " << s.grade << endl;
}

//  4. Update Student Record 
void updateStudent() {
    int roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;

    int idx = findStudentIndex(roll);
    if (idx == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Enter new Name: ";
    cin >> students[idx].name;

    for (int i = 0; i < 3; i++) {
        float m;
        while (true) {
            cout << "Enter new Marks in Subject " << (i + 1) << " (0-100): ";
            cin >> m;
            if (isValidMarks(m)) {
                students[idx].marks[i] = m;
                break;
            } else {
                cout << "Invalid marks! Marks must be between 0 and 100.\n";
            }
        }
    }

    calculateResult(students[idx]);
    cout << "Student record updated successfully!\n";
}

//  5. Delete Student Record 
void deleteStudent() {
    int roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    int idx = findStudentIndex(roll);
    if (idx == -1) {
        cout << "Student not found.\n";
        return;
    }

    // shift all students after idx one position back
    for (int i = idx; i < count - 1; i++) {
        students[i] = students[i + 1];
    }
    count--;

    cout << "Student record deleted successfully!\n";
}

// 6. Display Class Average 
void displayClassAverage() {
    if (count == 0) {
        cout << "No student records available.\n";
        return;
    }

    float sum = 0;
    for (int i = 0; i < count; i++) {
        sum += students[i].percentage;
    }

    float average = sum / count;
    cout << "Class Average Percentage: " << average << "%\n";
}

//  7. Display Top-Scoring Student 
void displayTopper() {
    if (count == 0) {
        cout << "No student records available.\n";
        return;
    }

    int topIndex = 0;
    for (int i = 1; i < count; i++) {
        if (students[i].percentage > students[topIndex].percentage) {
            topIndex = i;
        }
    }

    Student s = students[topIndex];
    cout << "\nTop Scoring Student:\n";
    cout << "Roll: " << s.roll << "\nName: " << s.name
         << "\nPercentage: " << s.percentage
         << "\nGrade: " << s.grade << endl;
}
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

struct Student {
    string rollNumber;
    string name;
    int age;
};

Student students[100];
int countStudents = 0;
void loadStudents() {
    countStudents = 0;

    ifstream file("student.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string roll, name, ageStr;

        getline(ss, roll, ',');
        getline(ss, name, ',');
        getline(ss, ageStr, ',');

        students[countStudents].rollNumber = roll;
        students[countStudents].name = name;

        countStudents++;
    }

    file.close();
}
void saveStudents() {
    ofstream file("student.txt");

    for (int i = 0; i < countStudents; i++) {
        file << students[i].rollNumber << ","
             << students[i].name << ","
             << students[i].age << endl;
    }

    file.close();
}
void displayStudents() {
    loadStudents();

    cout << "\n--------ALL STUDENTS ---------\n";

    if (countStudents == 0) {
        cout << "\t\t\tNo records found.\n";
        return;
    }

    cout << "Roll Number\tName\tAge\n";
    cout << "-----------------------------------\n";

    for (int i = 0; i < countStudents; i++) {
        cout << students[i].rollNumber << ","
             << students[i].name << ","
             << students[i].age << endl;
    }
}
void searchStudent() {
    loadStudents();

    string roll;
    cout << "\n\t\t\tEnter Roll Number: ";
    cin >> roll;

    bool found = false;

    for (int i = 0; i < countStudents; i++) {
        if (students[i].rollNumber == roll) {
            cout << "\n\t\t\tStudent Found\n";
            cout << "\t\t\tRoll Number: " << students[i].rollNumber << endl;
            cout << "\t\t\tName: " << students[i].name << endl;
            cout << "\t\t\tAge: " << students[i].age << endl;

            found = true;
            break;
        }
    }

    if (!found)
        cout << "\t\t\tStudent not found.\n";
}
void updateStudent() {
    loadStudents();

    string roll;
    cout << "\n\t\t\tEnter Roll Number to update: ";
    cin >> roll;

    bool found = false;

    for (int i = 0; i < countStudents; i++) {
        if (students[i].rollNumber == roll) {

            cout << "\t\t\tCurrent Name: " << students[i].name << endl;
            cout << "\t\t\tCurrent Age: " << students[i].age << endl;

            cout << "\t\t\tEnter New Name: ";
            cin >> students[i].name;

            cout << "\t\t\tEnter New Age: ";
            cin >> students[i].age;

            found = true;
            break;
        }
    }

    if (found) {
        saveStudents();
        cout << "\t\t\tStudent updated successfully.\n";
    } else {
        cout << "\t\t\tStudent not found.\n";
    }
}
void deleteStudent() {
    loadStudents();

    string roll;
    cout << "\n\t\t\tEnter Roll Number to delete: ";
    cin >> roll;

    bool found = false;

    for (int i = 0; i < countStudents; i++) {
        if (students[i].rollNumber == roll) {

            for (int j = i; j < countStudents - 1; j++) {
                students[j] = students[j + 1];
            }

            countStudents--;
            found = true;
            break;
        }
    }

    if (found) {
        saveStudents();
        cout << "\t\t\tStudent deleted successfully.\n";
    } else {
        cout << "\t\t\tStudent not found.\n";
    }
}

int main() {
    ifstream check("student.txt");

    if (!check) {
        ofstream file("student.txt");

        file << "202312051,lithacynthia,18" << endl;
        file << "202312052,dessama,18" << endl;
        file << "202312053,david,20" << endl;

        file.close();
    }

    check.close();

    int choice;

    do {
        cout<<"\t\t---------------------------------------"<<endl;
        cout << "\t\t\tSTUDENT MANAGEMENT SYSTEM   \n";
         cout<<"\t\t-----------------------------------------"<<endl;
        cout << "\t\t\t1. Display All Students"<<endl;
        cout << "\t\t\t2. Search Student"<<endl;
        cout << "\t\t\t3. Update Student"<<endl;
        cout << "\t\t\t4. Delete Student"<<endl;
        cout << "\t\t\t5. Exit\n"<<endl;
        cout << "\t\t\tEnter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                displayStudents();
                break;

            case 2:
                searchStudent();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "\t\t\tThank you.\n";
                break;

            default:
                cout << "\t\t\tInvalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}

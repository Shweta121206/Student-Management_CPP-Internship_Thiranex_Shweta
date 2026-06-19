#include "Student.h"

int main() {

    int choice;

    do {

        cout << "\n=================================\n";
        cout << " STUDENT MANAGEMENT SYSTEM\n";
        cout << "=================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                Student::addStudent();
                break;

            case 2:
                Student::displayAllStudents();
                break;

            case 3:
                Student::searchStudent();
                break;

            case 4:
                Student::updateStudent();
                break;

            case 5:
                Student::deleteStudent();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice.\n";
        }

    } while(choice != 6);

    return 0;
}

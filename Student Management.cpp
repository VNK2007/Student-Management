#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <iomanip>
#include <limits>
using namespace std;

const char* FILENAME = "students.dat";


struct Student {
    int id;
    char name[50];
    int age;
    char course[30];
    float marks;
};


void printHeader() {
    cout << left
         << setw(8)  << "ID"
         << setw(20) << "Name"
         << setw(6)  << "Age"
         << setw(15) << "Course"
         << setw(8)  << "Marks" << "\n";
    cout << string(57, '-') << "\n";
}

void printRecord(const Student& s) {
    cout << left
         << setw(8)  << s.id
         << setw(20) << s.name
         << setw(6)  << s.age
         << setw(15) << s.course
         << setw(8)  << s.marks << "\n";
}

bool idExists(int id) {
    ifstream file(FILENAME, ios::binary);
    if (!file) return false;
    Student s;
    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) return true;
    }
    return false;
}


void addStudent() {
    Student s;
    cout << "\n--- Add Student ---\n";
    cout << "Enter ID: ";
    cin >> s.id;

    if (idExists(s.id)) {
        cout << "Error: a student with ID " << s.id << " already exists.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Name: ";
    cin.getline(s.name, 50);
    cout << "Enter Age: ";
    cin >> s.age;
    cout << "Enter Course: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(s.course, 30);
    cout << "Enter Marks: ";
    cin >> s.marks;

    ofstream file(FILENAME, ios::binary | ios::app);
    if (!file) {
        cout << "Error: could not open file.\n";
        return;
    }
    file.write(reinterpret_cast<char*>(&s), sizeof(Student));
    file.close();
    cout << "Student added successfully.\n";
}

void displayAll() {
    ifstream file(FILENAME, ios::binary);
    if (!file) {
        cout << "No records found.\n";
        return;
    }
    Student s;
    bool any = false;
    cout << "\n--- All Students ---\n";
    printHeader();
    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        printRecord(s);
        any = true;
    }
    if (!any) cout << "No records found.\n";
    file.close();
}

bool findStudent(int id, Student& result) {
    ifstream file(FILENAME, ios::binary);
    if (!file) return false;
    Student s;
    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            result = s;
            return true;
        }
    }
    return false;
}

void searchStudent() {
    int id;
    cout << "\n--- Search Student ---\n";
    cout << "Enter ID to search: ";
    cin >> id;

    Student s;
    if (findStudent(id, s)) {
        printHeader();
        printRecord(s);
    } else {
        cout << "Student with ID " << id << " not found.\n";
    }
}

void updateStudent() {
    int id;
    cout << "\n--- Update Student ---\n";
    cout << "Enter ID to update: ";
    cin >> id;

    fstream file(FILENAME, ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "No records found.\n";
        return;
    }

    Student s;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            found = true;
            cout << "Current data:\n";
            printHeader();
            printRecord(s);

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter new Name: ";
            cin.getline(s.name, 50);
            cout << "Enter new Age: ";
            cin >> s.age;
            cout << "Enter new Course: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.getline(s.course, 30);
            cout << "Enter new Marks: ";
            cin >> s.marks;

            
            streampos pos = file.tellg();
            pos -= static_cast<streamoff>(sizeof(Student));
            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&s), sizeof(Student));
            cout << "Student updated successfully.\n";
            break;
        }
    }
    if (!found) cout << "Student with ID " << id << " not found.\n";
    file.close();
}

void deleteStudent() {
    int id;
    cout << "\n--- Delete Student ---\n";
    cout << "Enter ID to delete: ";
    cin >> id;

    ifstream inFile(FILENAME, ios::binary);
    if (!inFile) {
        cout << "No records found.\n";
        return;
    }
    ofstream tempFile("temp.dat", ios::binary);

    Student s;
    bool found = false;
    while (inFile.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            found = true;
            continue; 
        }
        tempFile.write(reinterpret_cast<char*>(&s), sizeof(Student));
    }
    inFile.close();
    tempFile.close();

    remove(FILENAME);
    rename("temp.dat", FILENAME);

    if (found) cout << "Student deleted successfully.\n";
    else cout << "Student with ID " << id << " not found.\n";
}

// ---- Menu ----
void showMenu() {
    cout << "\n========= Student Management System =========\n";
    cout << "1. Add Student\n";
    cout << "2. Display All Students\n";
    cout << "3. Search Student\n";
    cout << "4. Update Student\n";
    cout << "5. Delete Student\n";
    cout << "6. Exit\n";
    cout << "===============================================\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting... Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);
    return 0;
}
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

class Student {
private:
    int roll;
    string name;
    vector<int> marks;
    int total;
    float percentage;

public:
    void input() {
        marks.clear();
        cout << "\nEnter Roll Number: ";
        cin >> roll;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter marks of 5 subjects:\n";
        int m;
        total = 0;
        for (int i = 0; i < 5; i++) {
            cout << "Subject " << i + 1 << ": ";
            cin >> m;
            marks.push_back(m);
            total += m;
        }
        percentage = total / 5.0;
    }

    void display() const {
        cout << left << setw(10) << roll
             << setw(20) << name
             << setw(10) << total
             << setw(10) << fixed << setprecision(2) << percentage << "%\n";
    }

    int getRoll() const { return roll; }

    void saveToCSV(ofstream &file) const {
        file << roll << "," << name;
        for (int m : marks) file << "," << m;
        file << "," << total << "," << percentage << "\n";
    }
};

class ResultSystem {
private:
    vector<Student> students;

public:
    void addStudent() {
        Student s;
        s.input();
        students.push_back(s);
        cout << "\nStudent Record Added Successfully\n";
    }

    void viewAll() {
        if (students.empty()) {
            cout << "\nNo Records Available\n";
            return;
        }

        cout << "\nAll Student Records\n";
        cout << left << setw(10) << "Roll"
             << setw(20) << "Name"
             << setw(10) << "Total"
             << setw(10) << "Percent\n";
        cout << "----------------------------------------------\n";

        for (const auto &s : students) s.display();
    }

    void searchStudent() {
        if (students.empty()) {
            cout << "\nNo Records Available\n";
            return;
        }

        int r;
        cout << "\nEnter Roll Number to Search: ";
        cin >> r;

        for (const auto &s : students) {
            if (s.getRoll() == r) {
                cout << "\nStudent Found\n";
                cout << left << setw(10) << "Roll"
                     << setw(20) << "Name"
                     << setw(10) << "Total"
                     << setw(10) << "Percent\n";
                s.display();
                return;
            }
        }
        cout << "\nStudent Not Found\n";
    }

    void saveToCSV() {
        ofstream file("students.csv", ios::app);
        if (!file) {
            cout << "Error writing file\n";
            return;
        }
        for (const auto &s : students) s.saveToCSV(file);
        file.close();
        cout << "\nRecords Saved to students.csv\n";
    }
};

int main() {
    ResultSystem rs;
    int choice;

    do {
        cout << "\nStudent Result Management System\n";
        cout << "1. Add Student Record\n";
        cout << "2. View All Records\n";
        cout << "3. Search Student by Roll No\n";
        cout << "4. Save All Records to CSV\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: rs.addStudent(); break;
            case 2: rs.viewAll(); break;
            case 3: rs.searchStudent(); break;
            case 4: rs.saveToCSV(); break;
            case 5: cout << "\nExiting...\n"; break;
            default: cout << "\nInvalid Choice\n";
        }

    } while (choice != 5);

    return 0;
}
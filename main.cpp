#include <bits/stdc++.h>
#include <conio.h>
using namespace std;

// -------------------------------------------------------------
//                PASSWORD INPUT (HIDDEN)
// -------------------------------------------------------------
string getHiddenPassword() {
    string pass = "";
    char ch;

    while (true) {
        ch = getch();

        if (ch == 13) {   // ENTER KEY
            cout << endl;
            break;
        }
        else if (ch == 8) {  // BACKSPACE
            if (!pass.empty()) {
                cout << "\b \b";
                pass.pop_back();
            }
        }
        else {
            pass.push_back(ch);
            cout << "*";
        }
    }
    return pass;
}

// -------------------------------------------------------------
//                USER LOGIN & REGISTRATION SYSTEM
// -------------------------------------------------------------
const string USER_FILE = "users.txt";

// Check login
bool loginUser() {
    string username, password;

    cout << "\n----------- LOGIN -----------\n";
    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    password = getHiddenPassword();

    ifstream fin(USER_FILE);
    string u, p;

    while (fin >> u >> p) {
        if (u == username && p == password) {
            cout << "\nLogin Successful!\n";
            return true;
        }
    }

    cout << "\nInvalid username or password!\n";
    return false;
}

// Register new user
void registerUser() {
    string username, password;

    cout << "\n----------- REGISTER NEW USER -----------\n";
    cout << "Choose Username: ";
    cin >> username;

    cout << "Choose Password: ";
    password = getHiddenPassword();

    ofstream fout(USER_FILE, ios::app);
    fout << username << " " << password << "\n";

    cout << "\nUser Registered Successfully!\n";
}


// -------------------------------------------------------------
//                STUDENT CLASS (YOUR ORIGINAL CODE)
// -------------------------------------------------------------
class Student {
private:
    int roll;
    string name;
    vector<int> marks;
    int total;
    double average;
    string grade;

public:
    Student() {
        marks.assign(6, 0);
        total = 0;
        average = 0.0;
        grade = "";
        roll = 0;
    }

    int getRoll() const { return roll; }
    string getName() const { return name; }
    vector<int> getMarks() const { return marks; }
    int getTotal() const { return total; }
    double getAverage() const { return average; }
    string getGrade() const { return grade; }

    string calculateGrade(double avg) {
        if (avg >= 90) return "A+";
        if (avg >= 80) return "A";
        if (avg >= 70) return "B";
        if (avg >= 60) return "C";
        if (avg >= 50) return "D";
        return "F";
    }

    void input(const vector<string>& SUBJECTS) {
        cout << "Enter roll number: ";
        cin >> roll;
        cin.ignore();
        cout << "Enter student name: ";
        getline(cin, name);

        marks.assign(SUBJECTS.size(), 0);
        total = 0;

        for (int i = 0; i < SUBJECTS.size(); i++) {
            int m;
            while (true) {
                cout << "Enter marks in " << SUBJECTS[i] << " (0-100): ";
                if (cin >> m && m >= 0 && m <= 100) break;
                cout << "Invalid input. Try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
            marks[i] = m;
            total += m;
        }

        average = total / (double)SUBJECTS.size();
        grade = calculateGrade(average);
        cin.ignore();
    }

    void display(const vector<string>& SUBJECTS) const {
        cout << "-----------------------------\n";
        cout << "Roll: " << roll << "\n";
        cout << "Name: " << name << "\n";
        for (int i = 0; i < SUBJECTS.size(); i++) {
            cout << SUBJECTS[i] << ": " << marks[i] << "\n";
        }
        cout << "Total: " << total << "\n";
        cout << "Average: " << fixed << setprecision(2) << average << "\n";
        cout << "Grade: " << grade << "\n";
        cout << "-----------------------------\n";
    }

    void writeToFile(ofstream& fout, const vector<string>& SUBJECTS) const {
        fout << "ROLL:" << roll << "\n";
        fout << "NAME:" << name << "\n";
        for (int i = 0; i < SUBJECTS.size(); i++)
            fout << SUBJECTS[i] << ":" << marks[i] << "\n";

        fout << "TOTAL:" << total << "\n";
        fout << "AVERAGE:" << average << "\n";
        fout << "GRADE:" << grade << "\n";
        fout << "-----\n";
    }

    void setData(int r, string n, vector<int> m, int t, double avg, string g) {
        roll = r;
        name = n;
        marks = m;
        total = t;
        average = avg;
        grade = g;
    }
};

// SUBJECT LIST
const vector<string> SUBJECTS = {
    "English","Mathematics","Science","Social Science","Computer","Hindi"
};
const string DATA_FILENAME = "credentials.txt";


// -------------------------------------------------------------
//                FILE LOAD/SAVE - STUDENTS
// -------------------------------------------------------------
vector<Student> loadAllStudents() {
    vector<Student> list;
    ifstream fin(DATA_FILENAME);
    if (!fin) return list;

    string line;
    int roll = 0, total = 0;
    string name = "", grade = "";
    double avg = 0;
    vector<int> marks(6, 0);

    bool inStudent = false;

    while (getline(fin, line)) {
        if (line.rfind("ROLL:", 0) == 0) {
            if (inStudent) {
                Student s;
                s.setData(roll, name, marks, total, avg, grade);
                list.push_back(s);
            }
            inStudent = true;
            roll = stoi(line.substr(5));
            marks.assign(6, 0);
        }
        else if (line.rfind("NAME:", 0) == 0) {
            name = line.substr(5);
        }
        else if (line.rfind("TOTAL:", 0) == 0) {
            total = stoi(line.substr(6));
        }
        else if (line.rfind("AVERAGE:", 0) == 0) {
            avg = stod(line.substr(8));
        }
        else if (line.rfind("GRADE:", 0) == 0) {
            grade = line.substr(6);
        }
        else if (line == "-----") {
            Student s;
            s.setData(roll, name, marks, total, avg, grade);
            list.push_back(s);
            inStudent = false;
        }
        else {
            auto pos = line.find(':');
            if (pos != string::npos) {
                string key = line.substr(0, pos);
                int val = stoi(line.substr(pos + 1));
                for (int i = 0; i < 6; i++)
                    if (SUBJECTS[i] == key)
                        marks[i] = val;
            }
        }
    }

    if (inStudent) {
        Student s;
        s.setData(roll, name, marks, total, avg, grade);
        list.push_back(s);
    }

    return list;
}

void saveAllStudents(const vector<Student>& list) {
    ofstream fout(DATA_FILENAME);
    for (auto& s : list)
        s.writeToFile(fout, SUBJECTS);
}

// -------------------------------------------------------------
//                CRUD OPERATIONS
// -------------------------------------------------------------
void addStudent() {
    Student s;
    s.input(SUBJECTS);

    ofstream fout(DATA_FILENAME, ios::app);
    s.writeToFile(fout, SUBJECTS);

    cout << "Record added.\n";
}

void updateStudent() {
    int r;
    cout << "Enter roll to update: ";
    cin >> r;

    auto list = loadAllStudents();
    bool found = false;

    for (auto& s : list) {
        if (s.getRoll() == r) {
            cout << "Existing Record:\n";
            s.display(SUBJECTS);

            cout << "\nEnter new details:\n";
            s.input(SUBJECTS);

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found!\n";
        return;
    }

    saveAllStudents(list);
    cout << "Record updated.\n";
}

void deleteStudent() {
    int r;
    cout << "Enter roll to delete: ";
    cin >> r;

    auto list = loadAllStudents();
    int oldSize = list.size();

    list.erase(remove_if(list.begin(), list.end(),
        [&](Student s) { return s.getRoll() == r; }), list.end());

    if (list.size() == oldSize) {
        cout << "Student not found!\n";
        return;
    }

    saveAllStudents(list);
    cout << "Record deleted.\n";
}

void showAllRecords() {
    auto list = loadAllStudents();

    if (list.empty()) {
        cout << "No records found.\n";
        return;
    }

    cout << "Total Students: " << list.size() << "\n";

    for (auto& s : list)
        s.display(SUBJECTS);
}

void searchStudent() {
    int r;
    cout << "Enter roll: ";
    cin >> r;

    auto list = loadAllStudents();

    for (auto& s : list)
        if (s.getRoll() == r) {
            s.display(SUBJECTS);
            return;
        }

    cout << "Student not found.\n";
}

// -------------------------------------------------------------
//                MAIN PROGRAM
// -------------------------------------------------------------
int main() {

    int choice;

    while (true) {
        cout << "\n=========================\n";
        cout << "1. Login\n";
        cout << "2. Register New User\n";
        cout << "3. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        if (choice == 1) {
            if (loginUser()) break; // proceed to system
        }
        else if (choice == 2) {
            registerUser();
        }
        else if (choice == 3) {
            cout << "Goodbye!\n";
            return 0;
        }
        else {
            cout << "Invalid option!\n";
        }
    }

    // MAIN SYSTEM MENU
    cout << "\nSTUDENT REPORT CARD SYSTEM\n";

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Add new student\n";
        cout << "2. Show all records\n";
        cout << "3. Search by roll\n";
        cout << "4. Update student\n";
        cout << "5. Delete student\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        int ch;
        cin >> ch;
        cin.ignore();

        switch (ch) {
        case 1: addStudent(); break;
        case 2: showAllRecords(); break;
        case 3: searchStudent(); break;
        case 4: updateStudent(); break;
        case 5: deleteStudent(); break;
        case 6: cout << "Goodbye!\n"; return 0;
        default: cout << "Invalid option!\n";
        }
    }

    return 0;
}

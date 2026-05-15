#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

const string FILENAME = "students.txt";

// ============================================================
//  UI Helpers
// ============================================================
void printLine(char c = '=', int width = 50) {
	for (int i = 0; i < width; i++) cout << c;
	cout << endl;
}

void printCentered(const string& text, int width = 50) {
	int padding = (width - (int)text.size()) / 2;
	if (padding < 0) padding = 0;
	for (int i = 0; i < padding; i++) cout << ' ';
	cout << text << endl;
}

void printMenu() {
	cout << endl;
	printLine('*');
	printCentered("MAIN MENU");
	printLine('*');
	cout << "*  [1]  Add Student                              *" << endl;
	cout << "*  [2]  Display All Students                     *" << endl;
	cout << "*  [3]  Search Student by ID                     *" << endl;
	cout << "*  [4]  Edit Student                             *" << endl;
	cout << "*  [5]  Delete Student                           *" << endl;
	cout << "*  [6]  Save to File                             *" << endl;
	cout << "*  [7]  Load from File                           *" << endl;
	cout << "*  [0]  Exit                                     *" << endl;
	printLine('*');
	cout << "  Choice: ";
}

void printBannerMain() {
	cout << R"(

	   _____ __            __           __ 
	  / ___// /___  ____  / /___ ______/ /_
	  \__ \/ __/ / / / / / / __ `/ ___/ __/
	 ___/ / /_/ /_/ / /_/ / /_/ (__  ) /_
	/____/\__/\__,_/\__,_/\__,_/____/\__/

			STUDENT MANAGEMENT SYSTEM

	)" << endl;
}

// ============================================================
// Student Model
// ============================================================

class Student {
public:
	string name, course;
	int id, age;

	// Serialize one student into an open file stream
	void saveToFile(ofstream& out) const {
		out << name << "\n"
			<< id << "\n"
			<< age << "\n"
			<< course << "\n";
	}

	// Deserialize one student from an open file stream
	bool loadFromFile(ifstream& in) {
		if (!getline(in, name))   return false;
		in >> id >> age;
		in.ignore();
		if (!getline(in, course)) return false;
		return true;
	}
};

// ============================================================
// Login
// ============================================================

class Login {
private:
	string username, password;

public:
	Login(string u, string p) {
		username = u;
		password = p;
	}

	bool checkLogin(string u, string p) {
		return (u == username && p == password);
	}

	void loginPrompt() {
		string user, pass;

		cout << "Register Username: ";
		getline(cin, user);

		cout << "Register Password: ";
		getline(cin, pass);

		cout << "\nRegistration successful! Please login.\n";

		Login login(user, pass);

		string u, p;

		cout << "\nLogin Username: ";
		getline(cin, u);

		cout << "Login Password: ";
		getline(cin, p);



		if (login.checkLogin(u, p)) {
			cout << "\n Login successful! Welcome, " << u << "!\n";
		}
		else {
			cout << "\n Login failed! Exiting program.\n";
			exit(0);
		}
	}
};

// ============================================================
// Student Manager (FIXED)
// ============================================================

class StudentManager {
private:
	vector<Student> students;

public:

	void mainMenu() {
		int choice;
		do {
			printMenu();
			cin >> choice;
			cin.ignore();

			switch (choice) {
			case 1:addStudent();    break;
			case 2:displayAll();    break;
			case 3:searchByID();    break;
			case 4:editStudent();   break;
			case 5:deleteStudent(); break;
			case 6:saveToFile();    break;
			case 7:loadFromFile();  break;
			case 0:
				cout << endl;
				printLine();
				printCentered("Thank you for using SMS!");
				printLine();
				cout << endl;
				break;
			default:
				cout << "\n  Invalid choice. Please try again." << endl;
			}
		} while (choice != 0);

		return;
	}

	void addStudent() {
		Student s;

		cout << "\nName: ";
		getline(cin, s.name);

		cout << "ID: ";
		cin >> s.id;

		cout << "Age: ";
		cin >> s.age;

		cin.ignore(); // keep ONLY this one

		cout << "Course: ";
		getline(cin, s.course);

		students.push_back(s);
	}

	void displayAll() {
		cout << "\n--- ALL STUDENTS ---\n";

		for (auto& s : students) {
			cout << "\nName: " << s.name;
			cout << "\nID: " << s.id;
			cout << "\nAge: " << s.age;
			cout << "\nCourse: " << s.course;
			cout << "\n-------------------\n";
		}

		if (students.empty()) {
			cout << "No students found.\n";
		}
	}

	void searchByID() {
		int id;
		cout << "\nEnter ID: ";
		cin >> id;

		for (auto& s : students) {
			if (s.id == id) {
				cout << "\nFOUND!\n";
				cout << "Name: " << s.name << endl;
				cout << "Age: " << s.age << endl;
				cout << "Course: " <<  s.course << endl;
				return;
			}
		}

		cout << "Student not found!\n";
	}

	void editStudent() {
		int id;
		cout << "\nEnter ID of student to edit: ";
		cin >> id;
		cin.ignore();
		for (auto& s : students) {
			if (s.id == id) {
				cout << "\nEditing student: " << s.name << endl;
				cout << "New Name (leave blank to keep current): ";
				string newName;
				getline(cin, newName);
				if (!newName.empty()) s.name = newName;
				cout << "New Age (0 to keep current): ";
				int newAge;
				cin >> newAge;
				cin.ignore();
				if (newAge > 0) s.age = newAge;
				cout << "New Course (leave blank to keep current): ";
				string newCourse;
				getline(cin, newCourse);
				if (!newCourse.empty()) s.course = newCourse;
				cout << "\nStudent updated!\n";
				return;
			}
		}
		cout << "Student not found!\n";
	}

	void deleteStudent() {
		int id;
		cout << "\nEnter ID of student to delete: ";
		cin >> id;
		cin.ignore();
		for (size_t i = 0; i < students.size(); i++) {
			if (students[i].id == id) {
				students.erase(students.begin() + i);
				cout << "\nStudent deleted!\n";
				return;
			}
		}
		cout << "Student not found!\n";
	}

	void saveToFile() {
		ofstream out(FILENAME);
		if (!out) {
			cout << "\nError: could not open file for saving.\n";
			return;
		}

		out << students.size() << "\n";          // record count first
		for (const auto& s : students)
			s.saveToFile(out);                   // delegate per-student write

		cout << "\nData saved to \"" << FILENAME << "\" ("
			<< students.size() << " student(s)).\n";
	}

	// ── LOAD ──────────────────────────────────────────────
	void loadFromFile() {
		ifstream in(FILENAME);
		if (!in) {
			cout << "\nError: could not open \"" << FILENAME << "\" for reading.\n";
			return;
		}

		size_t count;
		in >> count;
		in.ignore();

		students.clear();                        // replace current list
		for (size_t i = 0; i < count; i++) {
			Student s;
			if (s.loadFromFile(in))
				students.push_back(s);
			else {
				cout << "\nWarning: file may be corrupted (read " << i << " of " << count << ").\n";
				break;
			}
		}

		cout << "\nLoaded " << students.size()
			<< " student(s) from \"" << FILENAME << "\".\n";
	}
};

// ============================================================
// MAIN
// ============================================================

int main() {

	printBannerMain();

	// --- Login Menu ---
	Login l("", "");
	l.loginPrompt();

	// --- Main Menu ---
	StudentManager manager;
	manager.mainMenu();

}
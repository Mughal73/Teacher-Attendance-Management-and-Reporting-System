#include <iostream>
#include <string>
using namespace std;

// Base Class
class Person {
protected:
    string name;
    int id;
public:
    Person() {}
    Person(string n, int i) {
        name = n;
        id = i;
    }
    void getPersonalInfo() {
        cout << "Enter Teacher's name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter ID: ";
        cin >> id;
    }
    void displayPersonalInfo() {
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
    }
    ~Person() {}
};

// Time Record Class
class TimeRecord {
protected:
    string inTime;
    string outTime;
public:
    TimeRecord() {}
    void setInTime(string itime) {
        inTime = itime;
    }
    void setOutTime(string otime) {
        outTime = otime;
    }
    string getInTime() {
        return inTime;
    }
    string getOutTime() {
        return outTime;
    }
};

// Attendance Class
class Attendance : public TimeRecord {
protected:
    int lateInMinutes;
    int earlyGoMinutes;
    int shortHours;
    int excessHours;
public:
    Attendance() : lateInMinutes(0), earlyGoMinutes(0), shortHours(0), excessHours(0) {}

    void inputAttendance(string date) {
        cout << "Enter Date (YYYY-MM-DD): " << date << endl;
        cout << "Enter In-Time (e.g. 09.00): ";
        cin >> inTime;
        cout << "Enter Out-Time (e.g. 14.00): ";
        cin >> outTime;
    }

    void calculateHours() {
        float inHr = stof(inTime);
        float outHr = stof(outTime);
        int totalMinutes = static_cast<int>((outHr - inHr) * 60);
        int standardMinutes = 380; // 6 hrs 20 mins

        if (totalMinutes < standardMinutes) {
            shortHours = standardMinutes - totalMinutes;
            excessHours = 0;
        } else {
            shortHours = 0;
            excessHours = totalMinutes - standardMinutes;
        }
    }

    void simulateLateEarly(int late, int early) {
        lateInMinutes = late;
        earlyGoMinutes = early;
    }

    void displayAttendanceReport(string fromDate, string toDate) {
        cout << "Summary between " << fromDate << " and " << toDate << ":" << endl;
        cout << "Total Late: " << lateInMinutes << " mins" << endl;
        cout << "Total Early Leave: " << earlyGoMinutes << " mins" << endl;
        cout << "Total Short Hours: " << shortHours << " mins" << endl;
        cout << "Total Extra Hours: " << excessHours << " mins" << endl;
    }

    int getLateMinutes() { return lateInMinutes; }
    int getEarlyMinutes() { return earlyGoMinutes; }
    int getShortHours() { return shortHours; }
    int getExcessHours() { return excessHours; }
};

// Teacher Class
class Teacher : public Person, public Attendance {
private:
    string subject;
    string department;
public:
    Teacher() {}
    Teacher(string n, int i, string s, string d) : Person(n, i), subject(s), department(d) {}

    void inputTeacherDetails() {
        getPersonalInfo();
        cout << "Enter Subject: ";
        cin >> subject;
        cout << "Enter Department: ";
        cin >> department;
    }

    void displayTeacherInfo() {
        displayPersonalInfo();
        cout << "Department: " << department << endl;
        cout << "Subject: " << subject << endl;
    }
};

// Report Generator Class
class ReportGenerator {
private:
    Teacher t1, t2, t3;
    string reportDate;

public:
    ReportGenerator() : reportDate("N/A") {}

    void inputTeachers() {
        cout << "Enter report date: ";
        cin >> reportDate;
        cout << endl << "Enter details for Teacher 1:\n";
        t1.inputTeacherDetails();
        t1.simulateLateEarly(101, 60);
        t1.inputAttendance("2025-05-05");
        t1.calculateHours();

        cout << endl << "Enter details for Teacher 2:\n";
        t2.inputTeacherDetails();
        t2.simulateLateEarly(0, 0);
        t2.inputAttendance("2025-05-06");
        t2.calculateHours();

        cout << endl << "Enter details for Teacher 3:\n";
        t3.inputTeacherDetails();
        t3.simulateLateEarly(60, 60);
        t3.inputAttendance("2025-05-07");
        t3.calculateHours();
    }

    void generateReport() {
        cout << endl << "Teacher 1 Info:\n";
        t1.displayTeacherInfo();
        cout << endl << "Teacher 2 Info:\n";
        t2.displayTeacherInfo();
        cout << endl << "Teacher 3 Info:\n";
        t3.displayTeacherInfo();

        cout << endl;
        t1.displayAttendanceReport("2025-05-05", "2025-05-07");
        cout << endl;
        t2.displayAttendanceReport("2025-05-05", "2025-05-07");
        cout << endl;
        t3.displayAttendanceReport("2025-05-05", "2025-05-07");

        int totalLate = t1.getLateMinutes() + t2.getLateMinutes() + t3.getLateMinutes();
        int totalEarly = t1.getEarlyMinutes() + t2.getEarlyMinutes() + t3.getEarlyMinutes();
        int totalShort = t1.getShortHours() + t2.getShortHours() + t3.getShortHours();
        int totalExcess = t1.getExcessHours() + t2.getExcessHours() + t3.getExcessHours();

        cout << endl << "Admin Summary Report:\n";
        cout << "Total Late: " << totalLate << " mins\n";
        cout << "Total Early Leave: " << totalEarly << " mins\n";
        cout << "Total Short Hours: " << totalShort << " mins\n";
        cout << "Total Extra Hours: " << totalExcess << " mins\n";
    }
};

int main() {
    ReportGenerator report;
    report.inputTeachers();
    report.generateReport();
    return 0;
}

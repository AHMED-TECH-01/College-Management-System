/**
 * @file main.cpp
 * @brief College Management System - Main Entry Point
 * @author MiniMax Agent
 *
 * This program demonstrates:
 * - Object-Oriented Programming (OOP) principles
 * - Design Patterns (Singleton)
 * - STL containers (vector, queue)
 * - Templates
 * - File I/O
 * - Exception handling
 */

#include "College.h"
#include <iostream>
#include <string>
#include <limits>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <climits>
#include <cfloat>

using namespace std;

// Function declarations
void displayWelcome();
void clearScreen();
void pauseScreen();
string getCurrentDate();
string getCurrentTime();
int getValidatedInt(const string& prompt, int min = 0, int max = INT_MAX);
float getValidatedFloat(const string& prompt, float min = 0.0f, float max = FLT_MAX);
char getValidatedChar(const string& prompt, const string& validChars);

// Student management functions
void addNewStudent(College* college);
void updateStudentInfo(College* college);
void deleteStudentRecord(College* college);
void searchStudents(College* college);
void viewStudentRecords(College* college);

// Faculty management functions
void addNewFaculty(College* college);
void updateFacultyInfo(College* college);
void deleteFacultyRecord(College* college);
void searchFacultys(College* college);
void viewFacultyDetails(College* college);

// Enrollment management functions
void bookNewEnrollment(College* college);
void cancelExistingEnrollment(College* college);
void viewEnrollments(College* college);
void manageEmergencyQueue(College* college);

// Medical record functions
void addAcademicRecord(College* college);
void viewMedicalHistory(College* college);

// Fee functions
void generateStudentTuitionBill(College* college);
void processPayment(College* college);
void viewTuitionBills(College* college);

// Report functions
void generateReports(College* college);

// Helper function to generate unique IDs
string generateStudentId();
string generateFacultyId();

int main() {
    try {
        // Initialize College Singleton
        College* college = College::getInstance(
            "College Management System",
            "123 University Avenue, Education City",
            "+1-800-COLLEGE-EDU"
        );

        // Load existing data
        college->loadAllData();

        displayWelcome();

        bool running = true;
        while (running) {
            clearScreen();
            cout << "\n";
            cout << "╔════════════════════════════════════════════════════════════╗" << endl;
            cout << "║          COLLEGE MANAGEMENT SYSTEM                  ║" << endl;
            cout << "╠════════════════════════════════════════════════════════════╣" << endl;
            cout << "║                                                            ║" << endl;
            cout << "║  1. Student Management                                     ║" << endl;
            cout << "║  2. Faculty Management                                      ║" << endl;
            cout << "║  3. Enrollment Management                                ║" << endl;
            cout << "║  4. Academic Records                                        ║" << endl;
            cout << "║  5. Fee & Payments                                    ║" << endl;
            cout << "║  6. Priority Enrollment                                       ║" << endl;
            cout << "║  7. Reports & Statistics                                  ║" << endl;
            cout << "║  8. Save Data                                             ║" << endl;
            cout << "║  9. Exit                                                   ║" << endl;
            cout << "║                                                            ║" << endl;
            cout << "╚════════════════════════════════════════════════════════════╝" << endl;

            int choice = getValidatedInt("Enter your choice: ", 1, 9);

            try {
                switch (choice) {
                    case 1: {
                        // Student Management
                        bool back = false;
                        while (!back) {
                            clearScreen();
                            cout << "\n╔════════════════════════════════════════════════════════════╗" << endl;
                            cout << "║               STUIENT MANAGEMENT                            ║" << endl;
                            cout << "╠════════════════════════════════════════════════════════════╣" << endl;
                            cout << "║  1. Add New Student                                        ║" << endl;
                            cout << "║  2. Update Student Information                             ║" << endl;
                            cout << "║  3. Delete Student                                         ║" << endl;
                            cout << "║  4. Search Students                                        ║" << endl;
                            cout << "║  5. View All Students                                      ║" << endl;
                            cout << "║  6. View Student Details                                   ║" << endl;
                            cout << "║  7. Back to Main Menu                                       ║" << endl;
                            cout << "╚════════════════════════════════════════════════════════════╝" << endl;

                            int subChoice = getValidatedInt("Enter your choice: ", 1, 7);

                            switch (subChoice) {
                                case 1: addNewStudent(college); break;
                                case 2: updateStudentInfo(college); break;
                                case 3: deleteStudentRecord(college); break;
                                case 4: searchStudents(college); break;
                                case 5: college->displayAllStudents(); pauseScreen(); break;
                                case 6: viewStudentRecords(college); break;
                                case 7: back = true; break;
                            }
                        }
                        break;
                    }

                    case 2: {
                        // Faculty Management
                        bool back = false;
                        while (!back) {
                            clearScreen();
                            cout << "\n╔════════════════════════════════════════════════════════════╗" << endl;
                            cout << "║               FACTOR MANAGEMENT                             ║" << endl;
                            cout << "╠════════════════════════════════════════════════════════════╣" << endl;
                            cout << "║  1. Add New Faculty                                         ║" << endl;
                            cout << "║  2. Update Faculty Information                              ║" << endl;
                            cout << "║  3. Delete Faculty                                          ║" << endl;
                            cout << "║  4. Search Facultys                                         ║" << endl;
                            cout << "║  5. View All Facultys                                       ║" << endl;
                            cout << "║  6. View Faculty Details                                    ║" << endl;
                            cout << "║  7. Back to Main Menu                                       ║" << endl;
                            cout << "╚════════════════════════════════════════════════════════════╝" << endl;

                            int subChoice = getValidatedInt("Enter your choice: ", 1, 7);

                            switch (subChoice) {
                                case 1: addNewFaculty(college); break;
                                case 2: updateFacultyInfo(college); break;
                                case 3: deleteFacultyRecord(college); break;
                                case 4: searchFacultys(college); break;
                                case 5: college->displayAllFacultys(); pauseScreen(); break;
                                case 6: viewFacultyDetails(college); break;
                                case 7: back = true; break;
                            }
                        }
                        break;
                    }

                    case 3: {
                        // Enrollment Management
                        bool back = false;
                        while (!back) {
                            clearScreen();
                            cout << "\n╔════════════════════════════════════════════════════════════╗" << endl;
                            cout << "║            APPOINTMENT MANAGEMENT                           ║" << endl;
                            cout << "╠════════════════════════════════════════════════════════════╣" << endl;
                            cout << "║  1. Book New Enrollment                                  ║" << endl;
                            cout << "║  2. Cancel Enrollment                                     ║" << endl;
                            cout << "║  3. View All Enrollments                                  ║" << endl;
                            cout << "║  4. View Student Enrollments                              ║" << endl;
                            cout << "║  5. View Faculty Enrollments                               ║" << endl;
                            cout << "║  6. View Enrollment Details                              ║" << endl;
                            cout << "║  7. Back to Main Menu                                       ║" << endl;
                            cout << "╚════════════════════════════════════════════════════════════╝" << endl;

                            int subChoice = getValidatedInt("Enter your choice: ", 1, 7);

                            switch (subChoice) {
                                case 1: bookNewEnrollment(college); break;
                                case 2: cancelExistingEnrollment(college); break;
                                case 3: college->displayAllEnrollments(); pauseScreen(); break;
                                case 4: viewEnrollments(college); break;
                                case 5: viewFacultyDetails(college); break;
                                case 6: viewEnrollments(college); break;
                                case 7: back = true; break;
                            }
                        }
                        break;
                    }

                    case 4: {
                        // Academic Records
                        bool back = false;
                        while (!back) {
                            clearScreen();
                            cout << "\n╔════════════════════════════════════════════════════════════╗" << endl;
                            cout << "║              MEDICAL RECORDS                               ║" << endl;
                            cout << "╠════════════════════════════════════════════════════════════╣" << endl;
                            cout << "║  1. Add Academic Record                                    ║" << endl;
                            cout << "║  2. View Student Medical History                          ║" << endl;
                            cout << "║  3. Back to Main Menu                                       ║" << endl;
                            cout << "╚════════════════════════════════════════════════════════════╝" << endl;

                            int subChoice = getValidatedInt("Enter your choice: ", 1, 3);

                            switch (subChoice) {
                                case 1: addAcademicRecord(college); break;
                                case 2: viewMedicalHistory(college); break;
                                case 3: back = true; break;
                            }
                        }
                        break;
                    }

                    case 5: {
                        // Fee & Payments
                        bool back = false;
                        while (!back) {
                            clearScreen();
                            cout << "\n╔════════════════════════════════════════════════════════════╗" << endl;
                            cout << "║              BILLING & PAYMENTS                           ║" << endl;
                            cout << "╠════════════════════════════════════════════════════════════╣" << endl;
                            cout << "║  1. Generate New Bill                                    ║" << endl;
                            cout << "║  2. Process Payment                                       ║" << endl;
                            cout << "║  3. View All Bills                                         ║" << endl;
                            cout << "║  4. View Student Bills                                    ║" << endl;
                            cout << "║  5. Back to Main Menu                                       ║" << endl;
                            cout << "╚════════════════════════════════════════════════════════════╝" << endl;

                            int subChoice = getValidatedInt("Enter your choice: ", 1, 5);

                            switch (subChoice) {
                                case 1: generateStudentTuitionBill(college); break;
                                case 2: processPayment(college); break;
                                case 3: college->displayAllTuitionBills(); pauseScreen(); break;
                                case 4: viewTuitionBills(college); break;
                                case 5: back = true; break;
                            }
                        }
                        break;
                    }

                    case 6: {
                        // Priority Enrollment
                        clearScreen();
                        college->displayEmergencyQueue();
                        pauseScreen();
                        break;
                    }

                    case 7: {
                        // Reports & Statistics
                        bool back = false;
                        while (!back) {
                            clearScreen();
                            cout << "\n╔════════════════════════════════════════════════════════════╗" << endl;
                            cout << "║            REPORTS & STATISTICS                           ║" << endl;
                            cout << "╠════════════════════════════════════════════════════════════╣" << endl;
                            cout << "║  1. View College Statistics                              ║" << endl;
                            cout << "║  2. Export Student Report                                  ║" << endl;
                            cout << "║  3. Export Faculty Report                                   ║" << endl;
                            cout << "║  4. Export Enrollment Report                              ║" << endl;
                            cout << "║  5. Export Fee Report                                  ║" << endl;
                            cout << "║  6. Back to Main Menu                                       ║" << endl;
                            cout << "╚════════════════════════════════════════════════════════════╝" << endl;

                            int subChoice = getValidatedInt("Enter your choice: ", 1, 6);

                            switch (subChoice) {
                                case 1: college->displayStatistics(); pauseScreen(); break;
                                case 2: college->exportReport("reports/student_report.txt", "students"); pauseScreen(); break;
                                case 3: college->exportReport("reports/faculty_report.txt", "facultys"); pauseScreen(); break;
                                case 4: college->exportReport("reports/appointment_report.txt", "appointments"); pauseScreen(); break;
                                case 5: college->exportReport("reports/billing_report.txt", "billing"); pauseScreen(); break;
                                case 6: back = true; break;
                            }
                        }
                        break;
                    }

                    case 8: {
                        college->saveAllData();
                        pauseScreen();
                        break;
                    }

                    case 9: {
                        cout << "\nSaving data before exit..." << endl;
                        college->saveAllData();
                        College::destroyInstance();
                        running = false;
                        cout << "\nThank you for using College Management System!" << endl;
                        cout << "Goodbye!" << endl;
                        break;
                    }
                }
            } catch (const CollegeException& e) {
                cout << "\n[ERROR] " << e.what() << endl;
                pauseScreen();
            } catch (const exception& e) {
                cout << "\n[ERROR] An unexpected error occurred: " << e.what() << endl;
                pauseScreen();
            }
        }

    } catch (const exception& e) {
        cerr << "\n[FATAL ERROR] " << e.what() << endl;
        return 1;
    }

    return 0;
}

// ==================== Helper Functions ====================

void displayWelcome() {
    clearScreen();
    cout << "\n\n";
    cout << "╔══════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║                                                                  ║" << endl;
    cout << "║     ████████╗██╗  ██╗███████╗    ███████╗ ██████╗ ██████╗  ██████╗ ║" << endl;
    cout << "║     ╚══██╔══╝██║  ██║██╔════╝    ██╔════╝██╔═══██╗██╔══██╗██╔═══██╗║" << endl;
    cout << "║        ██║   ███████║█████╗      █████╗  ██║   ██║██████╔╝██║   ██║║" << endl;
    cout << "║        ██║   ██╔══██║██╔══╝      ██╔══╝  ██║   ██║██╔══██╗██║   ██║║" << endl;
    cout << "║        ██║   ██║  ██║███████╗    ██║     ╚██████╔╝██║  ██║╚██████╔╝║" << endl;
    cout << "║        ╚═╝   ╚═╝  ╚═╝╚══════╝    ╚═╝      ╚═════╝ ╚═╝  ╚═╝ ╚═════╝ ║" << endl;
    cout << "║                                                                  ║" << endl;
    cout << "║                    COLLEGE MANAGEMENT SYSTEM                     ║" << endl;
    cout << "║                                                                  ║" << endl;
    cout << "║         Welcome to College Management System              ║" << endl;
    cout << "║         Efficient. Reliable. Secure.                             ║" << endl;
    cout << "║                                                                  ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════════════╝" << endl;
    cout << "\n";
    pauseScreen();
}

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string getCurrentDate() {
    time_t now = time(nullptr);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
    return string(buf);
}

string getCurrentTime() {
    time_t now = time(nullptr);
    char buf[80];
    strftime(buf, sizeof(buf), "%H:%M", localtime(&now));
    return string(buf);
}

int getValidatedInt(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min && value <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a number between " << min << " and " << max << "." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float getValidatedFloat(const string& prompt, float min, float max) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min && value <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a valid number." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

char getValidatedChar(const string& prompt, const string& validChars) {
    char value;
    while (true) {
        cout << prompt;
        cin >> value;
        value = toupper(value);

        if (validChars.find(value) != string::npos) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter one of: " << validChars << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string generateStudentId() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y%m%d%H%M%S", localtime(&now));
    return "STU" + string(buf);
}

string generateFacultyId() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y%m%d%H%M%S", localtime(&now));
    return "FAC" + string(buf);
}

// ==================== Student Management Functions ====================

void addNewStudent(College* college) {
    clearScreen();
    cout << "\n=== ADD NEW STUIENT ===" << endl;

    string studentId = generateStudentId();
    cout << "Student ID: " << studentId << " (Auto-generated)" << endl;

    cout << "Name: ";
    string name;
    getline(cin, name);

    cout << "Email: ";
    string email;
    getline(cin, email);

    cout << "Phone: ";
    string phone;
    getline(cin, phone);

    cout << "Address: ";
    string address;
    getline(cin, address);

    int age = getValidatedInt("Age: ", 0, 150);

    char gender = getValidatedChar("Gender (M/F/O): ", "MFO");

    cout << "Program (e.g., A+, B-, O+): ";
    string bloodType;
    getline(cin, bloodType);

    cout << "Scholarship Status (or 'None'): ";
    string allergies;
    getline(cin, allergies);

    cout << "Emergency Contact Name: ";
    string emergencyName;
    getline(cin, emergencyName);

    cout << "Emergency Contact Phone: ";
    string emergencyPhone;
    getline(cin, emergencyPhone);

    // Create student
    Student student(studentId, studentId, name, email, phone, address, age, gender, bloodType, allergies);
    student.setEmergencyContactName(emergencyName);
    student.setEmergencyContact(emergencyPhone);

    college->addStudent(student);
}

void updateStudentInfo(College* college) {
    clearScreen();
    cout << "\n=== UPDATE STUIENT INFORMATION ===" << endl;

    string studentId;
    cout << "Enter Student ID: ";
    getline(cin, studentId);

    college->updateStudent(studentId);
}

void deleteStudentRecord(College* college) {
    clearScreen();
    cout << "\n=== DELETE STUIENT ===" << endl;

    string studentId;
    cout << "Enter Student ID: ";
    getline(cin, studentId);

    char confirm = getValidatedChar("Are you sure? (Y/N): ", "YN");
    if (confirm == 'Y') {
        if (!college->deleteStudent(studentId)) {
            cout << "Student not found." << endl;
        }
    } else {
        cout << "Deletion cancelled." << endl;
    }
}

void searchStudents(College* college) {
    clearScreen();
    cout << "\n=== SEARCH STUIENTS ===" << endl;

    cout << "Search by: " << endl;
    cout << "1. Name" << endl;
    cout << "2. Student ID" << endl;
    cout << "3. Phone" << endl;
    cout << "4. Email" << endl;

    int choice = getValidatedInt("Enter choice: ", 1, 4);

    string criteria, value;
    switch (choice) {
        case 1: criteria = "name"; break;
        case 2: criteria = "id"; break;
        case 3: criteria = "phone"; break;
        case 4: criteria = "email"; break;
    }

    cout << "Enter search value: ";
    getline(cin, value);

    auto results = college->searchStudents(criteria, value);

    if (results.empty()) {
        cout << "No students found matching criteria." << endl;
    } else {
        cout << "\nFound " << results.size() << " student(s):" << endl;
        for (const auto& student : results) {
            student.displayInfo();
        }
    }
    pauseScreen();
}

void viewStudentRecords(College* college) {
    clearScreen();
    cout << "\n=== VIEW STUIENT DETAILS ===" << endl;

    string studentId;
    cout << "Enter Student ID: ";
    getline(cin, studentId);

    college->displayStudentDetails(studentId);
    pauseScreen();
}

// ==================== Faculty Management Functions ====================

void addNewFaculty(College* college) {
    clearScreen();
    cout << "\n=== ADD NEW FACTOR ===" << endl;

    string facultyId = generateFacultyId();
    cout << "Faculty ID: " << facultyId << " (Auto-generated)" << endl;

    string id = facultyId;
    cout << "National ID: ";
    getline(cin, id);

    cout << "Name: ";
    string name;
    getline(cin, name);

    cout << "Email: ";
    string email;
    getline(cin, email);

    cout << "Phone: ";
    string phone;
    getline(cin, phone);

    cout << "Address: ";
    string address;
    getline(cin, address);

    int age = getValidatedInt("Age: ", 25, 100);

    char gender = getValidatedChar("Gender (M/F/O): ", "MFO");

    cout << "\nDepartments:" << endl;
    cout << "1. GENERAL        6. DERMATOLOGY     11. UROLOGY" << endl;
    cout << "2. CARDIOLOGY      7. PSYCHIATRY      12. GYNECOLOGY" << endl;
    cout << "3. NEUROLOGY       8. RADIOLOGY       13. ENT" << endl;
    cout << "4. ORTHOPEDICS     9. SURGERY         14. OPHTHALMOLOGY" << endl;
    cout << "5. PEDIATRICS     10. ONCOLOGY        15. ENFACRINOLOGY" << endl;

    int specChoice = getValidatedInt("Enter specialization (1-15): ", 1, 15);
    Department spec = static_cast<Department>(specChoice - 1);

    cout << "\nQualifications:" << endl;
    cout << "1. MBBS       4. DM          7. FELLOWSHIP" << endl;
    cout << "2. MD         5. MCh" << endl;
    cout << "3. MS         6. PhD" << endl;

    int qualChoice = getValidatedInt("Enter qualification (1-7): ", 1, 7);
    Qualification qual = static_cast<Qualification>(qualChoice - 1);

    int experience = getValidatedInt("Years of Experience: ", 0, 60);
    float fee = getValidatedFloat("Course Fee ($): ", 0, 10000);

    Faculty faculty(facultyId, id, name, email, phone, address, age, gender,
                  spec, qual, experience, fee);

    // Add some default available days
    faculty.addAvailableDay("Monday");
    faculty.addAvailableDay("Wednesday");
    faculty.addAvailableDay("Friday");

    college->addFaculty(faculty);
}

void updateFacultyInfo(College* college) {
    clearScreen();
    cout << "\n=== UPDATE FACTOR INFORMATION ===" << endl;

    string facultyId;
    cout << "Enter Faculty ID: ";
    getline(cin, facultyId);

    college->updateFaculty(facultyId);
}

void deleteFacultyRecord(College* college) {
    clearScreen();
    cout << "\n=== DELETE FACTOR ===" << endl;

    string facultyId;
    cout << "Enter Faculty ID: ";
    getline(cin, facultyId);

    char confirm = getValidatedChar("Are you sure? (Y/N): ", "YN");
    if (confirm == 'Y') {
        if (!college->deleteFaculty(facultyId)) {
            cout << "Faculty not found." << endl;
        }
    } else {
        cout << "Deletion cancelled." << endl;
    }
}

void searchFacultys(College* college) {
    clearScreen();
    cout << "\n=== SEARCH FACTORS ===" << endl;

    cout << "Search by: " << endl;
    cout << "1. Name" << endl;
    cout << "2. Faculty ID" << endl;
    cout << "3. Department" << endl;

    int choice = getValidatedInt("Enter choice: ", 1, 3);

    string criteria, value;
    switch (choice) {
        case 1: criteria = "name"; break;
        case 2: criteria = "id"; break;
        case 3: criteria = "specialization"; break;
    }

    cout << "Enter search value: ";
    getline(cin, value);

    auto results = college->searchFacultys(criteria, value);

    if (results.empty()) {
        cout << "No facultys found matching criteria." << endl;
    } else {
        cout << "\nFound " << results.size() << " faculty(s):" << endl;
        for (const auto& faculty : results) {
            faculty.displayInfo();
        }
    }
    pauseScreen();
}

void viewFacultyDetails(College* college) {
    clearScreen();
    cout << "\n=== VIEW FACTOR DETAILS ===" << endl;

    string facultyId;
    cout << "Enter Faculty ID: ";
    getline(cin, facultyId);

    college->displayFacultyDetails(facultyId);
    pauseScreen();
}

// ==================== Enrollment Management Functions ====================

void bookNewEnrollment(College* college) {
    clearScreen();
    cout << "\n=== BOOK APPOINTMENT ===" << endl;

    string studentId, facultyId, reason;
    EnrollmentPriority priority = EnrollmentPriority::NORMAL;

    cout << "Student ID: ";
    getline(cin, studentId);

    cout << "Faculty ID: ";
    getline(cin, facultyId);

    cout << "Date (YYYY-MM-DD): ";
    string date;
    getline(cin, date);

    cout << "Time (HH:MM): ";
    string time;
    getline(cin, time);

    cout << "Reason for visit: ";
    getline(cin, reason);

    cout << "\nPriority:" << endl;
    cout << "1. Normal" << endl;
    cout << "2. High" << endl;
    cout << "3. Emergency" << endl;

    int priorityChoice = getValidatedInt("Enter priority (1-3): ", 1, 3);
    switch (priorityChoice) {
        case 1: priority = EnrollmentPriority::NORMAL; break;
        case 2: priority = EnrollmentPriority::HIGH; break;
        case 3: priority = EnrollmentPriority::EMERGENCY; break;
    }

    Enrollment appointment(Enrollment::generateEnrollmentId(), studentId,
                              facultyId, date, time, reason, priority);

    college->bookEnrollment(appointment);
}

void cancelExistingEnrollment(College* college) {
    clearScreen();
    cout << "\n=== CANCEL APPOINTMENT ===" << endl;

    string appointmentId;
    cout << "Enter Enrollment ID: ";
    getline(cin, appointmentId);

    college->cancelEnrollment(appointmentId);
}

void viewEnrollments(College* college) {
    clearScreen();
    cout << "\n=== VIEW APPOINTMENTS ===" << endl;

    cout << "1. View by Student ID" << endl;
    cout << "2. View by Faculty ID" << endl;

    int choice = getValidatedInt("Enter choice: ", 1, 2);

    string id;
    cout << "Enter ID: ";
    getline(cin, id);

    vector<Enrollment> appointments;
    if (choice == 1) {
        appointments = college->getStudentEnrollments(id);
    } else {
        appointments = college->getFacultyEnrollments(id);
    }

    if (appointments.empty()) {
        cout << "No appointments found." << endl;
    } else {
        for (const auto& apt : appointments) {
            apt.displayEnrollment();
        }
    }
    pauseScreen();
}

// ==================== Academic Record Functions ====================

void addAcademicRecord(College* college) {
    clearScreen();
    cout << "\n=== ADD MEDICAL RECORD ===" << endl;

    string studentId;
    cout << "Student ID: ";
    getline(cin, studentId);

    // Check if student exists
    Student* student = college->findStudent(studentId);
    if (!student) {
        cout << "Student not found." << endl;
        pauseScreen();
        return;
    }

    string recordId = AcademicRecord::generateRecordId();
    cout << "Record ID: " << recordId << endl;

    cout << "\nRecord Types:" << endl;
    cout << "1. Consultation  5. Vaccination" << endl;
    cout << "2. Lab Result    6. Checkup" << endl;
    cout << "3. Prescription 7. Emergency" << endl;
    cout << "4. Surgery      8. Follow-up" << endl;

    int typeChoice = getValidatedInt("Enter type (1-8): ", 1, 8);
    RecordType type = static_cast<RecordType>(typeChoice - 1);

    cout << "\nSymptoms: ";
    string symptoms;
    getline(cin, symptoms);

    cout << "Diagnosis: ";
    string diagnosis;
    getline(cin, diagnosis);

    cout << "Treatment: ";
    string treatment;
    getline(cin, treatment);

    cout << "Prescription: ";
    string prescription;
    getline(cin, prescription);

    AcademicRecord record(recordId, studentId, "", type, diagnosis, symptoms);
    record.setTreatment(treatment);
    record.setPrescription(prescription);

    college->addAcademicRecord(studentId, record);
}

void viewMedicalHistory(College* college) {
    clearScreen();
    cout << "\n=== VIEW MEDICAL HISTORY ===" << endl;

    string studentId;
    cout << "Student ID: ";
    getline(cin, studentId);

    college->displayStudentMedicalHistory(studentId);
    pauseScreen();
}

// ==================== Fee Functions ====================

void generateStudentTuitionBill(College* college) {
    clearScreen();
    cout << "\n=== GENERATE BILL ===" << endl;

    string studentId;
    cout << "Student ID: ";
    getline(cin, studentId);

    cout << "\nFee Strategy:" << endl;
    cout << "1. Regular (No discount)" << endl;
    cout << "2. Student (20% discount)" << endl;
    cout << "3. Senior Citizen (30% discount)" << endl;
    cout << "4. Insurance" << endl;
    cout << "5. Emergency" << endl;

    int strategyChoice = getValidatedInt("Enter strategy (1-5): ", 1, 5);

    const FeeStrategy* strategy = nullptr;
    switch (strategyChoice) {
        case 1: strategy = new RegularFee(); break;
        case 2: strategy = new ScholarshipFee(); break;
        case 3: strategy = new SeniorFee(); break;
        case 4: strategy = new InsuranceFee(80.0f, 100.0f); break;
        case 5: strategy = new EmergencyFee(500.0f); break;
    }

    college->generateTuitionBill(studentId, strategy);

    // Add sample bill items
    TuitionBill* bill = college->findTuitionBill(TuitionBill::generateBillId());
    if (bill) {
        cout << "\nAdding sample items..." << endl;
        FeeItem item1("ITEM001", FeeItemType::CONSULTATION, "Faculty Consultation", 150.0f);
        FeeItem item2("ITEM002", FeeItemType::MEDICATION, "Prescription Medication", 75.0f);
        bill->addItem(item1);
        bill->addItem(item2);
        bill->displayTuitionBill();
    }

    delete strategy; // Clean up
}

void processPayment(College* college) {
    clearScreen();
    cout << "\n=== PROCESS PAYMENT ===" << endl;

    string billId;
    cout << "Bill ID: ";
    getline(cin, billId);

    TuitionBill* bill = college->findTuitionBill(billId);
    if (!bill) {
        cout << "Bill not found." << endl;
        pauseScreen();
        return;
    }

    bill->displayTuitionBill();

    float amount = getValidatedFloat("Payment amount: $", 0, 100000);
    if (college->processPayment(billId, amount)) {
        cout << "\nPayment processed successfully!" << endl;
        bill->generateReceipt();
    } else {
        cout << "Payment failed." << endl;
    }
}

void viewTuitionBills(College* college) {
    clearScreen();
    cout << "\n=== VIEW STUIENT BILLS ===" << endl;

    string studentId;
    cout << "Student ID: ";
    getline(cin, studentId);

    auto bills = college->getStudentTuitionBills(studentId);

    if (bills.empty()) {
        cout << "No bills found for this student." << endl;
    } else {
        for (const auto& bill : bills) {
            bill.displayTuitionBill();
        }
    }
    pauseScreen();
}

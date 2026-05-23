/**
 * @file College.h
 * @brief College management system - Singleton pattern implementation
 * @author MiniMax Agent
 *
 * This class demonstrates:
 * - Singleton Pattern: Only one instance of College exists
 * - Composition: College contains Students, Facultys, Enrollments
 * - Templates: Generic search functions
 * - STL: vector, queue for emergency cases
 * - Exception Handling: Custom exceptions
 * - File Handling: Save/load data
 */

#ifndef HOSPITAL_H
#define HOSPITAL_H

#include "Faculty.h"
#include "Student.h"
#include "Enrollment.h"
#include "AcademicRecord.h"
#include "Fee.h"
#include <string>
#include <vector>
#include <queue>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <functional>

// Custom exceptions
class CollegeException : public std::runtime_error {
public:
    CollegeException(const std::string& message) : std::runtime_error(message) {}
};

class StudentNotFoundException : public CollegeException {
public:
    StudentNotFoundException(const std::string& id)
        : CollegeException("Student not found: " + id) {}
};

class FacultyNotFoundException : public CollegeException {
public:
    FacultyNotFoundException(const std::string& id)
        : CollegeException("Faculty not found: " + id) {}
};

class EnrollmentNotFoundException : public CollegeException {
public:
    EnrollmentNotFoundException(const std::string& id)
        : CollegeException("Enrollment not found: " + id) {}
};

class DuplicateEntryException : public CollegeException {
public:
    DuplicateEntryException(const std::string& type, const std::string& id)
        : CollegeException("Duplicate " + type + " entry: " + id) {}
};

class InvalidInputException : public CollegeException {
public:
    InvalidInputException(const std::string& message)
        : CollegeException("Invalid input: " + message) {}
};

/**
 * @brief College class - Singleton managing all college operations
 *
 * Uses Singleton pattern to ensure only one instance exists.
 * Demonstrates composition by managing students, facultys, and appointments.
 */
class College {
private:
    // Singleton instance
    static College* instance;

    // Composition - College contains these entities
    std::vector<Student> students;
    std::vector<Faculty> facultys;
    std::vector<Enrollment> appointments;
    std::vector<TuitionBill> bills;

    // Emergency queue using STL queue
    std::queue<Enrollment> emergencyQueue;

    // College information
    std::string collegeName;
    std::string collegeAddress;
    std::string collegePhone;

    // File paths for data persistence
    std::string studentFilePath;
    std::string facultyFilePath;
    std::string appointmentFilePath;
    std::string billFilePath;

    // Private constructor for Singleton
    College();
    College(const std::string& name, const std::string& address, const std::string& phone);

    // Copy constructor and assignment - deleted for Singleton
    College(const College&) = delete;
    College& operator=(const College&) = delete;

public:
    // Singleton access method
    static College* getInstance();
    static College* getInstance(const std::string& name,
                                 const std::string& address,
                                 const std::string& phone);
    static void destroyInstance();

    // Destructor
    ~College();

    // College information
    std::string getCollegeName() const;
    std::string getCollegeAddress() const;
    std::string getCollegePhone() const;
    void setCollegeInfo(const std::string& name, const std::string& address,
                         const std::string& phone);

    // ==================== Student Management ====================
    void addStudent(const Student& student);
    void updateStudent(const std::string& studentId);
    bool deleteStudent(const std::string& studentId);
    Student* findStudent(const std::string& studentId);
    const Student* findStudent(const std::string& studentId) const;
    std::vector<Student> searchStudents(const std::string& criteria,
                                        const std::string& value) const;
    void displayAllStudents() const;
    void displayStudentDetails(const std::string& studentId) const;
    int getStudentCount() const;

    // ==================== Faculty Management ====================
    void addFaculty(const Faculty& faculty);
    void updateFaculty(const std::string& facultyId);
    bool deleteFaculty(const std::string& facultyId);
    Faculty* findFaculty(const std::string& facultyId);
    const Faculty* findFaculty(const std::string& facultyId) const;
    std::vector<Faculty> searchFacultys(const std::string& criteria,
                                      const std::string& value) const;
    std::vector<Faculty> getFacultysByDepartment(Department spec) const;
    void displayAllFacultys() const;
    void displayFacultyDetails(const std::string& facultyId) const;
    int getFacultyCount() const;

    // ==================== Enrollment Management ====================
    void bookEnrollment(const Enrollment& appointment);
    void cancelEnrollment(const std::string& appointmentId);
    bool updateEnrollment(const std::string& appointmentId, const Enrollment& updated);
    Enrollment* findEnrollment(const std::string& appointmentId);
    std::vector<Enrollment> getStudentEnrollments(const std::string& studentId) const;
    std::vector<Enrollment> getFacultyEnrollments(const std::string& facultyId) const;
    std::vector<Enrollment> getUpcomingEnrollments() const;
    void displayAllEnrollments() const;
    void displayEnrollmentDetails(const std::string& appointmentId) const;
    int getEnrollmentCount() const;

    // ==================== Priority Enrollment Management ====================
    void addToEmergencyQueue(const Enrollment& appointment);
    Enrollment getNextEmergency();
    bool isEmergencyQueueEmpty() const;
    int getEmergencyQueueSize() const;
    void processEmergencyQueue();
    void displayEmergencyQueue() const;

    // ==================== Academic Records ====================
    void addAcademicRecord(const std::string& studentId, const AcademicRecord& record);
    bool removeAcademicRecord(const std::string& studentId, const std::string& recordId);
    AcademicRecord* findAcademicRecord(const std::string& studentId,
                                     const std::string& recordId);
    void displayStudentMedicalHistory(const std::string& studentId) const;

    // ==================== Fee Management ====================
    void generateTuitionBill(const std::string& studentId, const FeeStrategy* strategy);
    void addTuitionBillItem(const std::string& billId, const FeeItem& item);
    bool processPayment(const std::string& billId, float amount);
    TuitionBill* findTuitionBill(const std::string& billId);
    const TuitionBill* findTuitionBill(const std::string& billId) const;
    std::vector<TuitionBill> getStudentTuitionBills(const std::string& studentId) const;
    void displayTuitionBillDetails(const std::string& billId) const;
    void displayAllTuitionBills() const;

    // ==================== File Operations ====================
    void saveAllData();
    void loadAllData();
    void saveStudents();
    void saveFacultys();
    void saveEnrollments();
    void saveTuitionBills();
    void loadStudents();
    void loadFacultys();
    void loadEnrollments();
    void loadTuitionBills();
    void exportReport(const std::string& filename, const std::string& reportType) const;

    // ==================== Template Methods (Generic Search) ====================
    template<typename T>
    std::vector<T*> searchByField(const std::string& field,
                                   const std::string& value,
                                   std::vector<T>& container);

    template<typename T>
    void displayAll(const std::vector<T>& container) const;

    // ==================== Statistics ====================
    void displayStatistics() const;
    int getTotalRevenue() const;
    int getPendingPayments() const;

    // ==================== Menu System ====================
    void showMainMenu();
    void showStudentMenu();
    void showFacultyMenu();
    void showEnrollmentMenu();
    void showFeeMenu();
    void showReportsMenu();
};

// Template implementation for generic search
template<typename T>
std::vector<T*> College::searchByField(const std::string& field,
                                         const std::string& value,
                                         std::vector<T>& container) {
    std::vector<T*> results;

    for (auto& item : container) {
        // This would need type-specific implementation
        // For now, return empty results
    }

    return results;
}

template<typename T>
void College::displayAll(const std::vector<T>& container) const {
    for (const auto& item : container) {
        item.displayInfo();
    }
}

#endif // HOSPITAL_H

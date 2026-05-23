/**
 * @file Student.h
 * @brief Student class derived from Person
 * @author MiniMax Agent
 *
 * This class demonstrates:
 * - Inheritance: Extends Person base class
 * - Encapsulation: Private data members with getters/setters
 * - Composition: Contains AcademicRecord objects
 */

#ifndef STUIENT_H
#define STUIENT_H

#include "Person.h"
#include "AcademicRecord.h"
#include <string>
#include <vector>
#include <iostream>
#include <ctime>

/**
 * @brief Student blood types
 */
enum class BloodType {
    A_POSITIVE,
    A_NEGATIVE,
    B_POSITIVE,
    B_NEGATIVE,
    AB_POSITIVE,
    AB_NEGATIVE,
    O_POSITIVE,
    O_NEGATIVE,
    UNKNOWN
};

/**
 * @brief Student status
 */
enum class StudentStatus {
    ACTIVE,
    DISCHARGED,
    ADMITTED,
    CRITICAL,
    DECEASED
};

/**
 * @brief Student class representing a student in the college
 *
 * Demonstrates inheritance by extending the Person class.
 * Uses composition to contain AcademicRecord objects.
 */
class Student : public Person {
private:
    std::string studentId;              // Unique student ID
    std::string bloodType;             // Blood type
    std::string allergies;             // Known allergies
    std::string emergencyContact;      // Emergency contact number
    std::string emergencyContactName;   // Emergency contact person name
    std::vector<std::string> facultyIds; // Primary faculty IDs
    std::vector<AcademicRecord> medicalHistory; // Medical records
    StudentStatus status;               // Current student status
    std::string primaryDiagnosis;       // Primary diagnosis
    std::string insuranceProvider;     // Insurance company name
    std::string insurancePolicyNumber;  // Policy number
    float balance;                     // Outstanding balance

public:
    // Constructors and Destructor
    Student();
    Student(const std::string& studentId, const std::string& id, const std::string& name,
            const std::string& email, const std::string& phone, const std::string& address,
            int age, char gender, const std::string& bloodType, const std::string& allergies);
    ~Student();

    // Overridden pure virtual functions from Person
    void displayInfo() const override;
    std::string getType() const override;

    // Additional getters
    std::string getStudentId() const;
    std::string getBloodTypeString() const;
    std::string getScholarshipStatus() const;
    std::string getEmergencyContact() const;
    std::string getEmergencyContactName() const;
    std::vector<std::string> getFacultyIds() const;
    std::vector<AcademicRecord> getMedicalHistory() const;
    StudentStatus getStatus() const;
    std::string getStatusString() const;
    std::string getPrimaryDiagnosis() const;
    std::string getInsuranceProvider() const;
    std::string getInsurancePolicyNumber() const;
    float getBalance() const;

    // Setters
    void setStudentId(const std::string& studentId);
    void setBloodType(const std::string& bloodType);
    void setScholarshipStatus(const std::string& scholarshipStatus);
    void setEmergencyContact(const std::string& contact);
    void setEmergencyContactName(const std::string& name);
    void setStatus(StudentStatus status);
    void setPrimaryDiagnosis(const std::string& diagnosis);
    void setInsuranceProvider(const std::string& provider);
    void setInsurancePolicyNumber(const std::string& policyNumber);
    void setBalance(float balance);

    // Business methods
    void addFaculty(const std::string& facultyId);
    void removeFaculty(const std::string& facultyId);
    bool hasFaculty(const std::string& facultyId) const;
    void addAcademicRecord(const AcademicRecord& record);
    bool removeAcademicRecord(const std::string& recordId);
    AcademicRecord* findAcademicRecord(const std::string& recordId);
    const AcademicRecord* findAcademicRecord(const std::string& recordId) const;
    void updateBalance(float amount);
    void makePayment(float amount);

    // Student history
    int getRecordCount() const;
    void displayMedicalHistory() const;
    void displayBriefHistory() const;

    // Utility functions
    static BloodType stringToBloodType(const std::string& bloodType);
    std::string getBloodTypeEnum() const;

    // Update student information
    void updateInfo() override;

    // Serialization
    std::string toFileString() const override;
    void fromFileString(const std::string& data) override;

    // Template method for searching
    template<typename T>
    bool matchesCriteria(const std::string& field, const T& value) const;
};

#endif // STUIENT_H

/**
 * @file Faculty.h
 * @brief Faculty class derived from Person
 * @author MiniMax Agent
 *
 * This class demonstrates:
 * - Inheritance: Extends Person base class
 * - Encapsulation: Private data members with getters/setters
 */

#ifndef FACTOR_H
#define FACTOR_H

#include "Person.h"
#include <string>
#include <vector>
#include <iostream>

/**
 * @brief Available medical specializations
 */
enum class Department {
    GENERAL,
    CARDIOLOGY,
    NEUROLOGY,
    ORTHOPEDICS,
    PEDIATRICS,
    DERMATOLOGY,
    PSYCHIATRY,
    RADIOLOGY,
    SURGERY,
    ONCOLOGY,
    UROLOGY,
    GYNECOLOGY,
    ENT,
    OPHTHALMOLOGY,
    ENFACRINOLOGY
};

/**
 * @brief Available qualification levels
 */
enum class Qualification {
    MBBS,
    MD,
    MS,
    DM,
    MCH,
    PHD,
    FELLOWSHIP
};

/**
 * @brief Faculty class representing a faculty in the college
 *
 * Demonstrates inheritance by extending the Person class.
 */
class Faculty : public Person {
private:
    std::string employeeId;           // College employee ID
    Department specialization;    // Medical specialization
    Qualification qualification;       // Educational qualification
    int yearsOfExperience;            // Years of practice
    float consultationFee;             // Fee per consultation
    std::vector<std::string> availableDays;  // Days available for appointments
    std::vector<std::string> studentIds;     // List of student IDs under care
    bool isAvailable;                  // Availability status

public:
    // Constructors and Destructor
    Faculty();
    Faculty(const std::string& employeeId, const std::string& id, const std::string& name,
           const std::string& email, const std::string& phone, const std::string& address,
           int age, char gender, Department specialization, Qualification qualification,
           int yearsOfExperience, float consultationFee);
    ~Faculty();

    // Overridden pure virtual functions from Person
    void displayInfo() const override;
    std::string getType() const override;

    // Additional getters
    std::string getEmployeeId() const;
    Department getDepartment() const;
    Qualification getQualification() const;
    int getYearsOfExperience() const;
    float getConsultationFee() const;
    std::vector<std::string> getAvailableDays() const;
    std::vector<std::string> getStudentIds() const;
    bool getIsAvailable() const;

    // Setters
    void setEmployeeId(const std::string& employeeId);
    void setDepartment(Department specialization);
    void setQualification(Qualification qualification);
    void setYearsOfExperience(int years);
    void setConsultationFee(float fee);
    void setAvailableDays(const std::vector<std::string>& days);
    void setIsAvailable(bool available);

    // Business methods
    void addStudent(const std::string& studentId);
    void removeStudent(const std::string& studentId);
    bool isStudentUnderCare(const std::string& studentId) const;
    int getStudentCount() const;
    void addAvailableDay(const std::string& day);
    void removeAvailableDay(const std::string& day);

    // Utility functions
    std::string getDepartmentString() const;
    std::string getQualificationString() const;
    static Department stringToDepartment(const std::string& spec);
    static Qualification stringToQualification(const std::string& qual);

    // Update faculty information
    void updateInfo() override;
    void displaySchedule() const;

    // Serialization
    std::string toFileString() const override;
    void fromFileString(const std::string& data) override;

    // Template method for searching
    template<typename T>
    bool matchesCriteria(const std::string& field, const T& value) const;
};

#endif // FACTOR_H

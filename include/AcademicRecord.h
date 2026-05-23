/**
 * @file AcademicRecord.h
 * @brief Academic Record class for storing student academic history
 * @author MiniMax Agent
 */

#ifndef MEDICALRECORD_H
#define MEDICALRECORD_H

#include <string>
#include <iostream>
#include <vector>
#include <ctime>

/**
 * @brief Record type
 */
enum class RecordType {
    CONSULTATION,
    LAB_RESULT,
    PRESCRIPTION,
    SURGERY,
    VACCINATION,
    CHECKUP,
    EMERGENCY,
    FOLLOW_UP
};

/**
 * @brief Academic Record class representing a student's medical record
 */
class AcademicRecord {
private:
    std::string recordId;              // Unique record ID
    std::string studentId;             // Student ID
    std::string facultyId;              // Faculty who created the record
    std::string date;                  // Record date
    std::string recordTime;            // Record time
    RecordType type;                  // Type of record
    std::string diagnosis;             // Diagnosis
    std::string symptoms;              // Symptoms observed
    std::string treatment;            // Treatment prescribed
    std::string prescription;         // Medications prescribed
    std::string notes;                // Additional notes
    std::vector<std::string> labTests; // Lab tests ordered
    std::vector<std::string> attachments; // File attachments
    std::string followUpDate;         // Follow-up date if any
    bool isConfidential;              // Confidentiality flag

public:
    // Constructors and Destructor
    AcademicRecord();
    AcademicRecord(const std::string& recordId, const std::string& studentId,
                  const std::string& facultyId, RecordType type,
                  const std::string& diagnosis, const std::string& symptoms);
    ~AcademicRecord();

    // Getters
    std::string getRecordId() const;
    std::string getStudentId() const;
    std::string getFacultyId() const;
    std::string getDate() const;
    std::string getRecordTime() const;
    RecordType getType() const;
    std::string getTypeString() const;
    std::string getDiagnosis() const;
    std::string getSymptoms() const;
    std::string getTreatment() const;
    std::string getPrescription() const;
    std::string getNotes() const;
    std::vector<std::string> getLabTests() const;
    std::vector<std::string> getAttachments() const;
    std::string getFollowUpDate() const;
    bool getIsConfidential() const;

    // Setters
    void setRecordId(const std::string& recordId);
    void setStudentId(const std::string& studentId);
    void setFacultyId(const std::string& facultyId);
    void setDate(const std::string& date);
    void setRecordTime(const std::string& recordTime);
    void setType(RecordType type);
    void setDiagnosis(const std::string& diagnosis);
    void setSymptoms(const std::string& symptoms);
    void setTreatment(const std::string& treatment);
    void setPrescription(const std::string& prescription);
    void setNotes(const std::string& notes);
    void setFollowUpDate(const std::string& followUpDate);
    void setIsConfidential(bool confidential);

    // Business methods
    void addLabTest(const std::string& test);
    void addAttachment(const std::string& attachment);
    void displayRecord() const;
    void displaySummary() const;

    // Utility functions
    static std::string generateRecordId();
    static RecordType stringToRecordType(const std::string& type);
    std::string toFileString() const;
    void fromFileString(const std::string& data);

    // Static data
    static std::vector<std::string> getRecordTypeStrings();
};

#endif // MEDICALRECORD_H

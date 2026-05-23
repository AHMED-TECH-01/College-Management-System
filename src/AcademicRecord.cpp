/**
 * @file AcademicRecord.cpp
 * @brief Implementation of AcademicRecord class
 * @author MiniMax Agent
 */

#include "AcademicRecord.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// Default constructor
AcademicRecord::AcademicRecord() : recordId(""), studentId(""), facultyId(""),
    date(""), recordTime(""), type(RecordType::CONSULTATION), diagnosis(""),
    symptoms(""), treatment(""), prescription(""), notes(""),
    followUpDate(""), isConfidential(false) {
}

// Parameterized constructor
AcademicRecord::AcademicRecord(const std::string& recordId, const std::string& studentId,
                             const std::string& facultyId, RecordType type,
                             const std::string& diagnosis, const std::string& symptoms)
    : recordId(recordId), studentId(studentId), facultyId(facultyId),
      type(type), diagnosis(diagnosis), symptoms(symptoms),
      treatment(""), prescription(""), notes(""),
      followUpDate(""), isConfidential(false) {

    // Set current date and time
    time_t now = ::time(nullptr);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
    date = buf;
    strftime(buf, sizeof(buf), "%H:%M:%S", localtime(&now));
    recordTime = buf;
}

// Destructor
AcademicRecord::~AcademicRecord() {
}

// Getters
std::string AcademicRecord::getRecordId() const {
    return recordId;
}

std::string AcademicRecord::getStudentId() const {
    return studentId;
}

std::string AcademicRecord::getFacultyId() const {
    return facultyId;
}

std::string AcademicRecord::getDate() const {
    return date;
}

std::string AcademicRecord::getRecordTime() const {
    return recordTime;
}

RecordType AcademicRecord::getType() const {
    return type;
}

std::string AcademicRecord::getTypeString() const {
    switch (type) {
        case RecordType::CONSULTATION: return "Consultation";
        case RecordType::LAB_RESULT: return "Lab Result";
        case RecordType::PRESCRIPTION: return "Prescription";
        case RecordType::SURGERY: return "Surgery";
        case RecordType::VACCINATION: return "Vaccination";
        case RecordType::CHECKUP: return "Checkup";
        case RecordType::EMERGENCY: return "Emergency";
        case RecordType::FOLLOW_UP: return "Follow-up";
        default: return "Unknown";
    }
}

std::string AcademicRecord::getDiagnosis() const {
    return diagnosis;
}

std::string AcademicRecord::getSymptoms() const {
    return symptoms;
}

std::string AcademicRecord::getTreatment() const {
    return treatment;
}

std::string AcademicRecord::getPrescription() const {
    return prescription;
}

std::string AcademicRecord::getNotes() const {
    return notes;
}

std::vector<std::string> AcademicRecord::getLabTests() const {
    return labTests;
}

std::vector<std::string> AcademicRecord::getAttachments() const {
    return attachments;
}

std::string AcademicRecord::getFollowUpDate() const {
    return followUpDate;
}

bool AcademicRecord::getIsConfidential() const {
    return isConfidential;
}

// Setters
void AcademicRecord::setRecordId(const std::string& recordId) {
    this->recordId = recordId;
}

void AcademicRecord::setStudentId(const std::string& studentId) {
    this->studentId = studentId;
}

void AcademicRecord::setFacultyId(const std::string& facultyId) {
    this->facultyId = facultyId;
}

void AcademicRecord::setDate(const std::string& date) {
    this->date = date;
}

void AcademicRecord::setRecordTime(const std::string& recordTime) {
    this->recordTime = recordTime;
}

void AcademicRecord::setType(RecordType type) {
    this->type = type;
}

void AcademicRecord::setDiagnosis(const std::string& diagnosis) {
    this->diagnosis = diagnosis;
}

void AcademicRecord::setSymptoms(const std::string& symptoms) {
    this->symptoms = symptoms;
}

void AcademicRecord::setTreatment(const std::string& treatment) {
    this->treatment = treatment;
}

void AcademicRecord::setPrescription(const std::string& prescription) {
    this->prescription = prescription;
}

void AcademicRecord::setNotes(const std::string& notes) {
    this->notes = notes;
}

void AcademicRecord::setFollowUpDate(const std::string& followUpDate) {
    this->followUpDate = followUpDate;
}

void AcademicRecord::setIsConfidential(bool confidential) {
    this->isConfidential = confidential;
}

// Business methods
void AcademicRecord::addLabTest(const std::string& test) {
    labTests.push_back(test);
}

void AcademicRecord::addAttachment(const std::string& attachment) {
    attachments.push_back(attachment);
}

void AcademicRecord::displayRecord() const {
    std::cout << "\n┌────────────────────────────────────────────────────────────┐" << std::endl;
    std::cout << "│                  MEDICAL RECORD                           │" << std::endl;
    std::cout << "├────────────────────────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Record ID: " << recordId << std::endl;
    std::cout << "│ Date/Time: " << date << " " << recordTime << std::endl;
    std::cout << "│ Student ID: " << studentId << std::endl;
    std::cout << "│ Faculty ID: " << facultyId << std::endl;
    std::cout << "│ Type: " << getTypeString() << std::endl;
    std::cout << "├────────────────────────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Symptoms: " << symptoms << std::endl;
    std::cout << "│ Diagnosis: " << diagnosis << std::endl;
    std::cout << "│ Treatment: " << (treatment.empty() ? "N/A" : treatment) << std::endl;
    std::cout << "│ Prescription: " << (prescription.empty() ? "N/A" : prescription) << std::endl;
    if (!labTests.empty()) {
        std::cout << "│ Lab Tests: ";
        for (size_t i = 0; i < labTests.size(); ++i) {
            std::cout << labTests[i];
            if (i < labTests.size() - 1) std::cout << ", ";
        }
        std::cout << std::endl;
    }
    if (!followUpDate.empty()) {
        std::cout << "│ Follow-up: " << followUpDate << std::endl;
    }
    if (!notes.empty()) {
        std::cout << "│ Notes: " << notes << std::endl;
    }
    std::cout << "└────────────────────────────────────────────────────────────┘" << std::endl;
}

void AcademicRecord::displaySummary() const {
    std::cout << "[" << recordId << "] " << date << " | "
              << getTypeString() << " | " << diagnosis << std::endl;
}

// Utility functions
std::string AcademicRecord::generateRecordId() {
    time_t now = ::time(nullptr);
    std::ostringstream oss;
    oss << "REC" << std::put_time(localtime(&now), "%Y%m%d%H%M%S");
    return oss.str();
}

RecordType AcademicRecord::stringToRecordType(const std::string& typeStr) {
    std::string lowerType = typeStr;
    std::transform(lowerType.begin(), lowerType.end(), lowerType.begin(), ::tolower);

    if (lowerType == "consultation") return RecordType::CONSULTATION;
    if (lowerType == "lab" || lowerType == "lab_result") return RecordType::LAB_RESULT;
    if (lowerType == "prescription") return RecordType::PRESCRIPTION;
    if (lowerType == "surgery") return RecordType::SURGERY;
    if (lowerType == "vaccination") return RecordType::VACCINATION;
    if (lowerType == "checkup") return RecordType::CHECKUP;
    if (lowerType == "emergency") return RecordType::EMERGENCY;
    if (lowerType == "follow" || lowerType == "follow_up") return RecordType::FOLLOW_UP;

    return RecordType::CONSULTATION;
}

// Serialization
std::string AcademicRecord::toFileString() const {
    std::ostringstream oss;
    oss << recordId << "|"
        << studentId << "|"
        << facultyId << "|"
        << date << "|"
        << recordTime << "|"
        << static_cast<int>(type) << "|"
        << diagnosis << "|"
        << symptoms << "|"
        << treatment << "|"
        << prescription << "|"
        << notes << "|"
        << followUpDate << "|"
        << (isConfidential ? "1" : "0") << "|";

    // Serialize lab tests
    for (size_t i = 0; i < labTests.size(); ++i) {
        oss << labTests[i];
        if (i < labTests.size() - 1) oss << ",";
    }
    oss << "|";

    // Serialize attachments
    for (size_t i = 0; i < attachments.size(); ++i) {
        oss << attachments[i];
        if (i < attachments.size() - 1) oss << ",";
    }

    return oss.str();
}

void AcademicRecord::fromFileString(const std::string& data) {
    std::istringstream iss(data);
    std::string token;

    std::getline(iss, recordId, '|');
    std::getline(iss, studentId, '|');
    std::getline(iss, facultyId, '|');
    std::getline(iss, date, '|');
    std::getline(iss, recordTime, '|');

    std::getline(iss, token, '|');
    type = static_cast<RecordType>(std::stoi(token));

    std::getline(iss, diagnosis, '|');
    std::getline(iss, symptoms, '|');
    std::getline(iss, treatment, '|');
    std::getline(iss, prescription, '|');
    std::getline(iss, notes, '|');
    std::getline(iss, followUpDate, '|');

    std::getline(iss, token, '|');
    isConfidential = (token == "1");

    // Parse lab tests
    std::getline(iss, token, '|');
    labTests.clear();
    if (!token.empty()) {
        std::istringstream testStream(token);
        std::string test;
        while (std::getline(testStream, test, ',')) {
            labTests.push_back(test);
        }
    }

    // Parse attachments
    std::getline(iss, token);
    attachments.clear();
    if (!token.empty()) {
        std::istringstream attachStream(token);
        std::string attach;
        while (std::getline(attachStream, attach, ',')) {
            attachments.push_back(attach);
        }
    }
}

// Static data
std::vector<std::string> AcademicRecord::getRecordTypeStrings() {
    return {
        "Consultation",
        "Lab Result",
        "Prescription",
        "Surgery",
        "Vaccination",
        "Checkup",
        "Emergency",
        "Follow-up"
    };
}

/**
 * @file Student.cpp
 * @brief Implementation of Student class
 * @author MiniMax Agent
 */

#include "Student.h"
#include <sstream>
#include <algorithm>
#include <iomanip>

// Default constructor
Student::Student() : Person(), studentId(""), bloodType(""), allergies(""),
    emergencyContact(""), emergencyContactName(""), status(StudentStatus::ACTIVE),
    primaryDiagnosis(""), insuranceProvider(""), insurancePolicyNumber(""), balance(0.0f) {
}

// Parameterized constructor
Student::Student(const std::string& studentId, const std::string& id, const std::string& name,
                 const std::string& email, const std::string& phone, const std::string& address,
                 int age, char gender, const std::string& bloodType, const std::string& allergies)
    : Person(id, name, email, phone, address, age, gender),
      studentId(studentId), bloodType(bloodType), allergies(allergies),
      emergencyContact(""), emergencyContactName(""), status(StudentStatus::ACTIVE),
      primaryDiagnosis(""), insuranceProvider(""), insurancePolicyNumber(""), balance(0.0f) {
}

// Destructor
Student::~Student() {
}

// Override displayInfo
void Student::displayInfo() const {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                   STUIENT INFORMATION                     ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║ Student ID: " << studentId << std::endl;
    std::cout << "║ Name: " << name << std::endl;
    std::cout << "║ Age/Gender: " << age << " years / " << gender << std::endl;
    std::cout << "║ Email: " << email << std::endl;
    std::cout << "║ Phone: " << phone << std::endl;
    std::cout << "║ Address: " << address << std::endl;
    std::cout << "║ Program: " << bloodType << std::endl;
    std::cout << "║ Scholarship Status: " << (allergies.empty() ? "None" : allergies) << std::endl;
    std::cout << "║ Emergency Contact: " << emergencyContact;
    if (!emergencyContactName.empty()) {
        std::cout << " (" << emergencyContactName << ")";
    }
    std::cout << std::endl;
    std::cout << "║ Status: " << getStatusString() << std::endl;
    std::cout << "║ Primary Diagnosis: " << (primaryDiagnosis.empty() ? "None" : primaryDiagnosis) << std::endl;
    std::cout << "║ Academic Records: " << medicalHistory.size() << std::endl;
    std::cout << "║ Facultys: " << facultyIds.size() << std::endl;
    std::cout << "║ Balance: $" << std::fixed << std::setprecision(2) << balance << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

// Override getType
std::string Student::getType() const {
    return "Student";
}

// Getters
std::string Student::getStudentId() const {
    return studentId;
}

std::string Student::getBloodTypeString() const {
    return bloodType;
}

std::string Student::getScholarshipStatus() const {
    return allergies;
}

std::string Student::getEmergencyContact() const {
    return emergencyContact;
}

std::string Student::getEmergencyContactName() const {
    return emergencyContactName;
}

std::vector<std::string> Student::getFacultyIds() const {
    return facultyIds;
}

std::vector<AcademicRecord> Student::getMedicalHistory() const {
    return medicalHistory;
}

StudentStatus Student::getStatus() const {
    return status;
}

std::string Student::getStatusString() const {
    switch (status) {
        case StudentStatus::ACTIVE: return "Active";
        case StudentStatus::DISCHARGED: return "Discharged";
        case StudentStatus::ADMITTED: return "Admitted";
        case StudentStatus::CRITICAL: return "Critical";
        case StudentStatus::DECEASED: return "Deceased";
        default: return "Unknown";
    }
}

std::string Student::getPrimaryDiagnosis() const {
    return primaryDiagnosis;
}

std::string Student::getInsuranceProvider() const {
    return insuranceProvider;
}

std::string Student::getInsurancePolicyNumber() const {
    return insurancePolicyNumber;
}

float Student::getBalance() const {
    return balance;
}

// Setters
void Student::setStudentId(const std::string& studentId) {
    this->studentId = studentId;
}

void Student::setBloodType(const std::string& bloodType) {
    this->bloodType = bloodType;
}

void Student::setScholarshipStatus(const std::string& scholarshipStatus) {
    this->allergies = scholarshipStatus;
}

void Student::setEmergencyContact(const std::string& contact) {
    this->emergencyContact = contact;
}

void Student::setEmergencyContactName(const std::string& name) {
    this->emergencyContactName = name;
}

void Student::setStatus(StudentStatus status) {
    this->status = status;
}

void Student::setPrimaryDiagnosis(const std::string& diagnosis) {
    this->primaryDiagnosis = diagnosis;
}

void Student::setInsuranceProvider(const std::string& provider) {
    this->insuranceProvider = provider;
}

void Student::setInsurancePolicyNumber(const std::string& policyNumber) {
    this->insurancePolicyNumber = policyNumber;
}

void Student::setBalance(float balance) {
    this->balance = balance;
}

// Business methods
void Student::addFaculty(const std::string& facultyId) {
    if (!hasFaculty(facultyId)) {
        facultyIds.push_back(facultyId);
    }
}

void Student::removeFaculty(const std::string& facultyId) {
    facultyIds.erase(
        std::remove(facultyIds.begin(), facultyIds.end(), facultyId),
        facultyIds.end()
    );
}

bool Student::hasFaculty(const std::string& facultyId) const {
    return std::find(facultyIds.begin(), facultyIds.end(), facultyId) != facultyIds.end();
}

void Student::addAcademicRecord(const AcademicRecord& record) {
    medicalHistory.push_back(record);
}

bool Student::removeAcademicRecord(const std::string& recordId) {
    auto it = std::remove_if(medicalHistory.begin(), medicalHistory.end(),
        [&recordId](const AcademicRecord& record) {
            return record.getRecordId() == recordId;
        });
    if (it != medicalHistory.end()) {
        medicalHistory.erase(it);
        return true;
    }
    return false;
}

AcademicRecord* Student::findAcademicRecord(const std::string& recordId) {
    for (auto& record : medicalHistory) {
        if (record.getRecordId() == recordId) {
            return &record;
        }
    }
    return nullptr;
}

const AcademicRecord* Student::findAcademicRecord(const std::string& recordId) const {
    for (const auto& record : medicalHistory) {
        if (record.getRecordId() == recordId) {
            return &record;
        }
    }
    return nullptr;
}

void Student::updateBalance(float amount) {
    balance += amount;
    if (balance < 0) balance = 0;
}

void Student::makePayment(float amount) {
    balance -= amount;
    if (balance < 0) balance = 0;
}

// Student history
int Student::getRecordCount() const {
    return static_cast<int>(medicalHistory.size());
}

void Student::displayMedicalHistory() const {
    std::cout << "\n=== Medical History for " << name << " ===" << std::endl;
    if (medicalHistory.empty()) {
        std::cout << "No medical records found." << std::endl;
        return;
    }

    for (const auto& record : medicalHistory) {
        record.displayRecord();
    }
}

void Student::displayBriefHistory() const {
    std::cout << "\n=== Recent Medical History for " << name << " ===" << std::endl;
    if (medicalHistory.empty()) {
        std::cout << "No medical records found." << std::endl;
        return;
    }

    // Show last 5 records
    int count = 0;
    for (auto it = medicalHistory.rbegin(); it != medicalHistory.rend() && count < 5; ++it, ++count) {
        std::cout << "- " << it->getDate() << ": " << it->getDiagnosis() << std::endl;
    }
}

// Utility functions
BloodType Student::stringToBloodType(const std::string& bt) {
    std::string lowerBt = bt;
    std::transform(lowerBt.begin(), lowerBt.end(), lowerBt.begin(), ::tolower);

    if (lowerBt == "a+" || lowerBt == "a pos" || lowerBt == "a_pos") return BloodType::A_POSITIVE;
    if (lowerBt == "a-" || lowerBt == "a neg" || lowerBt == "a_neg") return BloodType::A_NEGATIVE;
    if (lowerBt == "b+" || lowerBt == "b pos" || lowerBt == "b_pos") return BloodType::B_POSITIVE;
    if (lowerBt == "b-" || lowerBt == "b neg" || lowerBt == "b_neg") return BloodType::B_NEGATIVE;
    if (lowerBt == "ab+" || lowerBt == "ab pos" || lowerBt == "ab_pos") return BloodType::AB_POSITIVE;
    if (lowerBt == "ab-" || lowerBt == "ab neg" || lowerBt == "ab_neg") return BloodType::AB_NEGATIVE;
    if (lowerBt == "o+" || lowerBt == "o pos" || lowerBt == "o_pos") return BloodType::O_POSITIVE;
    if (lowerBt == "o-" || lowerBt == "o neg" || lowerBt == "o_neg") return BloodType::O_NEGATIVE;

    return BloodType::UNKNOWN;
}

// Update student information
void Student::updateInfo() {
    Person::updateInfo();

    std::cout << "\n=== Student-Specific Information ===" << std::endl;
    std::cout << "Program [" << bloodType << "]: ";
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty()) bloodType = input;

    std::cout << "Scholarship Status [" << allergies << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) allergies = input;

    std::cout << "Emergency Contact [" << emergencyContact << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) emergencyContact = input;

    std::cout << "Emergency Contact Name [" << emergencyContactName << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) emergencyContactName = input;

    std::cout << "Primary Diagnosis [" << primaryDiagnosis << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) primaryDiagnosis = input;

    std::cout << "Insurance Provider [" << insuranceProvider << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) insuranceProvider = input;

    std::cout << "Insurance Policy Number [" << insurancePolicyNumber << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) insurancePolicyNumber = input;
}

// Serialization
std::string Student::toFileString() const {
    std::ostringstream oss;
    oss << Person::toFileString() << "|"
        << studentId << "|"
        << bloodType << "|"
        << allergies << "|"
        << emergencyContact << "|"
        << emergencyContactName << "|"
        << static_cast<int>(status) << "|"
        << primaryDiagnosis << "|"
        << insuranceProvider << "|"
        << insurancePolicyNumber << "|"
        << balance << "|";

    // Serialize faculty IDs
    for (size_t i = 0; i < facultyIds.size(); ++i) {
        oss << facultyIds[i];
        if (i < facultyIds.size() - 1) oss << ",";
    }
    oss << "|";

    // Serialize medical records count and data
    oss << medicalHistory.size() << "|";
    for (const auto& record : medicalHistory) {
        oss << record.toFileString() << ";;";
    }

    return oss.str();
}

// Deserialization
void Student::fromFileString(const std::string& data) {
    std::istringstream iss(data);
    std::string token;

    // Parse Person fields
    std::getline(iss, token, '|');
    Person::fromFileString(token);

    // Parse Student fields
    std::getline(iss, studentId, '|');
    std::getline(iss, bloodType, '|');
    std::getline(iss, allergies, '|');
    std::getline(iss, emergencyContact, '|');
    std::getline(iss, emergencyContactName, '|');

    std::getline(iss, token, '|');
    status = static_cast<StudentStatus>(std::stoi(token));

    std::getline(iss, primaryDiagnosis, '|');
    std::getline(iss, insuranceProvider, '|');
    std::getline(iss, insurancePolicyNumber, '|');

    std::getline(iss, token, '|');
    balance = std::stof(token);

    // Parse faculty IDs
    std::getline(iss, token, '|');
    facultyIds.clear();
    if (!token.empty()) {
        std::istringstream facultyStream(token);
        std::string did;
        while (std::getline(facultyStream, did, ',')) {
            facultyIds.push_back(did);
        }
    }

    // Parse medical records
    std::getline(iss, token);
    std::istringstream recordsStream(token);
    std::string recordCountStr;
    std::getline(recordsStream, recordCountStr, '|');
    int recordCount = 0;
    try {
        recordCount = std::stoi(recordCountStr);
    } catch (...) {}

    medicalHistory.clear();
    std::string recordsData;
    std::getline(recordsStream, recordsData);
    if (!recordsData.empty()) {
        std::istringstream recordStream(recordsData);
        std::string recordStr;
        while (std::getline(recordStream, recordStr, ';')) {
            if (!recordStr.empty() && recordStr != ";") {
                AcademicRecord record;
                record.fromFileString(recordStr);
                medicalHistory.push_back(record);
            }
        }
    }
}

// Template method implementation
template<typename T>
bool Student::matchesCriteria(const std::string& field, const T& value) const {
    if (field == "status") {
        return status == static_cast<StudentStatus>(value);
    }
    if (field == "bloodtype") {
        BloodType bt = stringToBloodType(bloodType);
        return bt == static_cast<BloodType>(value);
    }
    if (field == "age") {
        return age == static_cast<int>(value);
    }
    return false;
}

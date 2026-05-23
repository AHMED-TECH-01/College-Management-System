/**
 * @file Faculty.cpp
 * @brief Implementation of Faculty class
 * @author MiniMax Agent
 */

#include "Faculty.h"
#include <sstream>
#include <algorithm>
#include <iomanip>

// Default constructor
Faculty::Faculty() : Person(), employeeId(""), specialization(Department::GENERAL),
    qualification(Qualification::MBBS), yearsOfExperience(0), consultationFee(0.0f),
    isAvailable(true) {
}

// Parameterized constructor
Faculty::Faculty(const std::string& employeeId, const std::string& id, const std::string& name,
               const std::string& email, const std::string& phone, const std::string& address,
               int age, char gender, Department specialization, Qualification qualification,
               int yearsOfExperience, float consultationFee)
    : Person(id, name, email, phone, address, age, gender),
      employeeId(employeeId), specialization(specialization), qualification(qualification),
      yearsOfExperience(yearsOfExperience), consultationFee(consultationFee), isAvailable(true) {
}

// Destructor
Faculty::~Faculty() {
}

// Override displayInfo
void Faculty::displayInfo() const {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                    FACTOR INFORMATION                      ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║ Employee ID: " << employeeId << std::endl;
    std::cout << "║ Name: Dr. " << name << std::endl;
    std::cout << "║ Age/Gender: " << age << " years / " << gender << std::endl;
    std::cout << "║ Email: " << email << std::endl;
    std::cout << "║ Phone: " << phone << std::endl;
    std::cout << "║ Address: " << address << std::endl;
    std::cout << "║ Department: " << getDepartmentString() << std::endl;
    std::cout << "║ Qualification: " << getQualificationString() << std::endl;
    std::cout << "║ Experience: " << yearsOfExperience << " years" << std::endl;
    std::cout << "║ Course Fee: $" << std::fixed << std::setprecision(2) << consultationFee << std::endl;
    std::cout << "║ Status: " << (isAvailable ? "Available" : "Not Available") << std::endl;
    std::cout << "║ Students Under Care: " << studentIds.size() << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

// Override getType
std::string Faculty::getType() const {
    return "Faculty";
}

// Getters
std::string Faculty::getEmployeeId() const {
    return employeeId;
}

Department Faculty::getDepartment() const {
    return specialization;
}

Qualification Faculty::getQualification() const {
    return qualification;
}

int Faculty::getYearsOfExperience() const {
    return yearsOfExperience;
}

float Faculty::getConsultationFee() const {
    return consultationFee;
}

std::vector<std::string> Faculty::getAvailableDays() const {
    return availableDays;
}

std::vector<std::string> Faculty::getStudentIds() const {
    return studentIds;
}

bool Faculty::getIsAvailable() const {
    return isAvailable;
}

// Setters
void Faculty::setEmployeeId(const std::string& employeeId) {
    this->employeeId = employeeId;
}

void Faculty::setDepartment(Department specialization) {
    this->specialization = specialization;
}

void Faculty::setQualification(Qualification qualification) {
    this->qualification = qualification;
}

void Faculty::setYearsOfExperience(int years) {
    if (years >= 0) {
        this->yearsOfExperience = years;
    }
}

void Faculty::setConsultationFee(float fee) {
    if (fee >= 0) {
        this->consultationFee = fee;
    }
}

void Faculty::setAvailableDays(const std::vector<std::string>& days) {
    this->availableDays = days;
}

void Faculty::setIsAvailable(bool available) {
    this->isAvailable = available;
}

// Business methods
void Faculty::addStudent(const std::string& studentId) {
    if (!isStudentUnderCare(studentId)) {
        studentIds.push_back(studentId);
    }
}

void Faculty::removeStudent(const std::string& studentId) {
    auto it = std::find(studentIds.begin(), studentIds.end(), studentId);
    if (it != studentIds.end()) {
        studentIds.erase(it);
    }
}

bool Faculty::isStudentUnderCare(const std::string& studentId) const {
    return std::find(studentIds.begin(), studentIds.end(), studentId) != studentIds.end();
}

int Faculty::getStudentCount() const {
    return static_cast<int>(studentIds.size());
}

void Faculty::addAvailableDay(const std::string& day) {
    if (std::find(availableDays.begin(), availableDays.end(), day) == availableDays.end()) {
        availableDays.push_back(day);
    }
}

void Faculty::removeAvailableDay(const std::string& day) {
    availableDays.erase(
        std::remove(availableDays.begin(), availableDays.end(), day),
        availableDays.end()
    );
}

// Convert specialization to string
std::string Faculty::getDepartmentString() const {
    switch (specialization) {
        case Department::GENERAL: return "General Medicine";
        case Department::CARDIOLOGY: return "Cardiology";
        case Department::NEUROLOGY: return "Neurology";
        case Department::ORTHOPEDICS: return "Orthopedics";
        case Department::PEDIATRICS: return "Pediatrics";
        case Department::DERMATOLOGY: return "Dermatology";
        case Department::PSYCHIATRY: return "Psychiatry";
        case Department::RADIOLOGY: return "Radiology";
        case Department::SURGERY: return "Surgery";
        case Department::ONCOLOGY: return "Oncology";
        case Department::UROLOGY: return "Urology";
        case Department::GYNECOLOGY: return "Gynecology";
        case Department::ENT: return "ENT (Ear, Nose, Throat)";
        case Department::OPHTHALMOLOGY: return "Ophthalmology";
        case Department::ENFACRINOLOGY: return "Endocrinology";
        default: return "Unknown";
    }
}

// Convert qualification to string
std::string Faculty::getQualificationString() const {
    switch (qualification) {
        case Qualification::MBBS: return "MBBS";
        case Qualification::MD: return "MD (Faculty of Medicine)";
        case Qualification::MS: return "MS (Master of Surgery)";
        case Qualification::DM: return "DM (Facultyate of Medicine)";
        case Qualification::MCH: return "MCh (Master of Chirurgiae)";
        case Qualification::PHD: return "PhD";
        case Qualification::FELLOWSHIP: return "Fellowship";
        default: return "Unknown";
    }
}

// Convert string to specialization
Department Faculty::stringToDepartment(const std::string& spec) {
    std::string lowerSpec = spec;
    std::transform(lowerSpec.begin(), lowerSpec.end(), lowerSpec.begin(), ::tolower);

    if (lowerSpec == "general") return Department::GENERAL;
    if (lowerSpec == "cardiology") return Department::CARDIOLOGY;
    if (lowerSpec == "neurology") return Department::NEUROLOGY;
    if (lowerSpec == "orthopedics") return Department::ORTHOPEDICS;
    if (lowerSpec == "pediatrics") return Department::PEDIATRICS;
    if (lowerSpec == "dermatology") return Department::DERMATOLOGY;
    if (lowerSpec == "psychiatry") return Department::PSYCHIATRY;
    if (lowerSpec == "radiology") return Department::RADIOLOGY;
    if (lowerSpec == "surgery") return Department::SURGERY;
    if (lowerSpec == "oncology") return Department::ONCOLOGY;
    if (lowerSpec == "urology") return Department::UROLOGY;
    if (lowerSpec == "gynecology") return Department::GYNECOLOGY;
    if (lowerSpec == "ent") return Department::ENT;
    if (lowerSpec == "ophthalmology") return Department::OPHTHALMOLOGY;
    if (lowerSpec == "endocrinology") return Department::ENFACRINOLOGY;

    return Department::GENERAL;
}

// Convert string to qualification
Qualification Faculty::stringToQualification(const std::string& qual) {
    std::string lowerQual = qual;
    std::transform(lowerQual.begin(), lowerQual.end(), lowerQual.begin(), ::tolower);

    if (lowerQual == "mbbs") return Qualification::MBBS;
    if (lowerQual == "md") return Qualification::MD;
    if (lowerQual == "ms") return Qualification::MS;
    if (lowerQual == "dm") return Qualification::DM;
    if (lowerQual == "mch") return Qualification::MCH;
    if (lowerQual == "phd") return Qualification::PHD;
    if (lowerQual == "fellowship") return Qualification::FELLOWSHIP;

    return Qualification::MBBS;
}

// Update faculty information
void Faculty::updateInfo() {
    Person::updateInfo();

    std::cout << "\n=== Faculty-Specific Information ===" << std::endl;
    std::cout << "Years of Experience [" << yearsOfExperience << "]: ";
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty()) {
        try {
            yearsOfExperience = std::stoi(input);
        } catch (...) {}
    }

    std::cout << "Course Fee [" << consultationFee << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        try {
            consultationFee = std::stof(input);
        } catch (...) {}
    }

    std::cout << "Availability (1=Available, 0=Not Available) [" << isAvailable << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        isAvailable = (input == "1");
    }
}

// Display schedule
void Faculty::displaySchedule() const {
    std::cout << "\nFaculty Schedule for Dr. " << name << ":" << std::endl;
    std::cout << "Available Days: ";
    if (availableDays.empty()) {
        std::cout << "Not specified";
    } else {
        for (size_t i = 0; i < availableDays.size(); ++i) {
            std::cout << availableDays[i];
            if (i < availableDays.size() - 1) std::cout << ", ";
        }
    }
    std::cout << std::endl;
}

// Serialization
std::string Faculty::toFileString() const {
    std::ostringstream oss;
    oss << Person::toFileString() << "|"
        << employeeId << "|"
        << static_cast<int>(specialization) << "|"
        << static_cast<int>(qualification) << "|"
        << yearsOfExperience << "|"
        << consultationFee << "|"
        << (isAvailable ? "1" : "0") << "|";

    // Serialize available days
    for (size_t i = 0; i < availableDays.size(); ++i) {
        oss << availableDays[i];
        if (i < availableDays.size() - 1) oss << ",";
    }
    oss << "|";

    // Serialize student IDs
    for (size_t i = 0; i < studentIds.size(); ++i) {
        oss << studentIds[i];
        if (i < studentIds.size() - 1) oss << ",";
    }

    return oss.str();
}

// Deserialization
void Faculty::fromFileString(const std::string& data) {
    std::istringstream iss(data);
    std::string token;

    // Parse Person fields
    std::getline(iss, token, '|');
    Person::fromFileString(token);

    // Parse Faculty fields
    std::getline(iss, employeeId, '|');

    std::getline(iss, token, '|');
    specialization = static_cast<Department>(std::stoi(token));

    std::getline(iss, token, '|');
    qualification = static_cast<Qualification>(std::stoi(token));

    std::getline(iss, token, '|');
    yearsOfExperience = std::stoi(token);

    std::getline(iss, token, '|');
    consultationFee = std::stof(token);

    std::getline(iss, token, '|');
    isAvailable = (token == "1");

    // Parse available days
    std::getline(iss, token, '|');
    availableDays.clear();
    if (!token.empty()) {
        std::istringstream dayStream(token);
        std::string day;
        while (std::getline(dayStream, day, ',')) {
            availableDays.push_back(day);
        }
    }

    // Parse student IDs
    std::getline(iss, token);
    studentIds.clear();
    if (!token.empty()) {
        std::istringstream studentStream(token);
        std::string pid;
        while (std::getline(studentStream, pid, ',')) {
            studentIds.push_back(pid);
        }
    }
}

// Template method implementation
template<typename T>
bool Faculty::matchesCriteria(const std::string& field, const T& value) const {
    if (field == "specialization") {
        return specialization == static_cast<Department>(value);
    }
    if (field == "qualification") {
        return qualification == static_cast<Qualification>(value);
    }
    if (field == "experience") {
        return yearsOfExperience == static_cast<int>(value);
    }
    return false;
}

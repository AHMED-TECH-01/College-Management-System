/**
 * @file Enrollment.cpp
 * @brief Implementation of Enrollment class
 * @author MiniMax Agent
 */

#include "Enrollment.h"
#include <iomanip>
#include <sstream>

// Default constructor
Enrollment::Enrollment() : appointmentId(""), studentId(""), facultyId(""),
    date(""), time(""), reason(""), notes(""), status(EnrollmentStatus::SCHEDULED),
    priority(EnrollmentPriority::NORMAL), createdAt(getCurrentTimestamp()), completedAt("") {
}

// Parameterized constructor
Enrollment::Enrollment(const std::string& appointmentId, const std::string& studentId,
                         const std::string& facultyId, const std::string& date,
                         const std::string& time, const std::string& reason,
                         EnrollmentPriority priority)
    : appointmentId(appointmentId), studentId(studentId), facultyId(facultyId),
      date(date), time(time), reason(reason), notes(""), status(EnrollmentStatus::SCHEDULED),
      priority(priority), createdAt(getCurrentTimestamp()), completedAt("") {
}

// Destructor
Enrollment::~Enrollment() {
}

// Getters
std::string Enrollment::getEnrollmentId() const {
    return appointmentId;
}

std::string Enrollment::getStudentId() const {
    return studentId;
}

std::string Enrollment::getFacultyId() const {
    return facultyId;
}

std::string Enrollment::getDate() const {
    return date;
}

std::string Enrollment::getTime() const {
    return time;
}

std::string Enrollment::getReason() const {
    return reason;
}

std::string Enrollment::getNotes() const {
    return notes;
}

EnrollmentStatus Enrollment::getStatus() const {
    return status;
}

std::string Enrollment::getStatusString() const {
    switch (status) {
        case EnrollmentStatus::SCHEDULED: return "Scheduled";
        case EnrollmentStatus::COMPLETED: return "Completed";
        case EnrollmentStatus::CANCELLED: return "Cancelled";
        case EnrollmentStatus::NO_SHOW: return "No Show";
        case EnrollmentStatus::IN_PROGRESS: return "In Progress";
        default: return "Unknown";
    }
}

EnrollmentPriority Enrollment::getPriority() const {
    return priority;
}

int Enrollment::getPriorityValue() const {
    return static_cast<int>(priority);
}

std::string Enrollment::getCreatedAt() const {
    return createdAt;
}

std::string Enrollment::getCompletedAt() const {
    return completedAt;
}

// Setters
void Enrollment::setEnrollmentId(const std::string& appointmentId) {
    this->appointmentId = appointmentId;
}

void Enrollment::setStudentId(const std::string& studentId) {
    this->studentId = studentId;
}

void Enrollment::setFacultyId(const std::string& facultyId) {
    this->facultyId = facultyId;
}

void Enrollment::setDate(const std::string& date) {
    this->date = date;
}

void Enrollment::setTime(const std::string& time) {
    this->time = time;
}

void Enrollment::setReason(const std::string& reason) {
    this->reason = reason;
}

void Enrollment::setNotes(const std::string& notes) {
    this->notes = notes;
}

void Enrollment::setStatus(EnrollmentStatus status) {
    this->status = status;
}

void Enrollment::setPriority(EnrollmentPriority priority) {
    this->priority = priority;
}

void Enrollment::setCompletedAt(const std::string& completedAt) {
    this->completedAt = completedAt;
}

// Business methods
void Enrollment::cancel() {
    status = EnrollmentStatus::CANCELLED;
    std::cout << "Enrollment " << appointmentId << " has been cancelled." << std::endl;
}

void Enrollment::complete() {
    status = EnrollmentStatus::COMPLETED;
    completedAt = getCurrentTimestamp();
    std::cout << "Enrollment " << appointmentId << " has been completed." << std::endl;
}

void Enrollment::markNoShow() {
    status = EnrollmentStatus::NO_SHOW;
    std::cout << "Enrollment " << appointmentId << " marked as no-show." << std::endl;
}

void Enrollment::updateNotes(const std::string& newNotes) {
    notes = newNotes;
}

// Utility functions
bool Enrollment::isUpcoming() const {
    // Simple check - in production, would compare with current date/time
    return status == EnrollmentStatus::SCHEDULED;
}

bool Enrollment::isPast() const {
    // Simple check - in production, would compare with current date/time
    return status == EnrollmentStatus::COMPLETED ||
           status == EnrollmentStatus::CANCELLED ||
           status == EnrollmentStatus::NO_SHOW;
}

bool Enrollment::isEmergency() const {
    return priority == EnrollmentPriority::EMERGENCY;
}

void Enrollment::displayEnrollment() const {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                 APPOINTMENT DETAILS                       ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║ Enrollment ID: " << appointmentId << std::endl;
    std::cout << "║ Student ID: " << studentId << std::endl;
    std::cout << "║ Faculty ID: " << facultyId << std::endl;
    std::cout << "║ Date: " << date << std::endl;
    std::cout << "║ Time: " << time << std::endl;
    std::cout << "║ Reason: " << reason << std::endl;
    std::cout << "║ Status: " << getStatusString() << std::endl;
    std::cout << "║ Priority: " << (isEmergency() ? "EMERGENCY" : "Normal") << std::endl;
    std::cout << "║ Created: " << createdAt << std::endl;
    if (!notes.empty()) {
        std::cout << "║ Notes: " << notes << std::endl;
    }
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

void Enrollment::displayBrief() const {
    std::cout << "[" << appointmentId << "] "
              << date << " " << time << " | "
              << "Student: " << studentId << " | "
              << "Faculty: " << facultyId << " | "
              << getStatusString();
    if (isEmergency()) {
        std::cout << " | **EMERGENCY**";
    }
    std::cout << std::endl;
}

// Comparison operators
bool Enrollment::operator<(const Enrollment& other) const {
    return priority < other.priority;
}

bool Enrollment::operator>(const Enrollment& other) const {
    return priority > other.priority;
}

bool Enrollment::operator==(const Enrollment& other) const {
    return appointmentId == other.appointmentId;
}

// Serialization
std::string Enrollment::toFileString() const {
    std::ostringstream oss;
    oss << appointmentId << "|"
        << studentId << "|"
        << facultyId << "|"
        << date << "|"
        << time << "|"
        << reason << "|"
        << notes << "|"
        << static_cast<int>(status) << "|"
        << static_cast<int>(priority) << "|"
        << createdAt << "|"
        << completedAt;
    return oss.str();
}

void Enrollment::fromFileString(const std::string& data) {
    std::istringstream iss(data);
    std::string token;

    std::getline(iss, appointmentId, '|');
    std::getline(iss, studentId, '|');
    std::getline(iss, facultyId, '|');
    std::getline(iss, date, '|');
    std::getline(iss, time, '|');
    std::getline(iss, reason, '|');
    std::getline(iss, notes, '|');

    std::getline(iss, token, '|');
    status = static_cast<EnrollmentStatus>(std::stoi(token));

    std::getline(iss, token, '|');
    priority = static_cast<EnrollmentPriority>(std::stoi(token));

    std::getline(iss, createdAt, '|');
    std::getline(iss, completedAt);
}

// Static utility methods
std::string Enrollment::generateEnrollmentId() {
    time_t now = ::time(nullptr);
    std::ostringstream oss;
    oss << "APT" << std::put_time(localtime(&now), "%Y%m%d%H%M%S");
    return oss.str();
}

std::string Enrollment::getCurrentTimestamp() {
    time_t now = ::time(nullptr);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return std::string(buf);
}

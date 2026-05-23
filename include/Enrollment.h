/**
 * @file Enrollment.h
 * @brief Enrollment class for managing faculty-student appointments
 * @author MiniMax Agent
 *
 * This class manages appointments and supports priority queuing for emergencies.
 */

#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
#include <iostream>
#include <ctime>
#include <sstream>

/**
 * @brief Enrollment status
 */
enum class EnrollmentStatus {
    SCHEDULED,
    COMPLETED,
    CANCELLED,
    NO_SHOW,
    IN_PROGRESS
};

/**
 * @brief Enrollment priority (for emergency queue)
 */
enum class EnrollmentPriority {
    LOW = 3,
    NORMAL = 2,
    HIGH = 1,
    EMERGENCY = 0  // Highest priority (processed first)
};

/**
 * @brief Enrollment class representing a scheduled appointment
 */
class Enrollment {
private:
    std::string appointmentId;        // Unique appointment ID
    std::string studentId;            // Student ID
    std::string facultyId;             // Faculty ID
    std::string date;                 // Enrollment date
    std::string time;                 // Enrollment time
    std::string reason;               // Reason for visit
    std::string notes;                // Additional notes
    EnrollmentStatus status;          // Current status
    EnrollmentPriority priority;     // Priority level
    std::string createdAt;            // Creation timestamp
    std::string completedAt;          // Completion timestamp

public:
    // Constructors and Destructor
    Enrollment();
    Enrollment(const std::string& appointmentId, const std::string& studentId,
                 const std::string& facultyId, const std::string& date,
                 const std::string& time, const std::string& reason,
                 EnrollmentPriority priority = EnrollmentPriority::NORMAL);
    ~Enrollment();

    // Getters
    std::string getEnrollmentId() const;
    std::string getStudentId() const;
    std::string getFacultyId() const;
    std::string getDate() const;
    std::string getTime() const;
    std::string getReason() const;
    std::string getNotes() const;
    EnrollmentStatus getStatus() const;
    std::string getStatusString() const;
    EnrollmentPriority getPriority() const;
    int getPriorityValue() const;
    std::string getCreatedAt() const;
    std::string getCompletedAt() const;

    // Setters
    void setEnrollmentId(const std::string& appointmentId);
    void setStudentId(const std::string& studentId);
    void setFacultyId(const std::string& facultyId);
    void setDate(const std::string& date);
    void setTime(const std::string& time);
    void setReason(const std::string& reason);
    void setNotes(const std::string& notes);
    void setStatus(EnrollmentStatus status);
    void setPriority(EnrollmentPriority priority);
    void setCompletedAt(const std::string& completedAt);

    // Business methods
    void cancel();
    void complete();
    void markNoShow();
    void updateNotes(const std::string& notes);

    // Utility functions
    bool isUpcoming() const;
    bool isPast() const;
    bool isEmergency() const;
    void displayEnrollment() const;
    void displayBrief() const;

    // Comparison operators for priority queue
    bool operator<(const Enrollment& other) const;
    bool operator>(const Enrollment& other) const;
    bool operator==(const Enrollment& other) const;

    // Serialization
    std::string toFileString() const;
    void fromFileString(const std::string& data);

    // Static utility
    static std::string generateEnrollmentId();
    static std::string getCurrentTimestamp();
};

/**
 * @brief Emergency appointment queue comparator
 *
 * Lower priority value means higher priority (processed first)
 */
class EmergencyQueueComparator {
public:
    bool operator()(const Enrollment* a, const Enrollment* b) const {
        return a->getPriorityValue() > b->getPriorityValue();
    }
};

#endif // APPOINTMENT_H

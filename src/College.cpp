/**
 * @file College.cpp
 * @brief Implementation of College management system
 * @author MiniMax Agent
 */

#include "College.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <fstream>

// ==================== Singleton Implementation ====================

College* College::instance = nullptr;

College::College() : collegeName("College Management"),
    collegeAddress("123 Healthcare Ave, Medical City"),
    collegePhone("+1-800-COLLEGE-EDU"),
    studentFilePath("data/students.txt"),
    facultyFilePath("data/facultys.txt"),
    appointmentFilePath("data/appointments.txt"),
    billFilePath("data/bills.txt") {
}

College::College(const std::string& name, const std::string& address,
                   const std::string& phone)
    : collegeName(name), collegeAddress(address), collegePhone(phone),
      studentFilePath("data/students.txt"),
      facultyFilePath("data/facultys.txt"),
      appointmentFilePath("data/appointments.txt"),
      billFilePath("data/bills.txt") {
}

College* College::getInstance() {
    if (!instance) {
        instance = new College();
    }
    return instance;
}

College* College::getInstance(const std::string& name, const std::string& address,
                                const std::string& phone) {
    if (!instance) {
        instance = new College(name, address, phone);
    }
    return instance;
}

void College::destroyInstance() {
    if (instance) {
        instance->saveAllData();
        delete instance;
        instance = nullptr;
    }
}

College::~College() {
    saveAllData();
}

// ==================== College Information ====================

std::string College::getCollegeName() const { return collegeName; }
std::string College::getCollegeAddress() const { return collegeAddress; }
std::string College::getCollegePhone() const { return collegePhone; }

void College::setCollegeInfo(const std::string& name, const std::string& address,
                                const std::string& phone) {
    collegeName = name;
    collegeAddress = address;
    collegePhone = phone;
}

// ==================== Student Management ====================

void College::addStudent(const Student& student) {
    // Check for duplicate
    if (findStudent(student.getStudentId())) {
        throw DuplicateEntryException("student", student.getStudentId());
    }
    students.push_back(student);
    std::cout << "Student added successfully: " << student.getName() << std::endl;
}

void College::updateStudent(const std::string& studentId) {
    Student* student = findStudent(studentId);
    if (!student) {
        throw StudentNotFoundException(studentId);
    }
    student->updateInfo();
    std::cout << "Student updated successfully." << std::endl;
}

bool College::deleteStudent(const std::string& studentId) {
    auto it = std::remove_if(students.begin(), students.end(),
        [&studentId](const Student& p) { return p.getStudentId() == studentId; });

    if (it != students.end()) {
        students.erase(it);
        std::cout << "Student deleted successfully." << std::endl;
        return true;
    }
    return false;
}

Student* College::findStudent(const std::string& studentId) {
    for (auto& student : students) {
        if (student.getStudentId() == studentId) {
            return &student;
        }
    }
    return nullptr;
}

const Student* College::findStudent(const std::string& studentId) const {
    for (const auto& student : students) {
        if (student.getStudentId() == studentId) {
            return &student;
        }
    }
    return nullptr;
}

std::vector<Student> College::searchStudents(const std::string& criteria,
                                               const std::string& value) const {
    std::vector<Student> results;
    std::string lowerValue = value;
    std::transform(lowerValue.begin(), lowerValue.end(), lowerValue.begin(), ::tolower);

    for (const auto& student : students) {
        bool match = false;

        if (criteria == "name") {
            std::string name = student.getName();
            std::transform(name.begin(), name.end(), name.begin(), ::tolower);
            match = name.find(lowerValue) != std::string::npos;
        } else if (criteria == "id") {
            match = student.getStudentId() == value;
        } else if (criteria == "phone") {
            match = student.getPhone() == value;
        } else if (criteria == "email") {
            match = student.getEmail() == value;
        }

        if (match) {
            results.push_back(student);
        }
    }
    return results;
}

void College::displayAllStudents() const {
    if (students.empty()) {
        std::cout << "No students found." << std::endl;
        return;
    }

    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                   ALL STUIENTS (" << students.size() << ")                      ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;

    for (const auto& student : students) {
        std::cout << "║ " << std::left << std::setw(12) << student.getStudentId()
                  << std::setw(25) << student.getName().substr(0, 24)
                  << std::setw(15) << student.getStatusString()
                  << std::right << std::setw(8) << "$" << std::fixed
                  << std::setprecision(2) << student.getBalance() << " ║" << std::endl;
    }
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

void College::displayStudentDetails(const std::string& studentId) const {
    const Student* student = findStudent(studentId);
    if (!student) {
        throw StudentNotFoundException(studentId);
    }
    student->displayInfo();
}

int College::getStudentCount() const {
    return static_cast<int>(students.size());
}

// ==================== Faculty Management ====================

void College::addFaculty(const Faculty& faculty) {
    // Check for duplicate
    if (findFaculty(faculty.getEmployeeId())) {
        throw DuplicateEntryException("faculty", faculty.getEmployeeId());
    }
    facultys.push_back(faculty);
    std::cout << "Faculty added successfully: Dr. " << faculty.getName() << std::endl;
}

void College::updateFaculty(const std::string& facultyId) {
    Faculty* faculty = findFaculty(facultyId);
    if (!faculty) {
        throw FacultyNotFoundException(facultyId);
    }
    faculty->updateInfo();
    std::cout << "Faculty updated successfully." << std::endl;
}

bool College::deleteFaculty(const std::string& facultyId) {
    auto it = std::remove_if(facultys.begin(), facultys.end(),
        [&facultyId](const Faculty& d) { return d.getEmployeeId() == facultyId; });

    if (it != facultys.end()) {
        facultys.erase(it);
        std::cout << "Faculty deleted successfully." << std::endl;
        return true;
    }
    return false;
}

Faculty* College::findFaculty(const std::string& facultyId) {
    for (auto& faculty : facultys) {
        if (faculty.getEmployeeId() == facultyId) {
            return &faculty;
        }
    }
    return nullptr;
}

const Faculty* College::findFaculty(const std::string& facultyId) const {
    for (const auto& faculty : facultys) {
        if (faculty.getEmployeeId() == facultyId) {
            return &faculty;
        }
    }
    return nullptr;
}

std::vector<Faculty> College::searchFacultys(const std::string& criteria,
                                             const std::string& value) const {
    std::vector<Faculty> results;
    std::string lowerValue = value;
    std::transform(lowerValue.begin(), lowerValue.end(), lowerValue.begin(), ::tolower);

    for (const auto& faculty : facultys) {
        bool match = false;

        if (criteria == "name") {
            std::string name = faculty.getName();
            std::transform(name.begin(), name.end(), name.begin(), ::tolower);
            match = name.find(lowerValue) != std::string::npos;
        } else if (criteria == "id") {
            match = faculty.getEmployeeId() == value;
        } else if (criteria == "specialization") {
            std::string spec = faculty.getDepartmentString();
            std::transform(spec.begin(), spec.end(), spec.begin(), ::tolower);
            match = spec.find(lowerValue) != std::string::npos;
        }

        if (match) {
            results.push_back(faculty);
        }
    }
    return results;
}

std::vector<Faculty> College::getFacultysByDepartment(Department spec) const {
    std::vector<Faculty> results;
    for (const auto& faculty : facultys) {
        if (faculty.getDepartment() == spec) {
            results.push_back(faculty);
        }
    }
    return results;
}

void College::displayAllFacultys() const {
    if (facultys.empty()) {
        std::cout << "No facultys found." << std::endl;
        return;
    }

    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                   ALL FACTORS (" << facultys.size() << ")                        ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;

    for (const auto& faculty : facultys) {
        std::cout << "║ " << std::left << std::setw(12) << faculty.getEmployeeId()
                  << "Dr. " << std::setw(22) << faculty.getName().substr(0, 20)
                  << std::setw(18) << faculty.getDepartmentString().substr(0, 16)
                  << std::right << std::endl;
    }
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

void College::displayFacultyDetails(const std::string& facultyId) const {
    const Faculty* faculty = findFaculty(facultyId);
    if (!faculty) {
        throw FacultyNotFoundException(facultyId);
    }
    faculty->displayInfo();
}

int College::getFacultyCount() const {
    return static_cast<int>(facultys.size());
}

// ==================== Enrollment Management ====================

void College::bookEnrollment(const Enrollment& appointment) {
    // Verify student and faculty exist
    if (!findStudent(appointment.getStudentId())) {
        throw StudentNotFoundException(appointment.getStudentId());
    }
    if (!findFaculty(appointment.getFacultyId())) {
        throw FacultyNotFoundException(appointment.getFacultyId());
    }

    appointments.push_back(appointment);

    // Add to emergency queue if emergency
    if (appointment.isEmergency()) {
        emergencyQueue.push(appointment);
    }

    std::cout << "Enrollment booked successfully: " << appointment.getEnrollmentId() << std::endl;
}

void College::cancelEnrollment(const std::string& appointmentId) {
    for (auto& appointment : appointments) {
        if (appointment.getEnrollmentId() == appointmentId) {
            appointment.cancel();
            return;
        }
    }
    throw EnrollmentNotFoundException(appointmentId);
}

bool College::updateEnrollment(const std::string& appointmentId,
                                 const Enrollment& updated) {
    for (auto& appointment : appointments) {
        if (appointment.getEnrollmentId() == appointmentId) {
            appointment = updated;
            return true;
        }
    }
    return false;
}

Enrollment* College::findEnrollment(const std::string& appointmentId) {
    for (auto& appointment : appointments) {
        if (appointment.getEnrollmentId() == appointmentId) {
            return &appointment;
        }
    }
    return nullptr;
}

std::vector<Enrollment> College::getStudentEnrollments(const std::string& studentId) const {
    std::vector<Enrollment> results;
    for (const auto& appointment : appointments) {
        if (appointment.getStudentId() == studentId) {
            results.push_back(appointment);
        }
    }
    return results;
}

std::vector<Enrollment> College::getFacultyEnrollments(const std::string& facultyId) const {
    std::vector<Enrollment> results;
    for (const auto& appointment : appointments) {
        if (appointment.getFacultyId() == facultyId) {
            results.push_back(appointment);
        }
    }
    return results;
}

std::vector<Enrollment> College::getUpcomingEnrollments() const {
    std::vector<Enrollment> results;
    for (const auto& appointment : appointments) {
        if (appointment.isUpcoming()) {
            results.push_back(appointment);
        }
    }
    return results;
}

void College::displayAllEnrollments() const {
    if (appointments.empty()) {
        std::cout << "No appointments found." << std::endl;
        return;
    }

    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║               ALL APPOINTMENTS (" << appointments.size() << ")                      ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;

    for (const auto& appointment : appointments) {
        appointment.displayBrief();
    }
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

void College::displayEnrollmentDetails(const std::string& appointmentId) const {
    for (const auto& appointment : appointments) {
        if (appointment.getEnrollmentId() == appointmentId) {
            appointment.displayEnrollment();
            return;
        }
    }
    throw EnrollmentNotFoundException(appointmentId);
}

int College::getEnrollmentCount() const {
    return static_cast<int>(appointments.size());
}

// ==================== Priority Enrollment Management ====================

void College::addToEmergencyQueue(const Enrollment& appointment) {
    emergencyQueue.push(appointment);
}

Enrollment College::getNextEmergency() {
    if (emergencyQueue.empty()) {
        throw CollegeException("Emergency queue is empty");
    }
    Enrollment appointment = emergencyQueue.front();
    emergencyQueue.pop();
    return appointment;
}

bool College::isEmergencyQueueEmpty() const {
    return emergencyQueue.empty();
}

int College::getEmergencyQueueSize() const {
    return static_cast<int>(emergencyQueue.size());
}

void College::processEmergencyQueue() {
    if (emergencyQueue.empty()) {
        std::cout << "No emergencies to process." << std::endl;
        return;
    }

    std::cout << "\n=== Processing Priority Enrollment ===" << std::endl;
    int count = 0;
    while (!emergencyQueue.empty()) {
        Enrollment appointment = emergencyQueue.front();
        emergencyQueue.pop();
        appointment.displayEnrollment();
        ++count;
    }
    std::cout << "Processed " << count << " emergency cases." << std::endl;
}

void College::displayEmergencyQueue() const {
    if (emergencyQueue.empty()) {
        std::cout << "Emergency queue is empty." << std::endl;
        return;
    }

    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║               EMERGENCY QUEUE (" << emergencyQueue.size() << ")                        ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;

    // Create a copy to iterate (queue doesn't support iteration)
    std::queue<Enrollment> tempQueue = emergencyQueue;
    while (!tempQueue.empty()) {
        tempQueue.front().displayBrief();
        tempQueue.pop();
    }
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

// ==================== Academic Records ====================

void College::addAcademicRecord(const std::string& studentId,
                                 const AcademicRecord& record) {
    Student* student = findStudent(studentId);
    if (!student) {
        throw StudentNotFoundException(studentId);
    }
    student->addAcademicRecord(record);
    std::cout << "Medical record added successfully." << std::endl;
}

bool College::removeAcademicRecord(const std::string& studentId,
                                    const std::string& recordId) {
    Student* student = findStudent(studentId);
    if (!student) {
        throw StudentNotFoundException(studentId);
    }
    return student->removeAcademicRecord(recordId);
}

AcademicRecord* College::findAcademicRecord(const std::string& studentId,
                                            const std::string& recordId) {
    Student* student = findStudent(studentId);
    if (!student) {
        return nullptr;
    }
    return student->findAcademicRecord(recordId);
}

void College::displayStudentMedicalHistory(const std::string& studentId) const {
    const Student* student = findStudent(studentId);
    if (!student) {
        throw StudentNotFoundException(studentId);
    }
    student->displayMedicalHistory();
}

// ==================== Fee Management ====================

void College::generateTuitionBill(const std::string& studentId, const FeeStrategy* strategy) {
    Student* student = findStudent(studentId);
    if (!student) {
        throw StudentNotFoundException(studentId);
    }

    TuitionBill bill(TuitionBill::generateBillId(), studentId, student->getName(), strategy);
    bills.push_back(bill);

    std::cout << "Bill generated: " << bill.getBillId() << std::endl;
}

void College::addTuitionBillItem(const std::string& billId, const FeeItem& item) {
    TuitionBill* bill = findTuitionBill(billId);
    if (!bill) {
        throw CollegeException("Bill not found: " + billId);
    }
    bill->addItem(item);
}

bool College::processPayment(const std::string& billId, float amount) {
    TuitionBill* bill = findTuitionBill(billId);
    if (!bill) {
        throw CollegeException("Bill not found: " + billId);
    }
    return bill->makePayment(amount);
}

TuitionBill* College::findTuitionBill(const std::string& billId) {
    for (auto& bill : bills) {
        if (bill.getBillId() == billId) {
            return &bill;
        }
    }
    return nullptr;
}

const TuitionBill* College::findTuitionBill(const std::string& billId) const {
    for (const auto& bill : bills) {
        if (bill.getBillId() == billId) {
            return &bill;
        }
    }
    return nullptr;
}

std::vector<TuitionBill> College::getStudentTuitionBills(const std::string& studentId) const {
    std::vector<TuitionBill> results;
    for (const auto& bill : bills) {
        if (bill.getStudentId() == studentId) {
            results.push_back(bill);
        }
    }
    return results;
}

void College::displayTuitionBillDetails(const std::string& billId) const {
    const TuitionBill* bill = findTuitionBill(billId);
    if (!bill) {
        throw CollegeException("Bill not found: " + billId);
    }
    bill->displayTuitionBill();
}

void College::displayAllTuitionBills() const {
    if (bills.empty()) {
        std::cout << "No bills found." << std::endl;
        return;
    }

    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                    ALL BILLS (" << bills.size() << ")                           ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;

    for (const auto& bill : bills) {
        std::cout << "║ " << std::left << std::setw(12) << bill.getBillId()
                  << std::setw(20) << bill.getStudentName().substr(0, 19)
                  << std::setw(12) << bill.getStatusString()
                  << std::right << std::setw(8) << "$" << std::fixed
                  << std::setprecision(2) << bill.calculateTotal() << " ║" << std::endl;
    }
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

// ==================== File Operations ====================

void College::saveAllData() {
    saveStudents();
    saveFacultys();
    saveEnrollments();
    saveTuitionBills();
    std::cout << "All data saved successfully." << std::endl;
}

void College::loadAllData() {
    loadStudents();
    loadFacultys();
    loadEnrollments();
    loadTuitionBills();
    std::cout << "All data loaded successfully." << std::endl;
}

void College::saveStudents() {
    std::ofstream file(studentFilePath);
    if (!file.is_open()) {
        // Create directory if it doesn't exist
        std::cout << "Creating data directory..." << std::endl;
        std::system("mkdir -p data");
        file.open(studentFilePath);
        if (!file.is_open()) {
            std::cerr << "Error: Could not create student file." << std::endl;
            return;
        }
    }

    for (const auto& student : students) {
        file << student.toFileString() << "\n";
    }
    file.close();
}

void College::saveFacultys() {
    std::ofstream file(facultyFilePath);
    if (!file.is_open()) {
        std::system("mkdir -p data");
        file.open(facultyFilePath);
    }

    for (const auto& faculty : facultys) {
        file << faculty.toFileString() << "\n";
    }
    file.close();
}

void College::saveEnrollments() {
    std::ofstream file(appointmentFilePath);
    if (!file.is_open()) {
        std::system("mkdir -p data");
        file.open(appointmentFilePath);
    }

    for (const auto& appointment : appointments) {
        file << appointment.toFileString() << "\n";
    }
    file.close();
}

void College::saveTuitionBills() {
    std::ofstream file(billFilePath);
    if (!file.is_open()) {
        std::system("mkdir -p data");
        file.open(billFilePath);
    }

    for (const auto& bill : bills) {
        file << bill.toFileString() << "\n";
    }
    file.close();
}

void College::loadStudents() {
    std::ifstream file(studentFilePath);
    if (!file.is_open()) {
        std::cout << "No student data file found. Starting fresh." << std::endl;
        return;
    }

    students.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Student student;
            student.fromFileString(line);
            students.push_back(student);
        }
    }
    file.close();
    std::cout << "Loaded " << students.size() << " students." << std::endl;
}

void College::loadFacultys() {
    std::ifstream file(facultyFilePath);
    if (!file.is_open()) {
        std::cout << "No faculty data file found. Starting fresh." << std::endl;
        return;
    }

    facultys.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Faculty faculty;
            faculty.fromFileString(line);
            facultys.push_back(faculty);
        }
    }
    file.close();
    std::cout << "Loaded " << facultys.size() << " facultys." << std::endl;
}

void College::loadEnrollments() {
    std::ifstream file(appointmentFilePath);
    if (!file.is_open()) {
        std::cout << "No appointment data file found. Starting fresh." << std::endl;
        return;
    }

    appointments.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Enrollment appointment;
            appointment.fromFileString(line);
            appointments.push_back(appointment);
        }
    }
    file.close();
    std::cout << "Loaded " << appointments.size() << " appointments." << std::endl;
}

void College::loadTuitionBills() {
    std::ifstream file(billFilePath);
    if (!file.is_open()) {
        std::cout << "No bill data file found. Starting fresh." << std::endl;
        return;
    }

    bills.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            TuitionBill bill;
            bill.fromFileString(line);
            bills.push_back(bill);
        }
    }
    file.close();
    std::cout << "Loaded " << bills.size() << " bills." << std::endl;
}

void College::exportReport(const std::string& filename,
                            const std::string& reportType) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not create report file." << std::endl;
        return;
    }

    file << "========================================" << std::endl;
    file << "  " << collegeName << " REPORT" << std::endl;
    file << "  Report Type: " << reportType << std::endl;
    file << "========================================" << std::endl;

    if (reportType == "students") {
        file << "\nSTUIENT REPORT\n";
        file << "----------------------------------------\n";
        for (const auto& student : students) {
            file << "ID: " << student.getStudentId() << "\n";
            file << "Name: " << student.getName() << "\n";
            file << "Age: " << student.getAge() << "\n";
            file << "Status: " << student.getStatusString() << "\n";
            file << "Balance: $" << student.getBalance() << "\n";
            file << "----------------------------------------\n";
        }
    } else if (reportType == "facultys") {
        file << "\nFACTOR REPORT\n";
        file << "----------------------------------------\n";
        for (const auto& faculty : facultys) {
            file << "ID: " << faculty.getEmployeeId() << "\n";
            file << "Name: Dr. " << faculty.getName() << "\n";
            file << "Department: " << faculty.getDepartmentString() << "\n";
            file << "Experience: " << faculty.getYearsOfExperience() << " years\n";
            file << "----------------------------------------\n";
        }
    } else if (reportType == "appointments") {
        file << "\nAPPOINTMENT REPORT\n";
        file << "----------------------------------------\n";
        for (const auto& appointment : appointments) {
            file << "ID: " << appointment.getEnrollmentId() << "\n";
            file << "Date: " << appointment.getDate() << " " << appointment.getTime() << "\n";
            file << "Student: " << appointment.getStudentId() << "\n";
            file << "Faculty: " << appointment.getFacultyId() << "\n";
            file << "Status: " << appointment.getStatusString() << "\n";
            file << "----------------------------------------\n";
        }
    } else if (reportType == "billing") {
        file << "\nBILLING REPORT\n";
        file << "----------------------------------------\n";
        for (const auto& bill : bills) {
            file << "Bill ID: " << bill.getBillId() << "\n";
            file << "Student: " << bill.getStudentName() << "\n";
            file << "Total: $" << bill.calculateTotal() << "\n";
            file << "Paid: $" << bill.getPaidAmount() << "\n";
            file << "Balance: $" << bill.calculateBalance() << "\n";
            file << "Status: " << bill.getStatusString() << "\n";
            file << "----------------------------------------\n";
        }
    }

    file << "\nGenerated on: " << Enrollment::getCurrentTimestamp() << std::endl;
    file.close();
    std::cout << "Report exported to: " << filename << std::endl;
}

// ==================== Statistics ====================

void College::displayStatistics() const {
    float totalRevenue = 0.0f;
    float totalPending = 0.0f;
    int pendingCount = 0;

    for (const auto& bill : bills) {
        totalRevenue += bill.getPaidAmount();
        totalPending += bill.calculateBalance();
        if (bill.getStatus() != PaymentStatus::PAID) {
            pendingCount++;
        }
    }

    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                   HOSPITAL STATISTICS                    ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║ Total Students:        " << std::left << std::setw(20) << students.size() << " ║" << std::endl;
    std::cout << "║ Total Facultys:         " << std::left << std::setw(20) << facultys.size() << " ║" << std::endl;
    std::cout << "║ Total Enrollments:     " << std::left << std::setw(20) << appointments.size() << " ║" << std::endl;
    std::cout << "║ Priority Enrollment:       " << std::left << std::setw(20) << emergencyQueue.size() << " ║" << std::endl;
    std::cout << "║ Total Bills:           " << std::left << std::setw(20) << bills.size() << " ║" << std::endl;
    std::cout << "║ Pending Payments:      " << std::left << std::setw(20) << pendingCount << " ║" << std::endl;
    std::cout << "║ Total Revenue:         $" << std::left << std::setw(18) << std::fixed
              << std::setprecision(2) << totalRevenue << " ║" << std::endl;
    std::cout << "║ Total Outstanding:      $" << std::left << std::setw(18)
              << totalPending << " ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

int College::getTotalRevenue() const {
    int total = 0;
    for (const auto& bill : bills) {
        total += static_cast<int>(bill.getPaidAmount());
    }
    return total;
}

int College::getPendingPayments() const {
    int count = 0;
    for (const auto& bill : bills) {
        if (bill.getStatus() != PaymentStatus::PAID) {
            count++;
        }
    }
    return count;
}

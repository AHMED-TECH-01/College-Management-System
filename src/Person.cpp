/**
 * @file Person.cpp
 * @brief Implementation of Person abstract class
 * @author MiniMax Agent
 */

#include "Person.h"
#include <sstream>
#include <algorithm>

// Default constructor
Person::Person() : id(""), name(""), email(""), phone(""), address(""), age(0), gender('M') {
}

// Parameterized constructor
Person::Person(const std::string& id, const std::string& name, const std::string& email,
               const std::string& phone, const std::string& address, int age, char gender)
    : id(id), name(name), email(email), phone(phone), address(address), age(age), gender(gender) {
}

// Destructor
Person::~Person() {
}

// Getters
std::string Person::getId() const {
    return id;
}

std::string Person::getName() const {
    return name;
}

std::string Person::getEmail() const {
    return email;
}

std::string Person::getPhone() const {
    return phone;
}

std::string Person::getAddress() const {
    return address;
}

int Person::getAge() const {
    return age;
}

char Person::getGender() const {
    return gender;
}

// Setters
void Person::setId(const std::string& id) {
    this->id = id;
}

void Person::setName(const std::string& name) {
    this->name = name;
}

void Person::setEmail(const std::string& email) {
    this->email = email;
}

void Person::setPhone(const std::string& phone) {
    this->phone = phone;
}

void Person::setAddress(const std::string& address) {
    this->address = address;
}

void Person::setAge(int age) {
    if (age >= 0 && age <= 150) {
        this->age = age;
    }
}

void Person::setGender(char gender) {
    gender = toupper(gender);
    if (gender == 'M' || gender == 'F' || gender == 'O') {
        this->gender = gender;
    }
}

// Update personal information
void Person::updateInfo() {
    std::cout << "\n=== Update Personal Information ===" << std::endl;

    std::cout << "Name [" << name << "]: ";
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty()) name = input;

    std::cout << "Email [" << email << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) email = input;

    std::cout << "Phone [" << phone << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) phone = input;

    std::cout << "Address [" << address << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) address = input;

    std::cout << "Age [" << age << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        try {
            age = std::stoi(input);
        } catch (...) {
            std::cout << "Invalid age format. Keeping previous value." << std::endl;
        }
    }

    std::cout << "Gender (M/F/O) [" << gender << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        setGender(input[0]);
    }
}

// Validate email format
bool Person::validateEmail() const {
    if (email.empty()) return false;

    size_t atPos = email.find('@');
    size_t dotPos = email.find('.', atPos);

    return (atPos != std::string::npos &&
            dotPos != std::string::npos &&
            atPos < dotPos &&
            atPos > 0);
}

// Validate phone format (basic validation)
bool Person::validatePhone() const {
    if (phone.empty()) return false;

    // Check if all characters are digits or common phone symbols
    for (char c : phone) {
        if (!isdigit(c) && c != '+' && c != '-' && c != '(' && c != ')' && c != ' ') {
            return false;
        }
    }
    return phone.length() >= 10;
}

// Serialization for file storage
std::string Person::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << name << "|" << email << "|" << phone << "|"
        << address << "|" << age << "|" << gender;
    return oss.str();
}

// Deserialization from file storage
void Person::fromFileString(const std::string& data) {
    std::istringstream iss(data);
    std::getline(iss, id, '|');
    std::getline(iss, name, '|');
    std::getline(iss, email, '|');
    std::getline(iss, phone, '|');
    std::getline(iss, address, '|');

    std::string ageStr;
    std::getline(iss, ageStr, '|');
    try {
        age = std::stoi(ageStr);
    } catch (...) {
        age = 0;
    }

    std::string genderStr;
    std::getline(iss, genderStr);
    if (!genderStr.empty()) {
        gender = genderStr[0];
    }
}

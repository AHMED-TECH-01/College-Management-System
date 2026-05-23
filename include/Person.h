/**
 * @file Person.h
 * @brief Abstract base class for all persons in the college system
 * @author MiniMax Agent
 *
 * This class demonstrates:
 * - Abstraction: Pure virtual functions
 * - Encapsulation: Private data members with getters/setters
 */

#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

/**
 * @brief Abstract base class representing a person in the college system
 *
 * This class uses abstraction by defining pure virtual functions that
 * must be implemented by derived classes.
 */
class Person {
protected:
    std::string id;           // Unique identifier
    std::string name;          // Person's full name
    std::string email;         // Contact email
    std::string phone;         // Contact phone number
    std::string address;       // Residential address
    int age;                   // Person's age
    char gender;              // Gender: M, F, O (Other)

public:
    // Constructor and Destructor
    Person();
    Person(const std::string& id, const std::string& name, const std::string& email,
           const std::string& phone, const std::string& address, int age, char gender);
    virtual ~Person();

    // Pure virtual functions - making this an abstract class
    virtual void displayInfo() const = 0;
    virtual std::string getType() const = 0;

    // Encapsulation - Getters
    std::string getId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::string getAddress() const;
    int getAge() const;
    char getGender() const;

    // Encapsulation - Setters
    void setId(const std::string& id);
    void setName(const std::string& name);
    void setEmail(const std::string& email);
    void setPhone(const std::string& phone);
    void setAddress(const std::string& address);
    void setAge(int age);
    void setGender(char gender);

    // Utility functions
    virtual void updateInfo();
    bool validateEmail() const;
    bool validatePhone() const;

    // Serialization
    virtual std::string toFileString() const;
    virtual void fromFileString(const std::string& data);
};

#endif // PERSON_H

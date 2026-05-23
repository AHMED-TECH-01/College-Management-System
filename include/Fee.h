/**
 * @file Fee.h
 * @brief Fee system with polymorphic billing strategies
 * @author MiniMax Agent
 *
 * This file demonstrates:
 * - Polymorphism: Virtual functions for different billing strategies
 * - Abstract classes: Base FeeStrategy class
 * - Multiple inheritance patterns for billing
 */

#ifndef BILLING_H
#define BILLING_H

#include <string>
#include <iostream>
#include <vector>
#include <ctime>

/**
 * @brief Fee item types
 */
enum class FeeItemType {
    CONSULTATION,
    PROCEDURE,
    MEDICATION,
    LAB_TEST,
    ROOM_CHARGE,
    NURSING_CHARGE,
    SURGERY,
    EMERGENCY,
    EQUIPMENT,
    OTHER
};

/**
 * @brief Payment status
 */
enum class PaymentStatus {
    PENDING,
    PARTIAL,
    PAID,
    OVERDUE,
    CANCELLED
};

/**
 * @brief Payment method
 */
enum class PaymentMethod {
    CASH,
    CREDIT_CARD,
    DEBIT_CARD,
    INSURANCE,
    ONLINE,
    CHECK
};

/**
 * @brief Abstract base class for billing strategies
 *
 * Demonstrates polymorphism through virtual functions.
 */
class FeeStrategy {
public:
    virtual ~FeeStrategy() = default;

    // Pure virtual function - must be implemented by derived classes
    virtual float calculateTotal(float baseAmount) const = 0;
    virtual float getDiscount() const = 0;
    virtual std::string getStrategyName() const = 0;

    // Virtual function with default implementation
    virtual std::string getDescription() const {
        return "Standard billing strategy";
    }
};

/**
 * @brief Regular billing - no discount
 */
class RegularFee : public FeeStrategy {
public:
    float calculateTotal(float baseAmount) const override;
    float getDiscount() const override;
    std::string getStrategyName() const override;
};

/**
 * @brief Student billing - 20% discount
 */
class ScholarshipFee : public FeeStrategy {
public:
    float calculateTotal(float baseAmount) const override;
    float getDiscount() const override;
    std::string getStrategyName() const override;
    std::string getDescription() const override;
};

/**
 * @brief Senior citizen billing - 30% discount
 */
class SeniorFee : public FeeStrategy {
public:
    float calculateTotal(float baseAmount) const override;
    float getDiscount() const override;
    std::string getStrategyName() const override;
    std::string getDescription() const override;
};

/**
 * @brief Insurance billing - variable discount
 */
class InsuranceFee : public FeeStrategy {
private:
    float coveragePercentage;
    float deductible;

public:
    InsuranceFee(float coverage = 80.0f, float deductible = 100.0f);

    float calculateTotal(float baseAmount) const override;
    float getDiscount() const override;
    std::string getStrategyName() const override;
    std::string getDescription() const override;

    void setCoveragePercentage(float coverage);
    void setDeductible(float deductible);
};

/**
 * @brief Emergency billing - additional emergency fee
 */
class EmergencyFee : public FeeStrategy {
private:
    float emergencyFee;

public:
    EmergencyFee(float emergencyFee = 500.0f);

    float calculateTotal(float baseAmount) const override;
    float getDiscount() const override;
    std::string getStrategyName() const override;
    std::string getDescription() const override;

    void setEmergencyFee(float fee);
};

/**
 * @brief Fee item
 */
class FeeItem {
private:
    std::string itemId;
    FeeItemType type;
    std::string description;
    float amount;
    int quantity;

public:
    FeeItem();
    FeeItem(const std::string& itemId, FeeItemType type,
                const std::string& description, float amount, int quantity = 1);

    std::string getItemId() const;
    FeeItemType getType() const;
    std::string getTypeString() const;
    std::string getDescription() const;
    float getAmount() const;
    int getQuantity() const;
    float getTotal() const;

    void setItemId(const std::string& itemId);
    void setType(FeeItemType type);
    void setDescription(const std::string& description);
    void setAmount(float amount);
    void setQuantity(int quantity);

    static std::string typeToString(FeeItemType type);
};

/**
 * @brief TuitionBill class - represents a student fee invoice
 */
class TuitionBill {
private:
    std::string billId;
    std::string studentId;
    std::string studentName;
    std::vector<FeeItem> items;
    const FeeStrategy* strategy;
    PaymentStatus status;
    PaymentMethod paymentMethod;
    std::string createdAt;
    std::string dueDate;
    std::string paidAt;
    float taxRate;
    float discountAmount;
    float paidAmount;

public:
    TuitionBill();
    TuitionBill(const std::string& billId, const std::string& studentId,
         const std::string& studentName, const FeeStrategy* strategy);
    ~TuitionBill();

    // Getters
    std::string getBillId() const;
    std::string getStudentId() const;
    std::string getStudentName() const;
    std::vector<FeeItem> getItems() const;
    PaymentStatus getStatus() const;
    std::string getStatusString() const;
    PaymentMethod getPaymentMethod() const;
    std::string getCreatedAt() const;
    std::string getDueDate() const;
    std::string getPaidAt() const;
    float getTaxRate() const;
    float getDiscountAmount() const;
    float getPaidAmount() const;

    // Setters
    void setBillId(const std::string& billId);
    void setStudentId(const std::string& studentId);
    void setStudentName(const std::string& studentName);
    void setStrategy(const FeeStrategy* strategy);
    void setStatus(PaymentStatus status);
    void setPaymentMethod(PaymentMethod method);
    void setDueDate(const std::string& dueDate);
    void setTaxRate(float rate);

    // Business methods
    void addItem(const FeeItem& item);
    void removeItem(const std::string& itemId);
    float calculateSubtotal() const;
    float calculateDiscount() const;
    float calculateTax() const;
    float calculateTotal() const;
    float calculateBalance() const;
    bool makePayment(float amount);
    void generateReceipt() const;

    // Utility
    void displayTuitionBill() const;
    std::string toFileString() const;
    void fromFileString(const std::string& data);

    static std::string generateBillId();
};

#endif // BILLING_H

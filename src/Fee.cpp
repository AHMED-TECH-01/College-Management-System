/**
 * @file Fee.cpp
 * @brief Implementation of Fee system with polymorphic strategies
 * @author MiniMax Agent
 */

#include "Fee.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// ==================== Fee Strategies ====================

// RegularFee implementation
float RegularFee::calculateTotal(float baseAmount) const {
    return baseAmount;
}

float RegularFee::getDiscount() const {
    return 0.0f;
}

std::string RegularFee::getStrategyName() const {
    return "Regular";
}

// ScholarshipFee implementation
float ScholarshipFee::calculateTotal(float baseAmount) const {
    return baseAmount * 0.80f; // 20% discount
}

float ScholarshipFee::getDiscount() const {
    return 20.0f;
}

std::string ScholarshipFee::getStrategyName() const {
    return "Student";
}

std::string ScholarshipFee::getDescription() const {
    return "20% discount for students with valid ID";
}

// SeniorFee implementation
float SeniorFee::calculateTotal(float baseAmount) const {
    return baseAmount * 0.70f; // 30% discount
}

float SeniorFee::getDiscount() const {
    return 30.0f;
}

std::string SeniorFee::getStrategyName() const {
    return "Senior Citizen";
}

std::string SeniorFee::getDescription() const {
    return "30% discount for senior citizens (65+)";
}

// InsuranceFee implementation
InsuranceFee::InsuranceFee(float coverage, float deductible)
    : coveragePercentage(coverage), deductible(deductible) {
}

float InsuranceFee::calculateTotal(float baseAmount) const {
    if (baseAmount <= deductible) {
        return baseAmount; // Pay full amount up to deductible
    }
    float afterDeductible = baseAmount - deductible;
    return deductible + (afterDeductible * (100.0f - coveragePercentage) / 100.0f);
}

float InsuranceFee::getDiscount() const {
    return 100.0f - coveragePercentage;
}

std::string InsuranceFee::getStrategyName() const {
    return "Insurance";
}

std::string InsuranceFee::getDescription() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1)
        << coveragePercentage << "% coverage, $" << deductible << " deductible";
    return oss.str();
}

void InsuranceFee::setCoveragePercentage(float coverage) {
    if (coverage >= 0 && coverage <= 100) {
        coveragePercentage = coverage;
    }
}

void InsuranceFee::setDeductible(float deductible) {
    if (deductible >= 0) {
        this->deductible = deductible;
    }
}

// EmergencyFee implementation
EmergencyFee::EmergencyFee(float emergencyFee)
    : emergencyFee(emergencyFee) {
}

float EmergencyFee::calculateTotal(float baseAmount) const {
    return baseAmount + emergencyFee;
}

float EmergencyFee::getDiscount() const {
    return 0.0f;
}

std::string EmergencyFee::getStrategyName() const {
    return "Emergency";
}

std::string EmergencyFee::getDescription() const {
    std::ostringstream oss;
    oss << "Additional $" << std::fixed << std::setprecision(2) << emergencyFee
        << " emergency fee applied";
    return oss.str();
}

void EmergencyFee::setEmergencyFee(float fee) {
    if (fee >= 0) {
        emergencyFee = fee;
    }
}

// ==================== FeeItem ====================

FeeItem::FeeItem() : itemId(""), type(FeeItemType::OTHER),
    description(""), amount(0.0f), quantity(1) {
}

FeeItem::FeeItem(const std::string& itemId, FeeItemType type,
                         const std::string& description, float amount, int quantity)
    : itemId(itemId), type(type), description(description),
      amount(amount), quantity(quantity) {
}

std::string FeeItem::getItemId() const { return itemId; }
FeeItemType FeeItem::getType() const { return type; }
std::string FeeItem::getDescription() const { return description; }
float FeeItem::getAmount() const { return amount; }
int FeeItem::getQuantity() const { return quantity; }

float FeeItem::getTotal() const {
    return amount * quantity;
}

void FeeItem::setItemId(const std::string& itemId) { this->itemId = itemId; }
void FeeItem::setType(FeeItemType type) { this->type = type; }
void FeeItem::setDescription(const std::string& description) { this->description = description; }
void FeeItem::setAmount(float amount) { this->amount = amount; }
void FeeItem::setQuantity(int quantity) { this->quantity = quantity; }

std::string FeeItem::typeToString(FeeItemType type) {
    switch (type) {
        case FeeItemType::CONSULTATION: return "Consultation";
        case FeeItemType::PROCEDURE: return "Procedure";
        case FeeItemType::MEDICATION: return "Medication";
        case FeeItemType::LAB_TEST: return "Lab Test";
        case FeeItemType::ROOM_CHARGE: return "Room Charge";
        case FeeItemType::NURSING_CHARGE: return "Nursing Charge";
        case FeeItemType::SURGERY: return "Surgery";
        case FeeItemType::EMERGENCY: return "Emergency";
        case FeeItemType::EQUIPMENT: return "Equipment";
        case FeeItemType::OTHER: return "Other";
        default: return "Unknown";
    }
}

// ==================== TuitionBill ====================

TuitionBill::TuitionBill() : studentId(""), studentName(""), strategy(nullptr),
    status(PaymentStatus::PENDING), paymentMethod(PaymentMethod::CASH),
    taxRate(0.0f), discountAmount(0.0f), paidAmount(0.0f) {

    time_t now = time(nullptr);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    createdAt = buf;

    // Set due date to 30 days from now
    struct tm due = *localtime(&now);
    due.tm_mday += 30;
    mktime(&due);
    strftime(buf, sizeof(buf), "%Y-%m-%d", &due);
    dueDate = buf;
}

TuitionBill::TuitionBill(const std::string& billId, const std::string& studentId,
           const std::string& studentName, const FeeStrategy* strategy)
    : billId(billId), studentId(studentId), studentName(studentName),
      strategy(strategy), status(PaymentStatus::PENDING),
      paymentMethod(PaymentMethod::CASH), taxRate(0.0f),
      discountAmount(0.0f), paidAmount(0.0f) {

    time_t now = time(nullptr);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    createdAt = buf;

    struct tm due = *localtime(&now);
    due.tm_mday += 30;
    mktime(&due);
    strftime(buf, sizeof(buf), "%Y-%m-%d", &due);
    dueDate = buf;
}

TuitionBill::~TuitionBill() {
}

// Getters
std::string TuitionBill::getBillId() const { return billId; }
std::string TuitionBill::getStudentId() const { return studentId; }
std::string TuitionBill::getStudentName() const { return studentName; }
std::vector<FeeItem> TuitionBill::getItems() const { return items; }
PaymentStatus TuitionBill::getStatus() const { return status; }
std::string TuitionBill::getCreatedAt() const { return createdAt; }
std::string TuitionBill::getDueDate() const { return dueDate; }
std::string TuitionBill::getPaidAt() const { return paidAt; }
float TuitionBill::getTaxRate() const { return taxRate; }
float TuitionBill::getDiscountAmount() const { return discountAmount; }
float TuitionBill::getPaidAmount() const { return paidAmount; }

std::string TuitionBill::getStatusString() const {
    switch (status) {
        case PaymentStatus::PENDING: return "Pending";
        case PaymentStatus::PARTIAL: return "Partially Paid";
        case PaymentStatus::PAID: return "Paid";
        case PaymentStatus::OVERDUE: return "Overdue";
        case PaymentStatus::CANCELLED: return "Cancelled";
        default: return "Unknown";
    }
}

PaymentMethod TuitionBill::getPaymentMethod() const { return paymentMethod; }

// Setters
void TuitionBill::setBillId(const std::string& billId) { this->billId = billId; }
void TuitionBill::setStudentId(const std::string& studentId) { this->studentId = studentId; }
void TuitionBill::setStudentName(const std::string& studentName) { this->studentName = studentName; }
void TuitionBill::setStrategy(const FeeStrategy* strategy) { this->strategy = strategy; }
void TuitionBill::setStatus(PaymentStatus status) { this->status = status; }
void TuitionBill::setPaymentMethod(PaymentMethod method) { this->paymentMethod = method; }
void TuitionBill::setDueDate(const std::string& dueDate) { this->dueDate = dueDate; }
void TuitionBill::setTaxRate(float rate) { this->taxRate = rate; }

// Business methods
void TuitionBill::addItem(const FeeItem& item) {
    items.push_back(item);
}

void TuitionBill::removeItem(const std::string& itemId) {
    items.erase(
        std::remove_if(items.begin(), items.end(),
            [&itemId](const FeeItem& item) {
                return item.getItemId() == itemId;
            }),
        items.end()
    );
}

float TuitionBill::calculateSubtotal() const {
    float subtotal = 0.0f;
    for (const auto& item : items) {
        subtotal += item.getTotal();
    }
    return subtotal;
}

float TuitionBill::calculateDiscount() const {
    if (strategy) {
        return calculateSubtotal() * (strategy->getDiscount() / 100.0f);
    }
    return 0.0f;
}

float TuitionBill::calculateTax() const {
    return (calculateSubtotal() - calculateDiscount()) * (taxRate / 100.0f);
}

float TuitionBill::calculateTotal() const {
    if (strategy) {
        float subtotal = calculateSubtotal();
        return strategy->calculateTotal(subtotal) + calculateTax();
    }
    return calculateSubtotal() + calculateTax();
}

float TuitionBill::calculateBalance() const {
    return calculateTotal() - paidAmount;
}

bool TuitionBill::makePayment(float amount) {
    paidAmount += amount;
    float balance = calculateBalance();

    if (balance <= 0.01f) { // Small tolerance for floating point
        status = PaymentStatus::PAID;
        time_t now = time(nullptr);
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        paidAt = buf;
        return true;
    } else if (paidAmount > 0) {
        status = PaymentStatus::PARTIAL;
        return true;
    }
    return false;
}

void TuitionBill::generateReceipt() const {
    std::cout << "\n";
    std::cout << "============================================================" << std::endl;
    std::cout << "                      PAYMENT RECEIPT                       " << std::endl;
    std::cout << "============================================================" << std::endl;
    std::cout << "Bill ID: " << billId << std::endl;
    std::cout << "Student: " << studentName << " (" << studentId << ")" << std::endl;
    std::cout << "Date: " << createdAt << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << std::left << std::setw(40) << "Description" << std::right << std::setw(15) << "Amount" << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;

    for (const auto& item : items) {
        std::cout << std::left << std::setw(40) << item.getDescription()
                  << std::right << std::setw(15) << std::fixed << std::setprecision(2)
                  << item.getTotal() << std::endl;
    }

    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << std::left << std::setw(40) << "Subtotal:"
              << std::right << std::setw(15) << std::fixed << std::setprecision(2)
              << calculateSubtotal() << std::endl;

    if (strategy && strategy->getDiscount() > 0) {
        std::cout << std::left << std::setw(40) << ("Discount (" + strategy->getStrategyName() + "):")
                  << std::right << std::setw(15) << "-" << calculateDiscount() << std::endl;
    }

    if (taxRate > 0) {
        std::cout << std::left << std::setw(40) << ("Tax (" + std::to_string(static_cast<int>(taxRate)) + "%):")
                  << std::right << std::setw(15) << calculateTax() << std::endl;
    }

    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << std::left << std::setw(40) << "TOTAL:"
              << std::right << std::setw(15) << calculateTotal() << std::endl;
    std::cout << std::left << std::setw(40) << "Paid:"
              << std::right << std::setw(15) << paidAmount << std::endl;
    std::cout << std::left << std::setw(40) << "Balance:"
              << std::right << std::setw(15) << calculateBalance() << std::endl;
    std::cout << "============================================================" << std::endl;
    std::cout << "Status: " << getStatusString() << std::endl;
    std::cout << "============================================================" << std::endl;
}

void TuitionBill::displayTuitionBill() const {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                       BILL DETAILS                         ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║ Bill ID: " << billId << std::endl;
    std::cout << "║ Student: " << studentName << " (" << studentId << ")" << std::endl;
    std::cout << "║ Created: " << createdAt << std::endl;
    std::cout << "║ Due Date: " << dueDate << std::endl;
    std::cout << "║ Status: " << getStatusString() << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║ ITEMS:" << std::endl;

    for (const auto& item : items) {
        std::cout << "║   - " << item.getDescription() << ": $"
                  << std::fixed << std::setprecision(2) << item.getTotal() << std::endl;
    }

    std::cout << "╠════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║ Subtotal: $" << std::fixed << std::setprecision(2) << calculateSubtotal() << std::endl;
    if (strategy && strategy->getDiscount() > 0) {
        std::cout << "║ Discount (" << strategy->getStrategyName() << "): -$" << calculateDiscount() << std::endl;
    }
    if (taxRate > 0) {
        std::cout << "║ Tax (" << taxRate << "%): $" << calculateTax() << std::endl;
    }
    std::cout << "║ TOTAL: $" << calculateTotal() << std::endl;
    std::cout << "║ Paid: $" << paidAmount << std::endl;
    std::cout << "║ Balance: $" << calculateBalance() << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
}

// Utility
std::string TuitionBill::generateBillId() {
    time_t now = time(nullptr);
    std::ostringstream oss;
    oss << "BILL" << std::put_time(localtime(&now), "%Y%m%d%H%M%S");
    return oss.str();
}

// Serialization
std::string TuitionBill::toFileString() const {
    std::ostringstream oss;
    oss << billId << "|"
        << studentId << "|"
        << studentName << "|"
        << static_cast<int>(status) << "|"
        << static_cast<int>(paymentMethod) << "|"
        << createdAt << "|"
        << dueDate << "|"
        << paidAt << "|"
        << taxRate << "|"
        << discountAmount << "|"
        << paidAmount << "|";

    // Serialize items
    for (size_t i = 0; i < items.size(); ++i) {
        const auto& item = items[i];
        oss << item.getItemId() << "," << static_cast<int>(item.getType())
            << "," << item.getDescription() << "," << item.getAmount()
            << "," << item.getQuantity();
        if (i < items.size() - 1) oss << ";";
    }

    return oss.str();
}

void TuitionBill::fromFileString(const std::string& data) {
    std::istringstream iss(data);
    std::string token;

    std::getline(iss, billId, '|');
    std::getline(iss, studentId, '|');
    std::getline(iss, studentName, '|');

    std::getline(iss, token, '|');
    status = static_cast<PaymentStatus>(std::stoi(token));

    std::getline(iss, token, '|');
    paymentMethod = static_cast<PaymentMethod>(std::stoi(token));

    std::getline(iss, createdAt, '|');
    std::getline(iss, dueDate, '|');
    std::getline(iss, paidAt, '|');

    std::getline(iss, token, '|');
    taxRate = std::stof(token);

    std::getline(iss, token, '|');
    discountAmount = std::stof(token);

    std::getline(iss, token, '|');
    paidAmount = std::stof(token);

    // Parse items
    std::getline(iss, token);
    items.clear();
    if (!token.empty()) {
        std::istringstream itemStream(token);
        std::string itemStr;
        while (std::getline(itemStream, itemStr, ';')) {
            std::istringstream issItem(itemStr);
            std::string itemId, typeStr, desc, amountStr, qtyStr;

            std::getline(issItem, itemId, ',');
            std::getline(issItem, typeStr, ',');
            std::getline(issItem, desc, ',');
            std::getline(issItem, amountStr, ',');
            std::getline(issItem, qtyStr, ',');

            FeeItem item;
            item.setItemId(itemId);
            item.setType(static_cast<FeeItemType>(std::stoi(typeStr)));
            item.setDescription(desc);
            item.setAmount(std::stof(amountStr));
            item.setQuantity(std::stoi(qtyStr));
            items.push_back(item);
        }
    }
}

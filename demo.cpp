#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <ctime>
#include <algorithm>

enum class CallType { Incoming, Outgoing, Missed };

class Contact {
public:
    Contact(std::string name, std::string number) {
        if (name.empty() || number.empty()) {
            throw std::invalid_argument("Name and number cannot be empty");  // Bug 1 Fix
        }
        this->name = name;
        this->number = number;
    }
    std::string getName() const { return name; }
    std::string getNumber() const { return number; }
private:
    std::string name, number;
};

class CallHistoryEntry {
public:
    CallHistoryEntry(Contact contact, time_t timestamp, int duration, CallType type)
        : contact(contact), timestamp(timestamp), duration(duration), type(type) {}

    time_t getStartTime() const { return timestamp; }
    CallType getType() const { return type; }
    int getDuration() const { return duration; }
    std::string getContactName() const { return contact.getName(); }
    std::string getContactNumber() const { return contact.getNumber(); }

private:
    Contact contact;
    time_t timestamp;
    int duration;
    CallType type;
};

class PhoneApplication {
public:
    void addContact(const Contact& contact) {
        for (const auto& c : contacts) {
            if (c.getNumber() == contact.getNumber()) return;  // Bug 2 Fix: prevent duplicates
        }
        contacts.push_back(contact);
    }

    void makeCall(const std::string& number) {
        for (const auto& contact : contacts) {
            if (contact.getNumber() == number) {
                currentCall = std::make_shared<CallHistoryEntry>(
                    contact, std::time(nullptr), 0, CallType::Incoming
                );  // known number = Incoming
                return;
            }
        }
        // Unknown number = Outgoing
        Contact unknown("Unknown", number);
        currentCall = std::make_shared<CallHistoryEntry>(
            unknown, std::time(nullptr), 0, CallType::Outgoing
        );  // Bug 3 Fix
    }

    void endCall() {
        if (!currentCall) return;
        time_t endTime = std::time(nullptr);
        int duration = static_cast<int>(endTime - currentCall->getStartTime());  // Bug 4 Fix
        CallHistoryEntry finalCall(
            Contact(currentCall->getContactName(), currentCall->getContactNumber()),
            currentCall->getStartTime(),
            duration,
            currentCall->getType()
        );
        callHistory.push_back(finalCall);
        currentCall.reset();
    }

    std::vector<CallHistoryEntry> getRecentCalls(int count) {
        std::sort(callHistory.begin(), callHistory.end(),
            [](const CallHistoryEntry& a, const CallHistoryEntry& b) {
                return a.getStartTime() > b.getStartTime();  // Bug 5 Fix: newest to oldest
            });

        if (count > callHistory.size()) count = callHistory.size();
        return std::vector<CallHistoryEntry>(callHistory.begin(), callHistory.begin() + count);
    }

private:
    std::vector<Contact> contacts;
    std::vector<CallHistoryEntry> callHistory;
    std::shared_ptr<CallHistoryEntry> currentCall;
};
    
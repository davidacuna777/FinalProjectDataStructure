#include "User.h"

User::User() : identification(0), name(""), age(0), cardBalance(0.0) {}

User::User(int id, const std::string& userName, int userAge, double balance)
    : identification(id), name(userName), age(userAge), cardBalance(balance) {}

int User::getIdentification() const {
    return identification;
}

std::string User::getName() const {
    return name;
}

int User::getAge() const {
    return age;
}

double User::getCardBalance() const {
    return cardBalance;
}

void User::setIdentification(int id) {
    identification = id;
}

void User::setName(const std::string& userName) {
    name = userName;
}

void User::setAge(int userAge) {
    age = userAge;
}

void User::setCardBalance(double balance) {
    cardBalance = balance;
}

bool User::operator<(const User& other) const {
    return identification < other.identification;
}

bool User::operator>(const User& other) const {
    return identification > other.identification;
}

bool User::operator==(const User& other) const {
    return identification == other.identification;
}

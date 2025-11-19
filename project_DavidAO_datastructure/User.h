#pragma once
#include <string>

class User {
private:
    int identification;
    std::string name;
    int age;
    double cardBalance;

public:
    User();
    User(int id, const std::string& userName, int userAge, double balance);
    
    int getIdentification() const;
    std::string getName() const;
    int getAge() const;
    double getCardBalance() const;
    
    void setIdentification(int id);
    void setName(const std::string& userName);
    void setAge(int userAge);
    void setCardBalance(double balance);
    
    bool operator<(const User& other) const;
    bool operator>(const User& other) const;
    bool operator==(const User& other) const;
};

#pragma once
#include <string>

enum class UserRole {
    Standard = 0,
    Admin = 1
};

class User {
private:
    std::string username;
    std::string password;
    UserRole role;

public:
    User() : username(""), password(""), role(UserRole::Standard) {}
    User(const std::string& user, const std::string& pass, UserRole userRole);

    std::string GetUsername() const;
    UserRole GetRole() const;
    std::string GetRoleString() const;
    bool IsAdmin() const;
    bool VerifyPassword(const std::string& pass) const;
};

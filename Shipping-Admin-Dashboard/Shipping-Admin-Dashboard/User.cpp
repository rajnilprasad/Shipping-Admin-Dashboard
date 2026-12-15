#include "User.h"

User::User(const std::string& user, const std::string& pass, UserRole userRole)
    : username(user), password(pass), role(userRole) {
}

std::string User::GetUsername() const { return username; }
UserRole User::GetRole() const { return role; }

std::string User::GetRoleString() const {
    return (role == UserRole::Admin) ? "ADMIN" : "USER";
}

bool User::IsAdmin() const {
    return role == UserRole::Admin;
}

bool User::VerifyPassword(const std::string& pass) const {
    return password == pass;
}

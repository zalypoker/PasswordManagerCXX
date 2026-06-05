#include "EntryActions.h"
#include <iostream>
#include <stdexcept>
#include <string>

PasswordEntry createEntry(const std::string &service, const std::string &login,
                          const std::string &password) {
  if (service.empty()) {
    throw std::runtime_error("Service name cannot be empty.");
  }

  if (login.empty()) {
    throw std::runtime_error("Login cannot be empty.");
  }

  if (password.empty()) {
    throw std::runtime_error("Password cannot be empty.");
  }

  PasswordEntry entry;
  entry.service = service;
  entry.login = login;
  entry.password = password;

  return entry;
}

void addEntry(std::vector<PasswordEntry> &entries) {
  std::string service;
  std::string login;
  std::string password;

  std::cout << "Service: ";
  std::getline(std::cin, service);

  std::cout << "Login: ";
  std::getline(std::cin, login);

  std::cout << "Password: ";
  std::getline(std::cin, password);

  PasswordEntry entry = createEntry(service, login, password);

  entries.push_back(entry);

  std::cout << "Entry added.\n";
}

void showEntry(const std::vector<PasswordEntry> &entries) {
  if (entries.empty()) {
    throw std::runtime_error("No entries to show.");
  }

  std::cout << "Enter entry number: ";

  std::string input;
  std::getline(std::cin, input);

  int number;

  try {
    number = std::stoi(input);
  } catch (...) {
    throw std::runtime_error("Invalid input. Please enter a number.");
  }

  int index = number - 1;

  if (index < 0 || index >= static_cast<int>(entries.size())) {
    throw std::runtime_error("Invalid entry number.");
  }

  const PasswordEntry &entry = entries[index];

  std::cout << "\nService: " << entry.service << "\n";
  std::cout << "Login: " << entry.login << "\n";
  std::cout << "Password: " << entry.password << "\n";
}

void editEntry(std::vector<PasswordEntry> &entries) {
  if (entries.empty()) {
    throw std::runtime_error("No entries to edit.");
  }

  std::cout << "Enter entry number to edit: ";

  std::string input;
  std::getline(std::cin, input);

  int number;

  try {
    number = std::stoi(input);
  } catch (...) {
    throw std::runtime_error("Invalid input. Please enter a number.");
  }

  int index = number - 1;

  if (index < 0 || index >= static_cast<int>(entries.size())) {
    throw std::runtime_error("Invalid entry number.");
  }

  PasswordEntry &entry = entries[index];

  std::cout << "\nCurrent entry:\n";
  std::cout << "Service: " << entry.service << "\n";
  std::cout << "Login: " << entry.login << "\n";
  std::cout << "Password: " << entry.password << "\n";

  std::cout << "\nWhat do you want to edit?\n";
  std::cout << "1. Service\n";
  std::cout << "2. Login\n";
  std::cout << "3. Password\n";
  std::cout << "0. Cancel\n";
  std::cout << "Choose option: ";

  std::string choice;
  std::getline(std::cin, choice);

  if (choice == "1") {
    std::cout << "New service: ";

    std::string newService;
    std::getline(std::cin, newService);

    if (newService.empty()) {
      throw std::runtime_error("Service name cannot be empty.");
    }

    entry.service = newService;
    std::cout << "Entry updated.\n";

  } else if (choice == "2") {
    std::cout << "New login: ";

    std::string newLogin;
    std::getline(std::cin, newLogin);

    if (newLogin.empty()) {
      throw std::runtime_error("Login cannot be empty.");
    }

    entry.login = newLogin;
    std::cout << "Entry updated.\n";

  } else if (choice == "3") {
    std::cout << "New password: ";

    std::string newPassword;
    std::getline(std::cin, newPassword);

    if (newPassword.empty()) {
      throw std::runtime_error("Password cannot be empty.");
    }

    entry.password = newPassword;
    std::cout << "Entry updated.\n";

  } else if (choice == "0") {
    std::cout << "Edit cancelled.\n";

  } else {
    throw std::runtime_error("Unknown option.");
  }
}

void deleteEntry(std::vector<PasswordEntry> &entries) {
  if (entries.empty()) {
    throw std::runtime_error("No entries to delete.");
  }

  std::cout << "Enter entry number to delete: ";

  std::string input;
  std::getline(std::cin, input);

  int number;

  try {
    number = std::stoi(input);
  } catch (...) {
    throw std::runtime_error("Invalid input. Please enter a number.");
  }

  int index = number - 1;

  if (index < 0 || index >= static_cast<int>(entries.size())) {
    throw std::runtime_error("Invalid entry number.");
  }

  std::cout << "Deleting entry: " << entries[index].service << "\n";

  entries.erase(entries.begin() + index);

  std::cout << "Entry deleted.\n";
}
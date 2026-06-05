#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "EntryActions.h"
#include "FileStorage.h"
#include "MasterPassword.h"
#include "PasswordEntry.h"
#include "PasswordGenerator.h"

void mainMenu() {
  std::cout << "\n=== Password Manager ===\n";
  std::cout << "1. Add entry\n";
  std::cout << "2. List services\n";
  std::cout << "3. Generate password\n";
  std::cout << "0. Exit\n";
  std::cout << "Choose option: ";
}

void listServices(const std::vector<PasswordEntry> &entries) {
  if (entries.empty()) {
    std::cout << "No entries yet.\n";
    return;
  }

  std::cout << "\nSaved services:\n";

  for (size_t i = 0; i < entries.size(); ++i) {
    std::cout << i + 1 << ". " << entries[i].service << "\n";
  }
}

void servicesMenu(std::vector<PasswordEntry> &entries) {
  if (entries.empty()) {
    std::cout << "No entries yet.\n";
    return;
  }

  while (true) {
    listServices(entries);

    std::cout << "\nService actions:\n";
    std::cout << "1. Show entry\n";
    std::cout << "2. Delete entry\n";
    std::cout << "3. Edit entry\n";
    std::cout << "0. Back to main menu\n";
    std::cout << "Choose option: ";

    std::string choice;
    std::getline(std::cin, choice);

    try {
      if (choice == "1") {
        showEntry(entries);
      } else if (choice == "2") {
        deleteEntry(entries);

        if (entries.empty()) {
          std::cout << "No entries left. Returning to main menu.\n";
          break;
        }
      } else if (choice == "3") {
        editEntry(entries);
      } else if (choice == "0") {
        break;
      } else {
        throw std::runtime_error("Unknown option.");
      }
    } catch (const std::exception &error) {
      std::cout << "Error: " << error.what() << "\n";
    }
  }
}

int main() {
  std::vector<PasswordEntry> entries;

  try {
    setupOrVerifyMasterPassword();
  } catch (const std::exception &error) {
    std::cout << "Access error: " << error.what() << "\n";
    return 1;
  }

  try {
    loadFromFile(entries);
  } catch (const std::exception &error) {
    std::cout << "Error while loading vault: " << error.what() << "\n";
  }

  while (true) {
    mainMenu();

    std::string choice;
    std::getline(std::cin, choice);

    try {
      if (choice == "1") {
        addEntry(entries);
      } else if (choice == "2") {
        servicesMenu(entries);
      } else if (choice == "3") {
        generatePasswordMenu();
      } else if (choice == "0") {
        saveToFile(entries);
        std::cout << "Goodbye!\n";
        break;
      } else {
        throw std::runtime_error("Unknown option.");
      }
    } catch (const std::exception &error) {
      std::cout << "Error: " << error.what() << "\n";
    }
  }

  return 0;
}
#include "MasterPassword.h"
#include "json.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using json = nlohmann::json;

namespace {
const std::string MASTER_FILE = "master.json";

bool masterFileExists() {
  std::ifstream file(MASTER_FILE);
  return file.is_open();
}

void createMasterPassword() {
  std::string password;
  std::string confirmation;

  std::cout << "No master password found.\n";
  std::cout << "Create master password: ";
  std::getline(std::cin, password);

  if (password.empty()) {
    throw std::runtime_error("Master password cannot be empty.");
  }

  std::cout << "Confirm master password: ";
  std::getline(std::cin, confirmation);

  if (password != confirmation) {
    throw std::runtime_error("Master passwords do not match.");
  }

  json masterJson;
  masterJson["masterPassword"] = password;

  std::ofstream file(MASTER_FILE);

  if (!file.is_open()) {
    throw std::runtime_error("Cannot create master password file.");
  }

  file << masterJson.dump(4);

  if (!file) {
    throw std::runtime_error("Cannot write master password file.");
  }

  file.close();

  std::cout << "Master password created.\n";
}

void verifyMasterPassword() {
  std::ifstream file(MASTER_FILE);

  if (!file.is_open()) {
    throw std::runtime_error("Cannot open master password file.");
  }

  json masterJson;

  try {
    file >> masterJson;
  } catch (...) {
    throw std::runtime_error(
        "Master password file is corrupted or has invalid JSON syntax.");
  }

  if (!masterJson.contains("masterPassword")) {
    throw std::runtime_error(
        "Master password file is corrupted: missing masterPassword field.");
  }

  if (!masterJson["masterPassword"].is_string()) {
    throw std::runtime_error(
        "Master password file is corrupted: masterPassword must be a string.");
  }

  std::string savedPassword = masterJson["masterPassword"].get<std::string>();

  std::string inputPassword;

  std::cout << "Enter master password: ";
  std::getline(std::cin, inputPassword);

  if (inputPassword != savedPassword) {
    throw std::runtime_error("Invalid master password.");
  }

  std::cout << "Access granted.\n";
}
} // namespace

void setupOrVerifyMasterPassword() {
  if (!masterFileExists()) {
    createMasterPassword();
    return;
  }

  while (true) {
    try {
      verifyMasterPassword();
      return;
    } catch (const std::exception &error) {
      std::cout << "Access error: " << error.what() << "\n";
      std::cout << "Try again.\n";
    }
  }
}
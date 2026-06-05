#include "PasswordGenerator.h"

#include <iostream>
#include <random>
#include <stdexcept>

std::string generatePassword() {
  const int passwordLength = 20;

  const std::string characters = "abcdefghijklmnopqrstuvwxyz"
                                 "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                 "0123456789"
                                 "!@#$%^&*()-_=+[]{};:,.<>?";

  if (characters.empty()) {
    throw std::runtime_error("Character set for password generation is empty.");
  }

  std::random_device randomDevice;
  std::mt19937 generator(randomDevice());

  std::uniform_int_distribution<size_t> distribution(0, characters.size() - 1);

  std::string password;

  for (int i = 0; i < passwordLength; ++i) {
    password += characters[distribution(generator)];
  }

  return password;
}

void generatePasswordMenu() {
  std::string password = generatePassword();

  std::cout << "\nGenerated password:\n";
  std::cout << password << "\n";
}
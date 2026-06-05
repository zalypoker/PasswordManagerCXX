#pragma once

#include <string>

/**
 * @brief Generates a random password.
 *
 * The generated password has a fixed length and consists of lowercase letters,
 * uppercase letters, digits and special characters.
 *
 * @return Generated password string.
 *
 * @throws std::runtime_error If the character set for generation is empty.
 */
std::string generatePassword();

/**
 * @brief Generates and prints a password using the console interface.
 *
 * The function calls generatePassword() and displays the generated password
 * to the user.
 *
 * @throws std::runtime_error If password generation fails.
 */
void generatePasswordMenu();
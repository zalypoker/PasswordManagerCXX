#pragma once

#include <string>

/**
 * @brief Represents one password manager entry.
 *
 * The structure stores all user data related to one service account:
 * service name, login and password.
 */
struct PasswordEntry {
  /**
   * @brief Service name.
   *
   * For example: "github", "gmail", "vk".
   */
  std::string service;

  /**
   * @brief Login or username for the service.
   *
   * This field may contain an email, username or other account identifier.
   */
  std::string login;

  /**
   * @brief Password for the service account.
   */
  std::string password;
};
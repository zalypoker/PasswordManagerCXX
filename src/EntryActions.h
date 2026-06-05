#pragma once

#include <string>
#include <vector>

#include "PasswordEntry.h"

/**
 * @brief Creates a password entry from the provided field values.
 *
 * The function validates that all fields are not empty and returns
 * a fully initialized PasswordEntry object.
 *
 * @param service Service name.
 * @param login Login or username for the service.
 * @param password Password for the service account.
 *
 * @return Created password entry.
 *
 * @throws std::runtime_error If service, login or password is empty.
 */
PasswordEntry createEntry(const std::string &service, const std::string &login,
                          const std::string &password);

/**
 * @brief Adds a new password entry using console input.
 *
 * The function asks the user to enter service, login and password,
 * validates the data and adds the created entry to the entries list.
 *
 * @param entries List of password entries to which the new entry will be added.
 *
 * @throws std::runtime_error If any entered field is empty.
 */
void addEntry(std::vector<PasswordEntry> &entries);

/**
 * @brief Shows full information about a selected password entry.
 *
 * The function asks the user to enter the entry number and then prints
 * the selected service, login and password.
 *
 * @param entries List of password entries.
 *
 * @throws std::runtime_error If the list is empty, input is not a number
 * or the selected entry number is invalid.
 */
void showEntry(const std::vector<PasswordEntry> &entries);

/**
 * @brief Edits one field of a selected password entry.
 *
 * The function asks the user to select an entry and then choose which field
 * should be changed: service, login or password.
 *
 * @param entries List of password entries where the selected entry will be
 * modified.
 *
 * @throws std::runtime_error If the list is empty, input is invalid,
 * the selected entry number is invalid or the new value is empty.
 */
void editEntry(std::vector<PasswordEntry> &entries);

/**
 * @brief Deletes a selected password entry.
 *
 * The function asks the user to enter the entry number and removes
 * the selected entry from the entries list.
 *
 * @param entries List of password entries from which the selected entry will be
 * removed.
 *
 * @throws std::runtime_error If the list is empty, input is not a number
 * or the selected entry number is invalid.
 */
void deleteEntry(std::vector<PasswordEntry> &entries);
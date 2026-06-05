#pragma once

#include <vector>

#include "PasswordEntry.h"
#include "json.hpp"

/**
 * @brief Converts password entries to JSON format.
 *
 * The function serializes a list of PasswordEntry objects into a JSON object
 * with the "entries" array.
 *
 * @param entries List of password entries to serialize.
 *
 * @return JSON object containing serialized password entries.
 */
nlohmann::json entriesToJson(const std::vector<PasswordEntry> &entries);

/**
 * @brief Converts JSON data to password entries.
 *
 * The function validates the JSON structure and converts the "entries" array
 * into a list of PasswordEntry objects.
 *
 * @param vaultJson JSON object containing password entries.
 *
 * @return List of password entries loaded from JSON.
 *
 * @throws std::runtime_error If the JSON structure is invalid,
 * required fields are missing or fields have wrong types.
 */
std::vector<PasswordEntry> jsonToEntries(const nlohmann::json &vaultJson);

/**
 * @brief Saves password entries to a JSON file.
 *
 * The function serializes entries to JSON and writes them to vault.json.
 *
 * @param entries List of password entries to save.
 *
 * @throws std::runtime_error If the file cannot be opened or written.
 */
void saveToFile(const std::vector<PasswordEntry> &entries);

/**
 * @brief Loads password entries from a JSON file.
 *
 * The function reads vault.json, validates its structure and fills
 * the provided entries list. If the file does not exist, the function
 * leaves the list unchanged.
 *
 * @param entries List that will be filled with loaded password entries.
 *
 * @throws std::runtime_error If vault.json contains invalid JSON
 * or has an invalid structure.
 */
void loadFromFile(std::vector<PasswordEntry> &entries);
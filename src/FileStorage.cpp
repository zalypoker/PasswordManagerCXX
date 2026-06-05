#include "FileStorage.h"
#include "json.hpp"

#include <fstream>
#include <stdexcept>

using json = nlohmann::json;

json entriesToJson(const std::vector<PasswordEntry> &entries) {
  json vaultJson;
  vaultJson["entries"] = json::array();

  for (const PasswordEntry &entry : entries) {
    json entryJson;

    entryJson["service"] = entry.service;
    entryJson["login"] = entry.login;
    entryJson["password"] = entry.password;

    vaultJson["entries"].push_back(entryJson);
  }

  return vaultJson;
}

std::vector<PasswordEntry> jsonToEntries(const json &vaultJson) {
  if (!vaultJson.contains("entries")) {
    throw std::runtime_error(
        "Vault JSON file is corrupted: missing entries field.");
  }

  if (!vaultJson["entries"].is_array()) {
    throw std::runtime_error(
        "Vault JSON file is corrupted: entries must be an array.");
  }

  std::vector<PasswordEntry> entries;

  for (const json &entryJson : vaultJson["entries"]) {
    if (!entryJson.is_object()) {
      throw std::runtime_error(
          "Vault JSON file is corrupted: entry must be an object.");
    }

    if (!entryJson.contains("service") || !entryJson.contains("login") ||
        !entryJson.contains("password")) {
      throw std::runtime_error(
          "Vault JSON file is corrupted: entry has missing fields.");
    }

    if (!entryJson["service"].is_string() || !entryJson["login"].is_string() ||
        !entryJson["password"].is_string()) {
      throw std::runtime_error(
          "Vault JSON file is corrupted: entry fields must be strings.");
    }

    PasswordEntry entry;

    entry.service = entryJson["service"].get<std::string>();
    entry.login = entryJson["login"].get<std::string>();
    entry.password = entryJson["password"].get<std::string>();

    entries.push_back(entry);
  }

  return entries;
}

void saveToFile(const std::vector<PasswordEntry> &entries) {
  json vaultJson = entriesToJson(entries);

  std::ofstream file("vault.json");

  if (!file.is_open()) {
    throw std::runtime_error("Cannot open vault.json for writing.");
  }

  file << vaultJson.dump(4);

  if (!file) {
    throw std::runtime_error("Error while writing to vault.json.");
  }

  file.close();
}

void loadFromFile(std::vector<PasswordEntry> &entries) {
  std::ifstream file("vault.json");

  if (!file.is_open()) {
    return;
  }

  json vaultJson;

  try {
    file >> vaultJson;
  } catch (...) {
    throw std::runtime_error(
        "Vault JSON file is corrupted or has invalid JSON syntax.");
  }

  entries = jsonToEntries(vaultJson);

  file.close();
}
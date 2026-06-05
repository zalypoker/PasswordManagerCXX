#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "EntryActions.h"
#include "FileStorage.h"
#include "PasswordGenerator.h"

#include <string>
#include <vector>
#include <stdexcept>

TEST_CASE("createEntry creates valid password entry") {
    PasswordEntry entry = createEntry("github", "user@mail.com", "qwerty123");

    CHECK(entry.service == "github");
    CHECK(entry.login == "user@mail.com");
    CHECK(entry.password == "qwerty123");
}

TEST_CASE("createEntry throws if service is empty") {
    CHECK_THROWS_AS(
        createEntry("", "user@mail.com", "qwerty123"),
        std::runtime_error
    );
}

TEST_CASE("createEntry throws if login is empty") {
    CHECK_THROWS_AS(
        createEntry("github", "", "qwerty123"),
        std::runtime_error
    );
}

TEST_CASE("createEntry throws if password is empty") {
    CHECK_THROWS_AS(
        createEntry("github", "user@mail.com", ""),
        std::runtime_error
    );
}

TEST_CASE("generatePassword uses only allowed characters") {
    std::string password = generatePassword();

    const std::string allowedCharacters =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%^&*()-_=+[]{};:,.<>?";

    for (char character : password) {
        CHECK(allowedCharacters.find(character) != std::string::npos);
    }
}

TEST_CASE("entriesToJson converts entries to JSON") {
    std::vector<PasswordEntry> entries;

    entries.push_back(createEntry("github", "user@mail.com", "pass123"));

    nlohmann::json vaultJson = entriesToJson(entries);

    REQUIRE(vaultJson.contains("entries"));
    REQUIRE(vaultJson["entries"].is_array());
    REQUIRE(vaultJson["entries"].size() == 1);

    CHECK(vaultJson["entries"][0]["service"] == "github");
    CHECK(vaultJson["entries"][0]["login"] == "user@mail.com");
    CHECK(vaultJson["entries"][0]["password"] == "pass123");
}

TEST_CASE("jsonToEntries converts JSON to entries") {
    nlohmann::json vaultJson;

    vaultJson["entries"] = nlohmann::json::array();
    vaultJson["entries"].push_back({
        {"service", "github"},
        {"login", "user@mail.com"},
        {"password", "pass123"}
    });

    std::vector<PasswordEntry> entries = jsonToEntries(vaultJson);

    REQUIRE(entries.size() == 1);

    CHECK(entries[0].service == "github");
    CHECK(entries[0].login == "user@mail.com");
    CHECK(entries[0].password == "pass123");
}

TEST_CASE("jsonToEntries throws if entries field is missing") {
    nlohmann::json vaultJson;

    CHECK_THROWS_AS(
        jsonToEntries(vaultJson),
        std::runtime_error
    );
}

TEST_CASE("jsonToEntries throws if entries is not array") {
    nlohmann::json vaultJson;

    vaultJson["entries"] = "not array";

    CHECK_THROWS_AS(
        jsonToEntries(vaultJson),
        std::runtime_error
    );
}

TEST_CASE("jsonToEntries throws if entry has missing fields") {
    nlohmann::json vaultJson;

    vaultJson["entries"] = nlohmann::json::array();
    vaultJson["entries"].push_back({
        {"service", "github"},
        {"login", "user@mail.com"}
    });

    CHECK_THROWS_AS(
        jsonToEntries(vaultJson),
        std::runtime_error
    );
}

TEST_CASE("jsonToEntries throws if entry fields have wrong types") {
    nlohmann::json vaultJson;

    vaultJson["entries"] = nlohmann::json::array();
    vaultJson["entries"].push_back({
        {"service", "github"},
        {"login", "user@mail.com"},
        {"password", 12345}
    });

    CHECK_THROWS_AS(
        jsonToEntries(vaultJson),
        std::runtime_error
    );
}
#pragma once

/**
 * @brief Creates or verifies the master password.
 *
 * If master.json does not exist, the function asks the user to create
 * a new master password and saves it. If master.json already exists,
 * the function repeatedly asks the user to enter the correct master password.
 *
 * In the current version the master password is stored in master.json
 * in plain text. This provides only application-level access control
 * and does not encrypt vault.json.
 *
 * @throws std::runtime_error If the master password file cannot be created,
 * cannot be read, contains invalid JSON or has an invalid structure.
 */
void setupOrVerifyMasterPassword();
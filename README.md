# Modular ATM Simulator in C

A lightweight, CLI-driven Automated Teller Machine (ATM) simulator implemented in ANSI C. The system manages core banking operations—including transaction history tracking, balance mutations, and inter-account fund transfers—supported by a plain-text file persistence layer.

---

## Key Features & Capabilities

- **Account Authentication:** Validates system access via unique Account IDs against persistent storage records.
- **Financial Operations:**
  - **Withdrawal & Deposit:** Modifies account balances with real-time input verification.
  - **Fund Transfer:** Enables dynamic balance transfers between valid account IDs.
- **Transaction History:** Tracks and displays up to the **last 10 transactions** per user session using a circular buffer mechanism.
- **File Persistence:** Parses and updates account data dynamically via file I/O operations (`info.txt`).

---

## System Architecture & File Schema

### Data Persistence Format (`info.txt`)

The system reads and writes persistent account states using a structured space-delimited text format:

FirstName LastName ID AccountType CardNumber Balance ExtraField

| Field Name | Type | Description |
| :--- | :--- | :--- |
| **`FirstName`** | String | Account holder's first name |
| **`LastName`** | String | Account holder's last name |
| **`ID`** | Integer / String | **Primary Identifier** used for system login |
| **`AccountType`** | String | Category tag (e.g., `bank`, `tjrt`) |
| **`CardNumber`** | String / Numeric | Associated 8+ digit payment card identifier |
| **`Balance`** | Numeric | Current available account funds |
| **`ExtraField`** | String / Numeric | System metadata / Legacy reference code |

### Command-Line Operations Menu

Upon successful authentication, users interact with the main menu pipeline:

| Option | Command | Action Description |
| :---: | :--- | :--- |
| **`1`** | `Withdraw` | Deducts specified amount from current balance (with overdrawn check) |
| **`2`** | `Deposit` | Credit specified funds into the active account |
| **`3`** | `Check Balance` | Displays active available account balance |
| **`4`** | `Transfer` | Moves funds to a target account ID with transactional integrity |
| **`5`** | `Transaction History` | Renders up to the last 10 logged account operations |
| **`6`** | `Exit` | Saves system state and safely terminates session |

---

## Compilation & Build Pipeline 

### Prerequisites
​
    - GCC Compiler (gcc) or any standard C toolchain (Clang, MSVC).

​### Compiling Source Modules

    - Compile all source modules (main.c, atm.c, myproc.c) into a single executable binary:
    ```bash
    # Compile source files
    gcc main.c atm.c myproc.c -o atm

    # Execute binary (Linux/macOS)
    ./atm

    # Execute binary (Windows)
    atm.exe
    ```

---
​
## Implementation Details & Constrains

    - Ensure info.txt resides in the same execution directory as the compiled binary.
    - Non-integer menu inputs are caught by system validation, safely resetting execution flow to the primary selection loop.
    - Transaction history operates in-memory for active sessions and logs up to 10 operations.

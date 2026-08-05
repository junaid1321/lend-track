# lend-track
A high-performance financial ledger system built with custom Data Structures (Binary Search Trees and Singly Linked Lists) to manage peer-to-peer loans, dynamic fine calculation, and debt transfers.
# 💸 lend-track | Peer-to-Peer Debt & Transaction Ledger Engine

A C++ Data Structures & Algorithms (DSA) project implementing a high-performance ledger engine to manage peer-to-peer money borrowing, lending, debt transfers, dynamic fine calculations, and active user management. 

Instead of relying on standard built-in containers, lend-track uses custom-built underlying data structures to guarantee efficient lookups and dynamic memory management.

---

## 🛠️ Key Features

* **User Management Engine:** Add, update, search, deactivate, and list active users across the ledger system.
* **Peer-to-Peer Transactions:** Register money borrowing and lending activities tied directly to user accounts.
* **Dynamic Fine Calculation:** Automatically calculates overdue penalties based on the borrow date, due period, current day, and custom fine percentages.
* **Debt Transferring:** Allows seamless transfer of active debt obligations from an existing borrower to a new active borrower.
* **Multi-Level Reporting:** Generates individual user summaries, bilateral transaction histories between two specific users, and system-wide audit reports.

---

## 🏗️ Data Structures & Architecture

The system is architected around two core custom data structures:

1. **Binary Search Tree (BST) for User Database (`user_node`)**
   * **Why BST?** Fast $O(\log N)$ average search, insertion, and lookup performance by User ID.
   * **In-Order Traversal:** Used for generating sorted system-wide user summaries.

2. **Singly Linked Lists for Ledger Records (`transaction_node`)**
   * **Dual-List Architecture:** Each user node maintains two separate singly linked lists:
     * `loans_head`: Tracks money borrowed by the user.
     * `payments_head`: Tracks money lent by the user to others.
   * Enables flexible dynamic insertion, removal, and traversal of transaction history without predefined array sizing.

---

## 💻 Tech Stack

* **Language:** C++
* **Concepts:** Data Structures & Algorithms (DSA), Object-Oriented Programming (OOP), Custom Memory Management (Pointers), Command-Line Interface (CLI).

---

## ⚡ How It Works (System Menu)

1. **User Management:**
   - Add new users to the BST database.
   - Search/Update user details or set active status.
2. **Transactions:**
   - `Borrow Money`: Create linked transaction records across borrower and lender nodes.
   - `Return Loan`: Assess return day against due day, compute dynamic fines, and update paid status.
   - `Transfer Loan`: Re-link transaction nodes from old borrower lists to a new active borrower.
3. **Summaries:**
   - View detailed individual accounts, cross-user transaction matrices, or complete system audits.

---

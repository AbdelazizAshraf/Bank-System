# 🏦 Bank Management System (C++)

A **console-based Bank Management System** built using **C++** and **file handling**.  
The project simulates a simple banking system with **clients management**, **transactions**, and **user management with permissions**.

---

## ✨ Features

### 👤 Client Management
- Show all clients
- Add new client
- Delete client
- Update client information
- Find client by account number

### 💰 Transactions
- Deposit money
- Withdraw money
- Show total balances of all clients

### 👥 User Management (Admin System)
- List users
- Add new user
- Delete user
- Update user data
- Find user
- Permission-based access control using **bitwise operations**

### 🔐 Authentication
- Login system using username & password
- Each user has specific permissions
- Full access supported (Admin = `-1`)

---

## 🗂 File Structure

- **clients.txt**  
  Stores clients data in this format:

- **Users.txt**  
Stores users data in this format:


---

## 🧠 Permissions System

Permissions are stored as **bit flags** using bitwise operations:

| Permission | Bit Value |
|----------|----------|
| Show Users | 1 |
| Add User | 2 |
| Delete User | 4 |
| Update User | 8 |
| Find User | 16 |
| Full Access | -1 |

Example:
```cpp
permission |= 4; // Allow delete user

```
Checking Permission Logic : 
(permission >> (choice - 1)) & 1


# 🩸 Blood Bank Management System

A modular, console-based **Blood Bank Management System** developed in **C++** using **Object-Oriented Programming (OOP)** principles and persistent **flat-file storage** (`.txt`). The system streamlines blood donation workflows, blood bag inventory management, and recipient blood requests across three distinct user roles: **Admin**, **Donor**, and **Recipient**.

---

## ✨ Key Features

### 🔐 Security & Authentication
* **Role-Based Access Control (RBAC):** Dedicated login portals and main dashboards for Admins, Donors, and Recipients.
* **Brute-Force Protection:** Automatically locks user login sessions after **3 consecutive failed authentication attempts**.
* **Self-Service Account Lifecycle:** Complete registration, credential/profile updates, and account deletion workflows for both donors and recipients.

### 🧑‍⚕️ Donor Module
* Register a new donor profile with medical screening details (blood group, chronic diseases, medications, and latest donation date).
* Submit blood donation requests (`clsDonationRequestScreen`).
* Update personal information or delete donor records.

### 🏥 Recipient Module
* Register a new recipient account and manage profile details.
* View real-time available blood stock (`clsDisplayBloodStockScreen`) and search by blood type (`clsSearchBloodScreen`).
* Submit blood requests (`clsRequestBloodScreen`) tracked in `BloodRequests.txt`.

### 🛠️ Admin Module
* **Validate Donations:** Review, approve, or reject incoming donor requests (`DonationRequests.txt`) before adding units to stock.
* **Manage Blood Requests:** Process and fulfill recipient blood requests (`BloodRequests.txt`) against current inventory.
* **Stock Management:** Monitor and update blood bag inventory (`BloodStock.txt`).
* **User Management:** View, update, or remove donor and recipient accounts.

---

## 🏗️ Project Architecture & File Organization

The project is organized into **5 logical Visual Studio header modules** (`Admin`, `Blood`, `Donor`, `Lib`, and `Recipient`), supported by a shared base screen class, global session state, and 5 flat-file text databases:

```text
Blood-Bank-Management-System/
├── Header Files/
│   ├── Admin/                                  # Administrative control & oversight screens
│   │   ├── clsAdminMainScreen.h
│   │   ├── clsAdminManageBloodRequestsScreen.h
│   │   ├── clsAdminManageStockScreen.h
│   │   ├── clsAdminManageUsersScreen.h
│   │   └── clsAdminValidateDonationsScreen.h
│   │
│   ├── Blood/                                  # Blood unit domain model
│   │   └── clsBloodBag.h
│   │
│   ├── Donor/                                  # Donor entity & donor-facing screens
│   │   ├── clsDonor.h
│   │   ├── clsDonorLoginScreen.h
│   │   ├── clsDonorMainScreen.h
│   │   ├── clsRegisterDonorScreen.h
│   │   ├── clsUpdateDonorScreen.h
│   │   ├── clsDeleteDonorScreen.h
│   │   └── clsDonationRequestScreen.h
│   │
│   ├── Recipient/                              # Recipient entity & recipient-facing screens
│   │   ├── clsRecipient.h
│   │   ├── clsRecipientLoginScreen.h
│   │   ├── clsRecipientMainScreen.h
│   │   ├── clsRegisterRecipientScreen.h
│   │   ├── clsUpdateRecipientScreen.h
│   │   ├── clsDeleteRecipientScreen.h
│   │   ├── clsDisplayBloodStockScreen.h
│   │   ├── clsSearchBloodScreen.h
│   │   └── clsRequestBloodScreen.h
│   │
│   ├── Lib/                                    # Reusable utility libraries
│   │   ├── clsDate.h
│   │   └── clsString.h
│   │
│   ├── clsScreen.h                             # Base UI class for unified console headers & layout
│   └── Global.h                                # Shared global state & current user session
│
├── Source Files/
│   └── *.cpp                                   # Application entry point
│
└── Data Files (Flat-File Persistence)/
    ├── Donors.txt                              # Registered donor records
    ├── Recipients.txt                          # Registered recipient records
    ├── BloodStock.txt                          # Available blood bag inventory
    ├── DonationRequests.txt                    # Pending & processed donation requests
    └── BloodRequests.txt                       # Pending & processed recipient blood requests

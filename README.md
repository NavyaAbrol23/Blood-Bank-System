# Blood Bank Management System (C++)

A **console-based Blood Bank Management System** implemented in **C++**, demonstrating the use of **data structures, file handling, and PostgreSQL database integration** to manage donors, blood stock, donations, patient requests, and blood expiry.

## Features

- Donor registration and management  
- Blood donation tracking  
- Blood stock maintenance  
- Patient blood requests using **priority queue (urgency-based)**  
- Blood expiry handling using **FIFO queue**  
- Donation history tracking  
- Two implementations:
  - **File-based system**
  - **PostgreSQL database-based system**

## Tech Stack

- **Language:** C++
- **CourseWork:** DSA
- **Database:** PostgreSQL
- **Libraries:**
  - STL (`unordered_map`, `queue`, `priority_queue`, `list`)
  - `libpqxx` (PostgreSQL C++ connector)
- **Storage:** Text file & Database

## Project Structure
Blood-Bank-Management-System/
- blood_bank.cpp&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;PostgreSQL-based implementation
- blood_bank_system.cpp&nbsp;&nbsp;&nbsp;File-based implementation
- connection.cpp&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; PostgreSQL connection test
- bloodbank.sql&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; Database schema and sample data
- bloodbank_data.txt&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; Persistent storage file  



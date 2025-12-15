#include <iostream>
#include <libpq-fe.h>


int main() {
    try {
        // Connect to your database
        pqxx::connection C("dbname=bloodbank user=navya password=your_password hostaddr=127.0.0.1 port=5432");
        
        if (C.is_open()) {
            std::cout << "Opened database successfully: " << C.dbname() << std::endl;
        } else {
            std::cout << "Can't open database" << std::endl;
            return 1;
        }
        

        // Create a transaction
        pqxx::work W(C);

        // Execute a query
        pqxx::result R = W.exec("SELECT * FROM donors");

        // Print query results
        for (auto row: R) {
            std::cout << "ID = " << row["id"].c_str() << ", ";
            std::cout << "Name = " << row["name"].c_str() << ", ";
            std::cout << "Blood Group = " << row["blood_group"].c_str() << ", ";
            std::cout << "Age = " << row["age"].as<int>() << std::endl;
        }

        // Close connection
        C.close();

    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}

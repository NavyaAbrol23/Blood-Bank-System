-- Active: 1745755638251@@localhost@5432@postgres
-- Active: 1745755638251@@localhost@5432@bloodbank
CREATE TABLE donors (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100),
    blood_group VARCHAR(10),
    age INT
);

INSERT INTO donors (name, blood_group, age)
VALUES 
('Alice', 'A+', 24),
('Bob', 'B-', 30),
('Charlie', 'O+', 29);

SELECT * FROM donors;

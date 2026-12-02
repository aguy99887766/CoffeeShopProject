PRAGMA foreign_keys = ON;

INSERT INTO Employee (FName, LName, PhoneNumber, JobTitle, HireDate, HourlyWage) VALUES 
('Abby', 'Hopkins', '317-555-0142', 'Store Manager', '2024-03-15', 22.50),	('Marcus', 'Jakins', '317-555-0132', 'Barista', '2025-02-19', 20.30);


INSERT INTO Product (ProductName, SellingPrice, InventoryQuantity) VALUES
('Black Coffee', 1.25, 250),
('Blueberry Muffin', 2.00, 100);

INSERT INTO CustomerOrder (OrderDate, OrderTime, TotalAmount, EmployeeID) VALUES
('2026-12-02', '2026-12-02 08:15:00', 11.00, 2);

INSERT INTO OrderItem (OrderID, ProductID, Quantity, UnitPrice) VALUES
(1, 1, 1, 1.25);

INSERT INTO Payment (OrderID, PaymentDate, PaymentAmount, PaymentMethod) VALUES
(1, '2026-12-02 08:15:00', 1.25, 'Apple Pay');

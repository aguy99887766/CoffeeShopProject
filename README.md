# About

insert.sql contains example inserts for the database

# Tables

## Employee 
| Name | Type | Constraints | Description |
| :--- | :--- | :--- | :--- |
| `EmployeeID` | `INTEGER` | `PRIMARY KEY` | Unique identifier for each employee |
| `FName` | `VARCHAR(50)` | `NOT NULL` | First name of each employee |
| `LName` | `VARCHAR(50)` | `NOT NULL` | Last name of each employee |
| `PhoneNumber` | `VARCHAR(15)` | `NOT NULL` | Phone Number to contact each employee |
| `JobTitle` | `VARCHAR(50)` | `NOT NULL` | Employee's role in the business |
| `HireDate` | `DATE` | `NOT NULL` | Date the employee joined the business |
| `HourlyWage` | `DECIAML(6, 2)` | `NOT NULL` | How much Each Employee makes |


## Product 
| Name | Type | Constraints | Description |
| :--- | :--- | :--- | :--- |
| `ProductID` | `INTEGER` | `PRIMARY KEY` | Unique identifier for each product |
| `ProductName` | `VARCHAR(50)` | `NOT NULL` | Name of the product |
| `SellingPrice` | `DECIAML(8, 2)` | `NOT NULL` | How much the product costs |
| `InventoryQuantity` | `INTEGER` | `NOT NULL` | How much is in stock currently |

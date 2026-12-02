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

## CustomerOrder 
| Name | Type | Constraints | Description |
| :--- | :--- | :--- | :--- |
| `OrderID` | `INTEGER` | `PRIMARY KEY` | Unique identifier for each order |
| `OrderDate` | `DATE` | `NOT NULL` | Date the order came through |
| `OrderTime` | `DATETIME` | `NOT NULL` | Time the order came through |
| `TotalAmount` | `DECIAML(10, 2)` | `NOT NULL` | How much the customer owes |
| `EmployeeID` | `INTEGER` | `FOREIGN KEY` | Employee Responsible for making order |


## OrderItem 
| Name | Type | Constraints | Description |
| :--- | :--- | :--- | :--- |
| `OrderID` | `INTEGER` | `PRIMARY KEY, FOREIGN KEY` | Unique identifier for each order |
| `ProductID` | `INTEGER` | `PRIMARY KEY, FOREIGN KEY` | Unique identifier for each product |
| `Quantity` | `INTEGER` | `NOT NULL` | How many items in the order |
| `UnitPrice` | `DECIMAL(8, 2)` | `NOT NULL` | How much the customer will need to pay for each item |



## Payment 
| Name | Type | Constraints | Description |
| :--- | :--- | :--- | :--- |
| `PaymentID` | `INTEGER` | `PRIMARY KEY` | Unique identifier for each Payment |
| `OrderID` | `INTEGER` | `FOREIGN KEY` | Linker to the order |
| `PaymentDate` | `DATETIME` | `NOT NULL` | Payment came through at this time |
| `PaymentAmount` | `DECIMAL(10, 2)` | `NOT NULL` | How much the customer paid |
| `PaymentMethod` | `VARCHAR(30)` | `NOT NULL` | What card the customer used |


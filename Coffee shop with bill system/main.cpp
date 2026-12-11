//Coffee Shop Order & Billing System.
//The customer orders item by codes, then program appllies member discount
//and add tax to it, then checks payment, and then print the receipt.
#include <iostream>
#include <string>

constexpr double taxRate{ 0.15 }; //Tax Percent is 15%

void displayCatalog()
{
	std::cout << "============= MENU ===========\n";
	std::cout << "1. Coffee                8 SAR\n";
	std::cout << "2. Tea                   5 SAR\n";
	std::cout << "3. Cake                 15 SAR\n";
	std::cout << "4. Iced Tea             10 SAR\n";
	std::cout << "5. Chocolate Waffle     25 SAR\n";
	std::cout << "0. Finish order\n";
	std::cout << "==============================\n";
}

double applyDiscount(double subtotal, bool isMember)
{
	if (!isMember)
		return subtotal;

	double discountAmount{ subtotal * 0.10 }; //the discount is 10%
	double afterDiscount{ subtotal - discountAmount };
	return afterDiscount;
}

double calculateChange(double total, double paid)
{
	double change{ paid - total };
	return change;
}

void printReceipt(std::string receiptItems, double subtotal, double discountAmount, double tax, double total, double paid, double change)
{
	std::cout << "========== RECEIPT ==========\n";
	std::cout << receiptItems;
	std::cout << "---------------------------\n";
	std::cout << "Subtotal: " << subtotal << " SAR\n";
	std::cout << "Discount: " << discountAmount << " SAR\n";
	std::cout << "Tax:      " << tax << " SAR\n";
	std::cout << "Total:    " << total << " SAR\n";
	std::cout << "Paid:     " << paid << " SAR\n";
	std::cout << "Change:   " << change << " SAR\n";
	std::cout << "===========================\n";
	std::cout << "Visit again!\n";
}

int main()
{
	double subtotal{ 0.0 };
	std::string receiptItems{ "" };
	
	displayCatalog();

	while (true)
	{
		std::cout << "Enter item code (0 to finish): ";
		int code{};
		std::cin >> code;
		
		if (code == 0)
			break;
		std::string itemName{ "" };
		double price{ 0.0 };

		switch (code)
		{
		case 1:
			itemName ="Coffee";
			price = 8.0;
			break;
		case 2:
			itemName = "Tea";
			price = 5.0;
			break;
		case 3:
			itemName = "Cake";
			price = 15.0;
			break;
		case 4:
			itemName = "Iced Tea";
			price = 10.0;
			break;
		case 5:
			itemName = "Chocolate Waffle";
			price = 25.0;
			break;
		default:
			std::cout << "Invalid code! Try again.\n";
			continue;
		}

		std::cout << "Enter quantity: ";
		int qty{};
		std::cin >> qty;

		if (qty <= 0)
		{
			std::cout << "Quantity must be greater than 0.\n";
			continue;
		}

		double itemTotal{ price * qty };
		subtotal = subtotal + itemTotal;
		receiptItems = receiptItems + itemName + " x " + std::to_string(qty) + " = " + std::to_string(itemTotal) + " SAR\n";

		std::cout << "Added: " << qty << " x " << itemName << "\n";
	}

	if (subtotal == 0.0)
	{
		std::cout << "No items ordered. Goodbye!\n";
		return 0;
	}

	std::cout << "Are you a member? (y/n): ";
	std::string answer{};
	std::cin >> answer;
	char yn{ answer[0] };
	bool isMember{ (yn == 'y' || yn == 'Y') };

	double afterDiscount{ applyDiscount(subtotal, isMember) };
	double discountAmount = subtotal - afterDiscount;
	double tax{ afterDiscount * taxRate };
	double total{ afterDiscount + tax };

	std::cout << "Total to pay: " << total << " SAR\n";

	double paid{ 0.0 };
	while (paid < total)
	{
		std::cout << "Enter amount paid: ";
		std::cin >> paid;

		if (paid < total)
			std::cout << "Not enough! Still need: " << (total - paid) << " SAR\n";
	}

	double change{ calculateChange(total, paid) };

	printReceipt(receiptItems, subtotal, discountAmount, tax, total, paid, change);
	return 0;
}

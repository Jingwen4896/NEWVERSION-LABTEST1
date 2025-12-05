#include <iostream>
#include <iomanip>

using namespace std;

float calculateDiscount(int number_of_nights, float total, float& discountRate);
float getPrice(int room_types);
float applyPromo(char promoCode, float subTotal, float& promoRate);
void computeAmounts (int number_of_nights, float pricepernight, float total, float discountRate, float discountPrice, float promoAmount, float& subTotal, float& afterDiscountPerNight, float& final_total);
void displaySummary(int number_of_nights, float& pricepernight, float& total, float& promoAmount, float& promoRate, float& final_total, float& subTotal, float& discountRate, float& discountPrice);
void displayMessage(float final_total);

int main() {
	char again;

	do {
		int room_types, number_of_nights;
		float promoRate, discountRate;
		float discountPrice, subTotal, final_total, afterDiscountPerNight;
		char promoCode;

		cout << "=============================================\n";
		cout << "       FTMK GRAND HOTEL BOOKING SYSTEM\n";
		cout << "=============================================\n";

		cout << "Menu:\n";
		cout << "1.Standard Room\t - RM150.00 per night\n";
		cout << "2.Deluxe Room\t - RM200.00 per night\n";
		cout << "3.Suite Room\t - RM300.00 per night\n";
		cout << "---------------------------------------------\n";

		cout << "Enter Room Types (1-3)\t:";
		cin >> room_types;

		float pricepernight = getPrice(room_types);

		if (pricepernight < 1) {
			cout << "Invalid Room Types!\n";
			return 0;
		}

		cout << "Enter number of nights\t:";
		cin >> number_of_nights;

		float total = pricepernight * number_of_nights;

		discountPrice = calculateDiscount(number_of_nights, total, discountRate);

		subTotal = total - discountPrice;

		cout << "Do you have a promo code? (Y/N)\t:";
		cin >> promoCode;

		float promoAmount = applyPromo(promoCode, subTotal, promoRate);

		computeAmounts(number_of_nights, pricepernight, total, discountRate, discountPrice, promoAmount, subTotal, afterDiscountPerNight, final_total);

		displaySummary(number_of_nights, pricepernight, total, promoAmount, promoRate, final_total, subTotal, discountRate, discountPrice);

		displayMessage(final_total);

		cout << "Do you want to book another room? (Y/N)\t:";
		cin >> again;

	} while (again == 'Y' || again == 'y');

	return 0;
}

float getPrice(int room_types) {
	if (room_types == 1)
		return 150.00;
	else if (room_types == 2)
		return 200.00;
	else if (room_types == 3)
		return 300.00;
	else
		return -1;
}

float calculateDiscount(int number_of_nights, float total, float& discountRate) {
	if (number_of_nights <= 2)
		discountRate = 0.00;
	else if (number_of_nights >= 3 && number_of_nights <= 5)
		discountRate = 0.05;
	else
		discountRate = 0.10;
	return total * discountRate;
}

float applyPromo(char promoCode, float subTotal, float& promoRate) {
	if (promoCode == 'Y' || promoCode == 'y')
		promoRate = 0.10;
	else
		promoRate = 0.00;
	return subTotal * promoRate;
}

void computeAmounts(int number_of_nights, float pricepernight, float total, float discountRate, float discountPrice, float promoAmount, float& subTotal, float& afterDiscountPerNight, float& final_total) {
	subTotal = total - discountPrice;

	final_total = subTotal - promoAmount;

	if (number_of_nights > 0) {
		afterDiscountPerNight = final_total / number_of_nights;
	}
	else {
		afterDiscountPerNight = 0.0;
	}
}

void displayMessage(float final_total) {
	if (final_total > 1200) {
		cout << "VIP CUSTOMER: You are eligible for free airport pickup!\n";
	}
	else if (final_total < 300) {
		cout << "Enjoy your vacation.\n";
	}
	else {
		cout << "Thank you for booking with FTMK Grand Hotel.\n";
	}
}

void displaySummary(int number_of_nights, float& pricepernight, float& total, float& promoAmount, float& promoRate, float& final_total, float& subTotal, float& discountRate, float& discountPrice) {
	cout << setprecision(2) << fixed;
	cout << "---------------BOOKING SUMMARY---------------\n";
	cout << "Price per Night\t:RM" << pricepernight << endl;
	cout << "Night Stayed\t:" << number_of_nights << endl;
	cout << "Subtotal\t:RM" << total << endl;
	cout << "Discount (" << ((discountRate + promoRate) * 100) << "%)\t:RM" << (discountPrice + promoAmount) << endl;
	cout << "---------------------------------------------\n";
	cout << "Final Total\t:RM" << final_total << endl;
	cout << "---------------------------------------------\n";
}
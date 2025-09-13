//////////////////////////>>>>>>>>>>>>>>> Supermarket project <<<<<<<<<<<<<<<////////////////////////
#include <iostream>
#include <string>
using namespace std;
struct Costumer {
	int id;
	string location;
	string name;
	int phone;
};
Costumer costumers[50];
int costumerCount = 0;
int costumerIndex = -1;
struct Date {
	int day;
	int month;
	int year;
};
struct Product {
	int code;
	string productName;
	string category;
	Date productionDate;
	Date expiredDate;
	float price;

};
struct Order {
	int productCount;
	int costumerID;
	Product listOfProducts[50]; // products that i will add to my cart
	float totalPrice;
};
//----------->>>>>>>Functions<<<<<<<<-------------//
void LogIn(Costumer costumers[], int enteredId) {
	for (int i = 0; i < costumerCount; i++) {
		if (costumers[i].id == enteredId) {
			costumerIndex = i;
			cout << "Welcome back " << costumers[i].name << endl;
			return;
		}
	}
	costumers[costumerCount].id = enteredId;
	cout << "Enter Your Name: \n";
	cin >> costumers[costumerCount].name;
	cout << "Enter Your Phone: \n";
	cin >> costumers[costumerCount].phone;
	cout << "Enter Your Location: \n";
	cin >> costumers[costumerCount].location;
	costumerIndex = costumerCount;
	costumerCount++;
}
//---------------------------------------------------------------------------------------//
void LogOut() {
	if (costumerIndex != -1) {
		cout << "GoodBye, " << costumers[costumerIndex].name << endl;
		costumerIndex = -1; // default value
	}
	else {
		cout << "No any costumer logged in '_' \n";
	}
}
//---------------------------------------------------------------------------------------//
void EditInformation(Costumer costumers[]) {
	cout << "1-Edit Name: \n2-Edit ID: \n3-Edit Phonenumber: \n";
	char ans;
	int choice;
	do {
		cout << "Choose number of operation: ";
		cin >> choice;
		switch (choice) {
		case 1:
			cout << "Enter your new name: ";
			getline(cin, costumers[costumerIndex].name);
			break;
		case 2:
			cout << "Enter your new ID: ";
			cin >> costumers[costumerIndex].id;
			break;
		case 3:
			cout << "Enter your new Phonenumber: ";
			cin >> costumers[costumerIndex].phone;
			break;
		case 4:
			cout << "Enter your new Location: ";
			cin >> costumers[costumerIndex].location;
			break;
		default:
			cout << "No such an option :(\n";
		}
		cout << "Do you want to edit something else ? (y / n)";
		cin >> ans;
	} while (ans == 'y');
	cout << "Your Data was Edited Successfully :) \n";
}
//---------------------------------------------------------------------------------------//
void ProductMenu(Product products[], int productCount) {
	for (int i = 0; i < productCount; i++) {
		cout << i + 1 << "-" << products[i].productName << endl;	
		cout << "Production Date: " << products[i].productionDate.day << "/" << products[i].productionDate.month << "/" << products[i].productionDate.year << endl;
		cout << "Expiration Date: " << products[i].expiredDate.day << "/" << products[i].expiredDate.month << "/" << products[i].expiredDate.year << endl;
		cout << "Price: " << products[i].price << "$\n";
		cout << "----------------------\n";
	}													
	cout << "Pick what do you want from our menu: \n";
}
//---------------------------------------------------------------------------------------//
float CalculateTotalPrice(Order &order) {
	order.totalPrice = 0;
	for (int i = 0; i < order.productCount; i++) {
		order.totalPrice += order.listOfProducts[i].price;
	}
	return order.totalPrice;
}

//---------------------------------------------------------------------------------------//
void ReviewOrder(Order &order) {
	cout << "This order picked by " << order.costumerID << endl;
	for (int i = 0; i < order.productCount; i++) {
		cout << "Product: " << order.listOfProducts[i].productName << endl;
		cout << "Its Price: " << order.listOfProducts[i].price << "$" << endl;

	}
		cout << "Total Price is: " << CalculateTotalPrice(order) << "$\n";

}
//---------------------------------------------------------------------------------------//
void CostumerOrder(Product products[],Order &order,Costumer costumers[], int productCount, int choice) {
	char ans;
	order.costumerID = costumers[costumerIndex].id;
	order.productCount = 0;
	ProductMenu(products, productCount);
	do {
		int numItems;
		cout << "Enter the number of items you want to buy: ";
		cin >> numItems;
		cout << "Enter the code of your items: \n";
		for (int i = 0; i < numItems; i++) {
			cin >> choice;
			if (choice >= 1 && choice <= productCount)
			{
				order.listOfProducts[order.productCount] = products[choice - 1];
				order.productCount++;
			}
			else {
				cout << "Invalid Choice...\n";
			}
		}
		cout << "Here is your items: \n";
		for (int i = 0; i < numItems; i++) {
			cout << order.listOfProducts[i].productName << endl;
		}
		cout << "Do you want to buy any thing else (y / n) ?";
		cin >> ans;
	} while (ans == 'y');


}
//---------------------------------------------------------------------------------------//
void EditOrder(Product products[], Order& order, int productCount) {
	if (productCount <= 0){
		cout << "No Selected Products\n";
		return;
}
	char ans;
	do {
		cout << "Of Course.. Let's edit your Order...\n";
		cout << "Your Current Order is: \n";
		for (int i = 0; i < order.productCount; i++) {
			cout << i + 1 << "." << order.listOfProducts[i].productName << order.listOfProducts[i].price << "$\n";
		}

		cout << "---------------------------\n";
		cout << "1.Add Item\n";
		cout << "2.Remove Item\n";
		cout << "3.Finish Editing\n";
		int option;
		cout << "Enter the number of operation you want: ";
		cin >> option;

		if (option == 1) {
			ProductMenu(products, productCount);
			int newChoice;
			cout << endl;
			cout << "Enter the number of item you want to add: ";
			cin >> newChoice;
			if (newChoice >= 1 && newChoice <= productCount) {
				order.listOfProducts[order.productCount] = products[newChoice - 1];
				order.productCount++;
				cout << "Item add Successfully\n";
			}
			else {
				cout << "Invalid Operation\n";
			}
		}
		else if (option == 2) {
			int removeIndex;
			cout << "Enter the number of Item You want to Remove: ";
			cin >> removeIndex;
			if (removeIndex >= 1 && removeIndex <= productCount) {
				for (int i = removeIndex - 1; i < productCount; i++) {
					order.listOfProducts[i] = order.listOfProducts[removeIndex + 1];
				}
				order.productCount--;
				cout << "Item Removed Succefully\n";
			}
			else {
				cout << "Invalid Operation\n";
			}
		}
		else if (option == 3) {
			cout << "Your Cart Updated!\n";
		}
		else {
			cout << "Invalid Operation\n";
		}
		cout << "Do you want to Edit any thing Else (y / n) ?";
		cin >> ans;
	} while (ans == 'y');
	ReviewOrder(order);
}


//  >>>>>>>>>>> MAIN FUNCTION <<<<<<<<<<<  //


int main()
{
	int productCount = 5, choice = 0;
	Order myOrder;
	Product shoppingItems[5];	
	shoppingItems[0] = { 1, "Milk", "Dairy", {10, 2, 2005}, {10, 8, 2005}, 50.8 };
	shoppingItems[1] = { 2, "Mango", "Fruits", {10, 2, 2005}, {10, 8, 2005}, 120 };
	shoppingItems[2] = { 3, "Toffy", "Sweets", {10, 2, 2005}, {10, 8, 2005}, 10 };
	shoppingItems[3] = { 4, "Grapes", "Fruits", {10, 2, 2005}, {10, 8, 2005}, 60 };
	shoppingItems[4] = { 5, "Tomato", "Vegetables", {10, 2, 2005}, {10, 8, 2005}, 5.7 };
	int id;
	cout << "Enter your id: ";
	cin >> id;
	LogIn(costumers, id);
	cout << "Do you want to edit your information ? \n";
	char ans, editAns;
	cin >> ans;
	if (ans == 'y') {
		EditInformation(costumers);
	}
	CostumerOrder(shoppingItems, myOrder, costumers, productCount, choice);
	ReviewOrder(myOrder);
	cout << "Do you want to Edit your Cart ?";
	cin >> editAns;
	if (editAns == 'y') {
		EditOrder(shoppingItems, myOrder, productCount);
	}
	cout << "\n=============== Thanks for Coming :) ====================\n";

}
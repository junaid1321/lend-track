#include <iostream>
#include <string>
using namespace std; 

class transaction_node {
private: 
	int id; 
	float amount; 
	int borrower_id;  
	int lender_id;  
	int borrow_day; 
	int due_days;  
	float fine_percentage;   
	bool paid; 
	transaction_node* next;

public: 

	transaction_node(int i, float a, int b_id, int l_id, int b_day, int d_day, float f_percentage) {
		id = i; 
		amount = a; 
		borrower_id = b_id; 
		lender_id = l_id; 
		borrow_day = b_day; 
		due_days = d_day; 
		fine_percentage = f_percentage; 
		paid = false; 
		next = NULL; 
	}

	transaction_node() {
		id = 0; 
		amount = 0.0; 
		borrower_id = 0; 
		lender_id = 0; 
		borrow_day = 0; 
		fine_percentage = 0.0; 
		paid = false; 
		next = NULL; 
	}

	float calculateFine(int current_day) {
		int due = borrow_day + due_days;
		int days_overdue = current_day - due;
		if (current_day <= due) {
			return amount; 
		}
		else {
			float total_amount = amount + (amount * fine_percentage / 100 * days_overdue);
			return total_amount; 
		}
	}

	void display_transaction() {
		cout << "Transaction Details: \n"; 
		cout << "Transaction ID: " << id << endl; 
		cout << "Amount: " << amount << endl; 
		cout << "Borrower: " << borrower_id << endl; 
		cout << "Lender: " << lender_id << endl; 
		cout << "Borrow Day: " << borrow_day << endl; 
		cout << "Due Days: " << due_days << endl; 
		cout << "Fine Percentage: " << fine_percentage << endl; 
		cout << "Paid Status: "; 
		if (paid == true) {
			cout << "Yes\n"; 
		}
		else {
			cout << "No\n"; 
		}
		cout << endl; 
	}

	void set_next(transaction_node* n) {
		next = n;
	}

	transaction_node* get_next() {
		return next;
	}

	int getID() {
		return id; 
	}
	void setID(int ID) {
		id = ID; 
	}

	void set_amount(float a) {
		amount = a; 
	}
	float get_amount() {
		return amount; 
	}

	void set_borrower_id(int ID) {
		borrower_id = ID; 
	}

	int get_borrower_id() {
		return borrower_id; 
	}

	void set_lender_id(int l_id) {
		lender_id = l_id; 
	}

	int get_lender_id() {
		return lender_id; 
	}

	void set_paid(bool p) {
		paid = p; 
	}

	bool isPaid() {
		return paid; 
	}

	void set_borrow_day(int b_day) {
		borrow_day = b_day; 
	}

	int get_borrow_day() {
		return borrow_day; 
	}

	void set_due_day(int d_day) {
		due_days = d_day; 
	}

	int get_due_days() {
		return due_days; 
	}
};

class user_node {
private: 
	int user_id;
	string user_name; 
	bool active; 
	transaction_node* loans_head; 
	transaction_node* payments_head; 
	user_node* left; 
	user_node* right; 

public: 
	user_node(int id, string n) {
		user_id = id; 
		user_name = n; 
		active = true; 
		loans_head = NULL; 
		payments_head = NULL; 
		left = NULL; 
		right = NULL;  
	}

	user_node() {
		user_id = 0; 
		user_name = "unknown"; 
		active = true; 
		loans_head = NULL;
		payments_head = NULL;
		left = NULL;
		right = NULL;
	}

	bool isEmpty_loanList() {
		return loans_head == nullptr; 
	}

	bool isEmpty_paymentsList(){
		return payments_head == nullptr; 
	}

	void set_user_name(string n) {
		user_name = n;
	}

	string get_name() {
		return user_name; 
	}

	int get_id() {
		return user_id;
	}

	user_node* get_right() {
		return right; 
	}

	void set_right(user_node* r) {
		right = r;
	}

	user_node* get_left() {
		return left; 
	}

	void set_left(user_node* l) {
		left = l;
	}

	transaction_node* get_loan_head() {
		return loans_head; 
	}

	transaction_node* get_payments_head() {
		return payments_head; 
	}

	bool check_active() {
		return active; 
	}

	void add_loan(transaction_node* loan) {
		if (isEmpty_loanList()) {
			loans_head = loan;
			return;
		}

		if (loans_head->get_next() == nullptr) {
			loans_head->set_next(loan);
			return;
		}

		transaction_node* temp = loans_head;
		while (temp->get_next() != nullptr) {
			temp = temp->get_next();
		}
		temp->set_next(loan);
	}

	void add_payments(transaction_node* payment) {
		if (isEmpty_paymentsList()) {
			payments_head = payment;
			return;
		}

		if (payments_head->get_next() == nullptr) {
			payments_head->set_next(payment);
			return;
		}

		transaction_node* temp = payments_head;
		while (temp->get_next() != nullptr) {
			temp = temp->get_next();
		}
		temp->set_next(payment);
	}

	void display_user() {
		cout << "\nUser Details: \n"; 
		cout << "User Name: " << user_name << endl; 
		cout << "User ID: " << user_id << endl; 
		cout << "User Active: "; 

		if (active == true) {
			cout << "Yes.\n"; 
		}
		else {
			cout << "No.\n"; 
		}

		transaction_node* temp = loans_head;
		int i = 1; 
		while (temp != NULL) {
			cout << endl; 
			cout << "Transaction: " << i << endl; 
			temp->display_transaction();
			i++;
			temp = temp->get_next(); 
			cout << endl;
		}

		transaction_node* temp2 = payments_head; 
		int i_2 = 1; 
		while (temp2 != NULL) {
			cout << endl; 
			cout << "Payment: " << i_2 << endl;
			temp2->display_transaction();
			i_2++;
			temp2 = temp2->get_next(); 
			cout << endl;
		}
	}

	bool check_user_inactive() {
		if (active == false) {
			return true;
		}
		else {
			return false;
		}
	}

	bool check_user_if_loans() {
		if (isEmpty_loanList()) {
			return false;
		}
		else {
			return true;
		}
	}

	bool check_user_if_payments() {
		if (isEmpty_paymentsList()) {
			return false;
		}
		else {
			return true;
		}
	}

	void deactivate_user() {
		active = false;
	}

	transaction_node* search_loan(int transaction_id) {
		if (isEmpty_loanList()) {
			return NULL;
		}

		transaction_node* temp = loans_head; 
		while (temp != NULL) {
			if (temp->getID() == transaction_id) {
				return temp; 
			}

			temp = temp->get_next();
		}
		return nullptr; 
	}

	transaction_node* search_payment(int transaction_id) {
		if (isEmpty_paymentsList()) {
			return NULL;
		}

		transaction_node* temp = payments_head; 
		while (temp != NULL) {
			if (temp->getID() == transaction_id) {
				return temp; 
			}
			temp = temp->get_next(); 
		}
		return NULL;
	}

	transaction_node* delete_loan(int transaction_id) {
		if (isEmpty_loanList()) {
			return NULL;
		}

		if (transaction_id == loans_head->getID()) {
			transaction_node* temp = loans_head; 
			loans_head = loans_head->get_next(); 
			return temp; 
		}

		transaction_node* temp2 = loans_head; 
		transaction_node* prev_node = NULL;
		while (temp2 != NULL) {
			if (transaction_id == temp2->getID()){
				prev_node->set_next(temp2->get_next()); 
				temp2->set_next(NULL);
				return temp2; 
			} 
			prev_node = temp2; 
			temp2 = temp2->get_next(); 
		}
		return NULL;
	}

	transaction_node* delete_payment(int transaction_id) {
		if (isEmpty_paymentsList()) {
			return NULL;
		}

		if (transaction_id == payments_head->getID()) {
			transaction_node* temp = payments_head;
			payments_head = payments_head->get_next();
			return temp;
		}

		transaction_node* temp2 = payments_head;
		transaction_node* prev_node = NULL;
		while (temp2 != NULL) {
			if (transaction_id == temp2->getID()) {
				prev_node->set_next(temp2->get_next());
				temp2->set_next(NULL);
				return temp2;
			}
			prev_node = temp2;
			temp2 = temp2->get_next();
		}
		return NULL;
	}
};

class System {
private:
	user_node* root; 
	int current_day; 

	 void add_user(int user_id, string name, user_node* current) {
		if (!current) {
			return; 
		}
		else if (user_id < current->get_id()) {
			if (current->get_left() == NULL) {
				current->set_left(new user_node(user_id, name)); 
			}
			else {
				add_user(user_id, name, current->get_left()); 
			}
		}
		else {
			if (current->get_right() == NULL) {
				current->set_right(new user_node(user_id, name)); 
			}
			else {
				add_user(user_id, name, current->get_right()); 
			}
		}
	 }

	 void display_summary(user_node* current) {
		 if (!current) {
			 return; 
		 }

		 display_summary(current->get_left()); 
		 current->display_user(); 
		 display_summary(current->get_right()); 
	 }

public: 
	System(int day) {
		root = NULL;
		current_day = day;
	}

	System() {
		root = NULL;
		current_day = 0; 
	}

	bool is_empty() {
		return (root == NULL);
	}

	void add_user(int user_id, string name) {
		if (is_empty()) {
			cout << "There are no User in the data.\n"; 
			root = new user_node(user_id, name);
			return; 
		}

		add_user(user_id, name, root); 
	}

	user_node* search_user(int user_id) {
		user_node* temp = root; 

		if (is_empty()) {
			return NULL;
		}

		while (temp != NULL) {
			if (temp->get_id() == user_id) {
				return temp; 
			}

			if (user_id < temp->get_id()) {
				temp = temp->get_left(); 
			}
			else {
				temp = temp->get_right(); 
			}
		}
		return NULL;
	}

	void deactivate_user(int id) {
		if (is_empty()) { 
			cout << "\nSystem has no user.\n"; 
		}

		user_node* temp = search_user(id);
		if (temp) {
			temp->deactivate_user(); 
		}
		else {
			cout << "\nUser not found.\n"; 
		}
	}

	void borrow_money(int borrower_id, int lender_id) {
		if (is_empty()) {
			cout << "\nSystem has no Users.\n"; 
			return; 
		}

		user_node* borrower = search_user(borrower_id); 
		user_node* lender = search_user(lender_id);

		if (!borrower || !lender) {
			cout << "\nUser not found.\n";
			return; 
		}

		if (!borrower->check_active() || !lender->check_active()) {
			cout << "\nTransaction not allowed. Borrower or Lender is inactive.\n";
			return;
		}

		int t_id;
		float a;
		int b_day;
		int d_day;
		float f_p;

		cout << "\nEnter Transaction ID: ";
		cin >> t_id;

		cout << "\nEnter Amount: ";
		cin >> a;

		cout << "\nEnter Borrow Day: ";
		cin >> b_day;

		cout << "\nEnter Due Day: ";
		cin >> d_day;

		cout << "\nEnter Fine Percentage: ";
		cin >> f_p;

		transaction_node* loan_node = new transaction_node(t_id, a, borrower_id, lender_id, b_day, d_day, f_p);
		transaction_node* payment_node = new transaction_node(t_id, a, borrower_id, lender_id, b_day, d_day, f_p);

		borrower->add_loan(loan_node);
		lender->add_payments(payment_node);
	}

	void return_loan(int transaction_id, int borrower_id, int return_day) {
		if (is_empty()) {
			cout << "\nSystem has no Users.\n";
			return; 
		}

		user_node* borrower = search_user(borrower_id);

		if (borrower) {
			transaction_node* transaction = borrower->search_loan(transaction_id);
			if (transaction) {
				if (transaction->isPaid()) {
					cout << "\nTransaction is already paid.\n"; 
					return; 
				}

				user_node* lender = search_user(transaction->get_lender_id());
				if (lender) {
					float amount = transaction->calculateFine(return_day);
					char answer;
					do {
						cout << "This is the amount you will pay: " << amount << endl;
						cout << "Do you want to proceed and pay this amount? [y/n]: ";
						cin >> answer;

						if (answer == 'y') {
							transaction->set_paid(true);
							cout << "\nTransaction Paid Successfully.\n";
						}
						else if (answer == 'n') {
							cout << "\nTransaction not Paid.\n";
						}
						else {
							cout << "\nError.Please answer with 'y' or 'n'.\n";
						}
					} while (answer != 'y' && answer != 'n');
				}
				else {
					cout << "\nLender not found.\n"; 
					return;
				}
			}
			else {
				cout << "\nTransaction not found.\n"; 
				return;
			}
		}
		else {
			cout << "\nBorrower not found.\n"; 
			return; 
		}
	}

	void transfer_loan(int old_borrower_id, int new_borrower_id, int transaction_id) {
		user_node* old = search_user(old_borrower_id); 

		if (old) {
			user_node* new_borrower = search_user(new_borrower_id);
			if (new_borrower) {
				if (!new_borrower->check_active()) {
					cout << "\nTransaction not allowed. Borrower or Lender is inactive.\n";
					return;
				}

				transaction_node* transaction = old->search_loan(transaction_id);
				if (transaction) {
					old->delete_loan(transaction_id); 
					transaction->set_borrower_id(new_borrower_id); 
					new_borrower->add_loan(transaction); 
					return;
				}
				else {
					cout << "\nThe Transaction was not found.\n";
					return;
				}
			}
			else {
				cout << "\nThe New Borrower is not found.\n";
				return;
			}
		}
		else {
			cout << "\nThe Old Borrower is not found.\n"; 
			return; 
		}
	}

	void display_summary() {
		if (is_empty()) {
			cout << "List is empty.\n"; 
			return; 
		}

		display_summary(root); 
	}

	void transaction_summaries(int id_user1, int id_user2) {
		if (is_empty()) {
			cout << "\nThe list is empty.\n";
			return; 
		}

		int count = 0;
		user_node* user1 = search_user(id_user1);  

		if (!user1) {
			cout << "\nUser " << id_user1 << " not found.\n";
			return;
		}

		user_node* user2 = search_user(id_user2);
		if (!user2) {
			cout << "\nUser " << id_user2 << " not found.\n";
			return;
		}

		transaction_node* temp = user1->get_loan_head();
		while (temp != NULL) {
			if (temp->get_lender_id() == id_user2) {
				cout << endl;
				temp->display_transaction();
				cout << endl;
				count++;
			}
			temp = temp->get_next();
		}

		transaction_node* temp2 = user1->get_payments_head();
		while (temp2 != NULL) {
			if (temp2->get_borrower_id() == id_user2) {
				cout << endl;
				temp2->display_transaction();
				cout << endl;
				count++;
			}
			temp2 = temp2->get_next();
		}

		if (count == 0) {
			cout << "\nNo Transaction between " << user1->get_name() << " and " << user2->get_name() << endl;
		}
	}

	void display_individual_summary(int user_id) {
		if (is_empty()) {
			cout << "The list is empty.\n"; 
			return; 
		}

		user_node* user = search_user(user_id); 
		if (user) {
			cout << "\nHere are the details of " << user->get_name() << endl; 
			user->display_user(); 
		}
		else {
			cout << "\nUser not found.\n"; 
		}
	}

	void update_node(int id, string new_name) {
		if (is_empty()) {
			cout << "\nThe System has no Users.\n";
			return; 
		}

		user_node* temp = search_user(id); 
		if (temp) {
			cout << "\nName Updated.\n";
			temp->set_user_name(new_name); 
			return; 
		}
		else {
			cout << "\nUser not found.\n"; 
			return; 
		}
	}
};

int main() {
	System obj;

	int choice;
	do {
		cout << "\n- USER MANAGEMENT -\n";
		cout << "1- Add User\n";
		cout << "2- Search User\n";
		cout << "3- Update User\n";
		cout << "4- Deactivate User\n";
		cout << "5- List All Users\n";

		cout << "\n- TRANSACTIONS -\n";
		cout << "6- Borrow Money\n";
		cout << "7- Return Loan\n";
		cout << "8- Transfer Loan\n";

		cout << "\n- SUMMARIES -\n";
		cout << "9- Individual User Summary\n";
		cout << "10- Transaction Summary Between Two Users\n";
		cout << "11- System-Wide Summary\n";
		cout << "\n0- Exit\n";
		cout << "Enter Your Choice [1-11, 0(Exit)]: ";
		cin >> choice;

		switch (choice) {
		case 1: {
			int id;
			string name;
			cout << "\nEnter User ID: \n";
			cin >> id;
			cin.ignore();
			cout << "\nEnter User Name: \n";
			getline(cin, name);
			obj.add_user(id, name);
			break;
		}

		case 2: {
			int id; 
			cout << "\nEnter User ID: "; 
			cin >> id;
 
			user_node* temp = obj.search_user(id);
			if (temp) {
				cout << "\nUser Found.\n";
				temp->display_user(); 
			}
			else {
				cout << "\nUser Not Found. Input Correct ID.\n"; 
			}

			break;
		}

		case 3: {
			int id; 
			cout << "\nEnter User ID: ";
			cin >> id; 

			string name; 
			cout << "\nEnter New Name: ";
			cin.ignore();
			getline(cin, name); 

			obj.update_node(id, name);
			break;
		}

		case 4: {
			int id;
			cout << "\nAsk for User ID: "; 
			cin >> id; 

			cout << "User Deactivated.\n"; 
			obj.deactivate_user(id);
			break;
		}

		case 5: {
			cout << "\nAll Users List: \n"; 
			obj.display_summary(); 
			break;
		}

		case 6: {
			int b_id; 
			cout << "\nEnter the Borrower's ID: "; 
			cin >> b_id; 

			int l_id; 
			cout << "\nEnter the Lender's ID: "; 
			cin >> l_id; 

			obj.borrow_money(b_id, l_id);
			break;
		}

		case 7: {
			int b_id;
			cout << "\nEnter the Borrower's ID: ";
			cin >> b_id;

			int t_id;
			cout << "\nEnter the Transaction ID: ";
			cin >> t_id;

			int return_day; 
			cout << "\nEnter the Return Day: "; 
			cin >> return_day; 

			obj.return_loan(t_id, b_id, return_day); 
			break;
		}

		case 8: {
			int old_bID;
			cout << "\nEnter the Old Borrower's ID: "; 
			cin >> old_bID; 

			int b_id;
			cout << "\nEnter the New Borrower's ID: ";
			cin >> b_id;

			int t_id;
			cout << "\nEnter the Transaction ID: ";
			cin >> t_id;

			obj.transfer_loan(old_bID, b_id, t_id); 

			break;
		}

		case 9: {
			int id; 
			cout << "\nEnter User ID: "; 
			cin >> id; 

			obj.display_individual_summary(id); 
			break; 
		}

		case 10: {
			int user1_id; 
			cout << "\nEnter User 1 ID: "; 
			cin >> user1_id; 

			int user2_id; 
			cout << "\nEnter User 2 ID: ";
			cin >> user2_id; 

			obj.transaction_summaries(user1_id, user2_id);
			break;
		}

		case 11: {
			cout << endl; 
			obj.display_summary();

			break;
		}

		case 0: {
			cout << "\nExiting the Program......\n"; 
			return 0;
		}
		default: {
			cout << "ERROR. Choose Options between 1-11 or 0 for exit.\n";
			break;
		}
		}
	} while (choice != 0);

	return 0;
}

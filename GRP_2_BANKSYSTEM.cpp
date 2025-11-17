#include <iostream>
#include <string>
using namespace std;


const int max_user = 1000000;
string user_data[max_user][2] = {
		{"ADMIN", "0812"}
	};
int user_balance[max_user] = {1500};
string user_inbox[max_user][10] = {
	{"Transaction Successful: Deposited ?1500"}
};







void dashboard(int id, string username, int balance){
	
	bool loop = true;
	while(loop){
		int system_choice;
		int inbox_num = 0;
		
		
		// inbox part
		for(int i = 0; i < 10; i++){
					if(user_inbox[id][i] != "\0"){
						inbox_num++;
					}
					else{
						break;
					}
		}
		
		cout << "\n\n=========================================================================\n\t\t\t    WELCOME" << endl;
		cout << "\t\t\t USER: " << username << "\n\t\t\t BALANCE: ?" << balance << "\n=========================================================================\n" <<endl;
		
		cout << "[1] - DEPOSIT\n[2] - WITHDRAW\n[3] - SEND\n[4] - TRANSACTION HISTORY\n[5] - EXIT\nchoice: ";
		cin >> system_choice;
		
		switch(system_choice){
			case 1:{
				int deposit = 0;
				
				cout << "\n\n=============================[DEPOSIT]=================================" << endl;
				cout << "Enter an ammount to deposit: ";
				cin >> deposit;
				
				if(deposit > 1000000){
					cout << "Deposit amount exceeds the maximum allowed limit. Please enter a smaller amount." << endl;
					break;

				}
				else if(deposit <= 0) {
       				 cout << "Invalid amount!" << endl;
       				 break;
  				}
				
				// deposit transaction history
				if(inbox_num < 10){
					for(int i = 0; i < 10; i++){
						if(user_inbox[id][i] == "\0"){
							user_inbox[id][i] = "Transaction Successful: Deposited ?" + to_string(deposit);
          					break;
						}
					}
				}
				else{
					for(int i = 0; i < 10; i++){
						if(i < 9){
							user_inbox[id][i] = user_inbox[id][i+1];	
						}
						else{
							user_inbox[id][i] = "Transaction Successful: Deposited ?" + to_string(deposit);
						}
					}
					
				}
				//
				
				
				cout << "Successfully deposited " << deposit << endl; 
				balance += deposit;
				user_balance[id] = balance;
				
				
				
				break;
			}
			
			case 2:{
				int withdraw = 0;
				
				
				cout << "\n\n=============================[WITHDRAW]=================================" << endl;
				cout << "Enter an Ammount to Withdraw: ";
				cin >> withdraw;
				
				if(withdraw <= balance && withdraw > 0){
					
					// withdraw transaction history
					if(inbox_num < 10){
						for(int i = 0; i < 10; i++){
							if(user_inbox[id][i] == "\0"){
								user_inbox[id][i] = "Transaction successful: Withdraw ?" + to_string(withdraw);
          						break;
							}
						}
					}
					else{
						for(int i = 0; i < 10; i++){
							if(i < 9){
								user_inbox[id][i] = user_inbox[id][i+1];	
							}
							else{
								user_inbox[id][i] = "Transaction successful: Withdraw ?" + to_string(withdraw);
							}
						}					
					}
					//
					
					
					cout << "You withdrew " << withdraw << " successfully.";
					balance -= withdraw;
					user_balance[id] = balance;
				}
				else{
					cout << "Not enough balance! Please try again!" << endl;
				}
				
				
				
				
				break;
			}
			
			case 3:{
				string name;
				int ammount = 0;
				bool send = false;
				int userID;
				
				cout << "\n\n=============================[SEND]=================================" << endl;
				cout << "Enter the username you want to send money\nUsername: ";
				cin >> name;
				
				for(int i = 0; i < max_user; i++){
					if(user_data[i][0] == name && user_data[i][0] != username){
						send = true;
						userID = i;
						break;
					}					
					else if(user_data[i][0] == "\0"){
						break;
					}
				}
				
				if(send){
					cout << "Enter an ammount to send: ";
					cin >> ammount;
					
					// sender transaction history
					if(ammount <= balance && ammount > 0){
						cout << "You Send " << ammount << " successfully! TO " << name << endl;
						
						if(inbox_num < 10){
							for(int i = 0; i < 10; i++){
								if(user_inbox[id][i] == "\0"){
									user_inbox[id][i] = "Transaction successful: Sent ?" + to_string(ammount) + " TO " + name;
          							break;
									}
								}
							}
						else{
							for(int i = 0; i < 10; i++){
									if(i < 9){
										user_inbox[id][i] = user_inbox[id][i+1];	
									}
									else{
										user_inbox[id][i] = "Transaction successful: Sent ?" + to_string(ammount) + " TO " + name;
									}
							}					
						}
						
					//
					
					// receiver transaction history
					int other_inbox = 0;
					
					for(int i = 0; i < 10; i++){
						if(user_inbox[userID][i] != "\0"){
							other_inbox++;
						}
						else{
							break;
						}
					}
					
					if(other_inbox < 10){
							for(int i = 0; i < 10; i++){
								if(user_inbox[userID][i] == "\0"){
									user_inbox[userID][i] = "Transaction successful: Received ?" + to_string(ammount) + " From " + username;
          							break;
									}
								}
							}
							else{
								for(int i = 0; i < 10; i++){
										if(i < 9){
											user_inbox[userID][i] = user_inbox[userID][i+1];	
										}
										else{
											user_inbox[userID][i] = "Transaction successful: Received ?" + to_string(ammount) + " From " + username;
										}
							}					
						}
										
					//
					
					
						
						
						user_balance[userID] += ammount;
						balance -= ammount;
						user_balance[id] = balance;
					}
					else{
						cout << "Not enough balance! Please try again!" << endl;
					}
				}
				else if(!send){
					cout << "Recipient username not found. Please verify the username and try again." << endl;
				}
				
				
				
				break;
			}
			
			case 4:{
				
				cout << "\n\n=================================[TRANSACTION HISTORY]================================================" << endl;
				
				for(int i = 0; i < 10; i++){
					if(user_inbox[id][i] != "\0"){
						cout <<"\n" << i + 1 << ". "<< user_inbox[id][i] << endl;
					}
					else{
						break;
					}
				}
				cout << "==========================================================================================" << endl;
				
				break;
			}
			case 5:{
				cout << "Exiting..........Log-out......." << endl;
				loop = false;
				break;
			}
			
			default:{
				break;
			}
		}
		
		
		
	}
	
	
}

bool check_if_int(string pin) {
    for (int i = 0; i < pin.size(); i++) {
        if (!isdigit(pin[i])){
        	return false;
		}
    }
    return true;
}






int main(){
	int id = 1;
	
	int system_choice;
	
	

	

	
	
	
	do{
		string username;
		string pin;
		cout << "=================================[BANKING MANAGEMENT SYSTEM]===========================================" << endl;
		cout << "\n[1] - log-in Account\n[2] - Register Account\n[3] - Exit\nEnter Choice: ";
		cin >> system_choice;
		
		switch(system_choice){
			case 1:{
				bool log_in = false;
				int your_id;
				cout << "\n=========================[log-in]=====================" << endl;
				cout << "Enter Username: ";
				cin >> username;
				cout << "Enter PIN: ";
				cin >> pin;
				
				
				for(int i = 0; i < id; i++){
					if(user_data[i][0] == username && user_data[i][1] == pin){
						log_in = true;
						your_id = i;
						break;
					}
				}
				
				if(log_in){
					dashboard(your_id, user_data[your_id][0], user_balance[your_id]);
				}
				else if(!log_in){
					cout << "The username or PIN you entered is incorrect. Access denied!" << endl;
				}
				
				
				
				
				break;
			}
			
			case 2:{
				bool create = true;
				cout << "\n=========================[CREATE ACCOUNT]=====================" << endl;
				cout << "Enter a username: ";
				cin >> username;
				cout << "Create 4-digit PIN: ";
				cin >> pin;
				
				if(pin.size() != 4){
					cout << "Invalid input. Your PIN must contain exactly 4 digits. Please try again!" << endl;
					break;
				}
				
				
				
				bool go_in = check_if_int(pin);
				
				
				
				if(go_in){
						bool create = true;
						for(int i = 0; i < id; i++){
						if(user_data[i][0] == username){
							create = false;
							break;
						}
					}
					
					if(create){
						cout << "Your account has been successfully created." << endl;
						user_data[id][0] = username;
						user_data[id][1] = pin;
						user_balance[id] = 0;
						id++;
						
					}
					
					else if(!create){
						cout << "The username you entered is already in use! Please choose a different username." << endl;
					}
					break;
				}
				
				else if(!go_in){
					cout << "Invalid input! The PIN must contain digits only. Please try again." << endl;
					break;
				}
				
				break;
			}
			
			case 3:{
				cout << "====================[SYSTEM ENDED]===================" << endl;
				break;
			}
			
			default:{
				cout << "Wrong choice!" << endl;
				break;
			}
		}
		
		cout << "\n" << endl;
		
		
	}while(system_choice != 3);
	
}
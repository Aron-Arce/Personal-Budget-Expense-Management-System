#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>



using namespace std;

struct Budget
{
	int categoryID;
	string name;
	double spendingLimit;

};

struct Expense
{
	int expenseID;
	int categoryID;
	string name;
	double amount;

};

void displayMenu();
void displayAccountSummary(double totalBudget, double userMoneySpent, double remainingBudget);
void displayManageBudgetsCategories(vector<Budget>& myBudget, double totalBudget);
void displayCategories(vector<Budget>& myBudget, double totalBudget);
void displayCategories2(vector<Budget>& myBudget);
void displayTransactions(vector<Expense>& myExpense, double userMoneySpent, vector<Budget>& myBudget);
void displayTransactions2(vector<Expense>& myExpense, vector<Budget>& myBudget);
void displayTransactionEdit();
void displayTransactionCategories(vector<Expense>& myExpense, vector<Budget>& myBudget, int position);

void saveData(vector<Budget>& mybudget);
void saveData(vector<Expense>& myExpense);

void loadData(vector<Budget>& mybudget);
void loadData(vector<Expense>& myExpense);

double userOption();
double accountSummaryOption(double totalBudget, double userMoneySpent, double remainingBudget);
double transactionsOptions(vector<Expense>& myExpense, double userMoneySpent, vector<Budget>& myBudget);
double transactionEditReponse();
double transactionCategoriesResponse(vector<Expense>& myExpense, vector<Budget>& myBudget, int position);
double transactionAmountResponse(vector<Expense>& myExpense, vector<Budget>& myBudget, int position);
double manageBudgetscategoriesOption(vector<Budget>& myBudget, double totalBudget);
double calculateTotalBudget(vector<Budget>& myBudget);
double calculateTotalSpent(vector<Expense>& myExpense);
double displayBudgetBreakdown(vector<Budget> myBudget, vector<Expense> myExpense, double totalBudget, double userMoneySpent, double remainingBudget);

int findID(vector<Budget>& myBudget, double totalBudget);
int findID2(vector<Budget>& myBudget, string message1);
int findTransactionID(vector<Expense>& myExpense, vector<Budget>& myBudget, string message);

char warningLimitBudget();
char confirmChoice(string question);
char confirmCategoryChoice(vector<Expense>& myExpense, vector<Budget>& myBudget, int choice6, int position);
char confirmDescriptionChoice(vector<Expense>& myExpense, vector<Budget>& myBudget, int position, string userDescription);
char confirmAmountChoice(vector<Expense>& myExpense, vector<Budget>& myBudget, int position, double userAmount);
char confirmtransactionDeletion(vector<Expense>& myExpense, vector<Budget>& myBudget, int position);

bool categoryExists(vector<Budget>& myBudget, int id);

string transactionDescriptionResponse(vector<Expense>& myExpense, vector<Budget>& myBudget, int position);

int main()
{

	vector<Budget> myBudget;  // A vector named myBudget that holds Budget data type
	Budget newItem;

	vector<Expense> myExpense;
	Expense newExpense;

	loadData(myBudget);
	loadData(myExpense);

	double totalBudget = 0;
	double userMoneySpent = 0;
	double remainingBudget = 0;


	int choice = -1;

	while (choice != 0)
	{
		displayMenu();
		choice = userOption();

		if (choice == 1)
		{
			int choice2 = -1; // We do another loop

			while (choice2 != 0)  // aslong choice is not 0 it repeats this loop
			{
				totalBudget = calculateTotalBudget(myBudget);  //It calculates the totalBudget
				userMoneySpent = calculateTotalSpent(myExpense);
				remainingBudget = totalBudget - userMoneySpent;

				displayAccountSummary(totalBudget, userMoneySpent, remainingBudget);  //Displays account summary
				choice2 = accountSummaryOption(totalBudget, userMoneySpent, remainingBudget); //Gives a return value

				if (choice2 == 1)
				{

					int choice4 = -1;

					while (choice4 != 0)
					{
						userMoneySpent = calculateTotalSpent(myExpense);

						if (myExpense.size() > 0)
						{
							displayTransactions(myExpense, userMoneySpent, myBudget);
							choice4 = transactionsOptions(myExpense, userMoneySpent, myBudget);
						}

						else
						{
							cout << "=================================" << endl;
							cout << "No Transaction Made Yet" << endl;
							cout << "=================================" << endl << endl;
							choice4 = 0;
						}

						if (choice4 == 1)
						{

								cout << "----- EDIT TRNASACTION -----" << endl << endl;
								int position = findTransactionID(myExpense, myBudget, "Enter the ID of the transaction to edit");
								cout << endl;

								if (position != -1)
								{

									int choice5 = -1;

										while (choice5 != 0)
										{
											displayTransactionEdit();
											choice5 = transactionEditReponse();
											
											if (choice5 == 1)
											{
												cout << "----- CHANGE TRANSACTION CATEGORY -----" << endl << endl;
												displayTransactionCategories(myExpense, myBudget, position);
												int choice6 = transactionCategoriesResponse(myExpense, myBudget, position);
												char userAnswer = confirmCategoryChoice(myExpense, myBudget, choice6, position);

												if (userAnswer == 'y' || userAnswer == 'Y')
												{
													myExpense[position].categoryID = choice6;
													saveData(myExpense);
													cout << endl;
													cout << "Category Changed." << endl << endl;
													choice5 = 0;
												}

												else
												{
													cout << endl;
													cout << "No changes made." << endl << endl;
													choice5 = 0;
												}
											}

											else if (choice5 == 2)
											{
												cout << "----- CHANGE TRANSACTION DESCRIPTION -----" << endl << endl;
												cout << "=======================================" << endl;
												cout << "Current Description: " << myExpense[position].name << endl;
												cout << "=======================================" << endl << endl;

												cout << "Enter the new description" << endl;
												string userDescription = transactionDescriptionResponse(myExpense, myBudget, position);
												char userAnswer = confirmDescriptionChoice(myExpense, myBudget, position, userDescription);
												
												if (userAnswer == 'y' || userAnswer == 'Y')
												{
													myExpense[position].name = userDescription;
													saveData(myExpense);
													cout << endl;
													cout << "Category Changed." << endl << endl;
													choice5 = 0;
												}

												else
												{
													cout << endl;
													cout << "No changes made." << endl << endl;
													choice5 = 0;
												}

											}

											else if (choice5 == 3)
											{
												cout << "----- CHANGE TRANSACTION AMOUNT -----" << endl << endl;
												cout << "=======================================" << endl;
												cout << "Curren Amount: $" << myExpense[position].amount << endl;
												cout << "=======================================" << endl << endl;

												cout << "Enter the new amount" << endl;
												double userAmount = transactionAmountResponse(myExpense, myBudget, position);
												char userAnswer = confirmAmountChoice(myExpense, myBudget, position, userAmount);
											
												if (userAnswer == 'y' || userAnswer == 'Y')
												{
													myExpense[position].amount = userAmount;
													saveData(myExpense);
													cout << endl;
													cout << "Category Changed." << endl << endl;
													choice5 = 0;
												}

												else
												{
													cout << endl;
													cout << "No changes made." << endl << endl;
													choice5 = 0;
												}
											}

										}

								}

						}

						else if (choice4 == 2)
						{

							cout << "----- DELETE TRANSACTION -----" << endl << endl;
							
							int position = findTransactionID(myExpense, myBudget, "Enter the ID of the transaction to delete");
							cout << endl;

							if (position != -1)
							{				
								char userAnswer = confirmtransactionDeletion(myExpense, myBudget, position);

								if (userAnswer == 'y' || userAnswer == 'Y')
								{
									myExpense.erase(myExpense.begin() + position);
									saveData(myExpense);
									cout << endl;
									cout << "Transaction deleted" << endl << endl;
								}

								else
								{
									cout << endl;
									cout << "No changes made." << endl << endl;
								}
							}

						}


					}

					cout << endl;
				}

				else if (choice2 == 2)
				{
					int choice6 = -1;
						
						while (choice6 != 0)
						{	
							if (myBudget.size() > 0)
							{
								choice6 = displayBudgetBreakdown(myBudget, myExpense, totalBudget, userMoneySpent, remainingBudget);
								cout << endl;
							}

							else
							{
								cout << "=================================" << endl;
								cout << "No Budget Has Been Set Yet" << endl;
								cout << "=================================" << endl << endl;
								choice6 = 0;
							}
						}
				}

				else if (choice2 == 3)
				{
					int choice3 = -1;

					while (choice3 != 0)  // another loop
					{
						totalBudget = calculateTotalBudget(myBudget); // Calculates total Budget Again

						displayManageBudgetsCategories(myBudget, totalBudget);
						choice3 = manageBudgetscategoriesOption(myBudget, totalBudget);

						if (choice3 == 1)
						{
							if (myBudget.size() > 0)
							{
								char warningResponse = warningLimitBudget();

								if (warningResponse == 'y' || warningResponse == 'Y')
								{
									int position = findID(myBudget, totalBudget);

									if (position != -1)
									{
										double newLimit;

										cout << "Editing: " << myBudget[position].name << endl;
										cout << "Current limit: $" << myBudget[position].spendingLimit << endl;
										cout << "Insert New Limit." << endl;
										cout << "User: $";
										cin >> newLimit;

										while (cin.fail() || newLimit < 0)
										{
											cout << endl;
											cout << "==========================================" << endl;
											cout << "Invalid Input" << endl;
											cout << "Please enter a number that is 0 or higher." << endl;
											cout << "==========================================" << endl << endl;

											cin.clear();
											cin.ignore(1000, '\n');

											cout << "Insert New Limit." << endl;
											cout << "User: $";
											cin >> newLimit;
										}

										myBudget[position].spendingLimit = newLimit;

										saveData(myBudget);

									}
								}

								else
								{
									cout << "No changes Made." << endl << endl;
								}
							}
							
							else
							{
								cout << "=============================" << endl;
								cout << "No Categories To Be Found" << endl;
								cout << "=============================" << endl << endl;
							}

						}
						

						else if (choice3 == 2)
						{

							cout << "---- ADD A NEW CATEGORY ----" << endl;
							cout << "Add a Category Name." << endl;
							cout << "User: ";
							cin.ignore(1000, '\n');
							getline(cin, newItem.name);

							while (newItem.name.empty())
							{
								cout << "Name can't be empty. Try again." << endl;
								cout << "User: ";
								getline(cin, newItem.name);
							}
							
							int maxID = 0;
							for (int j = 0; j < myBudget.size(); j++)
							{
								if (myBudget[j].categoryID > maxID)
								{
									maxID = myBudget[j].categoryID;
								}
							}
							
							newItem.categoryID = maxID + 1;
							
							double newLimit;
							
							cout << "What will be the Budget Limit for this Category?" << endl;
							cout << "User: $";
							cin >> newLimit;

							while (cin.fail() || newLimit < 0)
							{
								cout << "Please enter a number that is 0 or higher." << endl;
								cin.clear();
								cin.ignore(1000, '\n');
								cout << "User: $";
								cin >> newLimit;
							}

							newItem.spendingLimit = newLimit;
							myBudget.push_back(newItem);
							saveData(myBudget);
							cout << endl;


						}

						else if (choice3 == 3)
						{
							cout << "---- RENAME A CATEGORY ----" << endl;

							if (myBudget.size() > 0)
							{
								int position = findID(myBudget, totalBudget);

								if (position != -1)
								{
									string newName;

									cout << "Current name: " << myBudget[position].name << endl;
									cout << "Add the New Category Name." << endl;
									cout << "User: ";
									cin.ignore(1000, '\n');
									getline(cin, newName);

									while (newName.empty())
									{
										cout << "Name can't be empty. Try again." << endl;
										cout << "User: ";
										getline(cin, newName);
									}

									cout << endl;
									cout << "Current name: " << myBudget[position].name << endl;
									cout << "New name:     " << newName << endl << endl;

									char sure = confirmChoice("Save this change?");

									if (sure == 'y' || sure == 'Y')
									{
										myBudget[position].name = newName;
										saveData(myBudget);
										cout << "Category renamed." << endl << endl;
									}

									else
									{
										cout << "No changes made." << endl << endl;
									}

								}
							}

							else
							{
								cout << "=============================" << endl;
								cout << "No Categories To Be Found" << endl;
								cout << "=============================" << endl << endl;
							}
							
						
						}

						else if (choice3 == 4)
						{
							cout << "---- DELETE A CATEGORY ----" << endl;

							if (myBudget.size() > 0)
							{
								int position = findID(myBudget, totalBudget);

								if (position != -1)
								{
									cout << "Current Category Chosen: " << myBudget[position].name << endl;

									char sure = confirmChoice("Permanently delete this category?");

									if (sure == 'y' || sure == 'Y')
									{
										myBudget.erase(myBudget.begin() + position);	// Starts at the first item and adds position
										saveData(myBudget);
										cout << "Category deleted." << endl << endl;
									}

									else
									{
										cout << "No changes made." << endl << endl;
									}
								}
							}

							else
							{
								cout << "=============================" << endl;
								cout << "No Categories To Be Found" << endl;
								cout << "=============================" << endl << endl;
							}

						}




					}
				}

				else if (choice2 == 4)
				{
					cout << "---- ADD AN EXPENSE ----" << endl << endl;

					if (myBudget.size() == 0)
					{
						cout << "=================================" << endl;
						cout << "!! Please add a category first !!" << endl;
						cout << "=================================" << endl << endl;

					}
					
					else
					{
						displayCategories2(myBudget);
						int position = findID2(myBudget, "Which category is this expense for?");

						if (position != -1)
						{
							string itemBought;
							double itemCost;

							cout << endl;
							cout << "what is this expense for?" << endl;
							cout << "User: ";
							cin.ignore(1000, '\n');
							getline(cin, itemBought);


							while (itemBought.empty())
							{
								cout << "Name can't be empty. Try again." << endl;
								cout << "User: ";
								getline(cin, itemBought);
							}
							
							cout << endl;
							cout << "How much did it cost?" << endl;
							cout << "User: $";
							cin >> itemCost;
							
							while (cin.fail() || itemCost <= 0)
							{
								cout << "Please enter a number that is higher than 0." << endl;
								cin.clear();
								cin.ignore(1000, '\n');
								cout << "User: $";
								cin >> itemCost;
							}
							
							int maxID = 0;
							for (int j = 0; j < myExpense.size(); j++)
							{
								if (myExpense[j].expenseID > maxID)
								{
									maxID = myExpense[j].expenseID;
								}
							}

							newExpense.expenseID = maxID + 1;

							newExpense.categoryID = myBudget[position].categoryID;
							newExpense.name = itemBought;
							newExpense.amount = itemCost;

							myExpense.push_back(newExpense);
							saveData(myExpense);

							cout << endl << endl;
						}
					}

				}
			}
		}

		else if (choice == 2)
		{
			saveData(myBudget);
			saveData(myExpense);
			cout << "Data Saved." << endl << endl;
		}
	}
	saveData(myBudget);
	saveData(myExpense);

	return 0;

}


void displayMenu()
{
	cout << "======== Personal Budget & Expense Management System ========" << endl;
	cout << "|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||" << endl << endl;
	cout << "1. Account Summary" << endl;
	cout << "2. Save Data" << endl;
	cout << "0. Exit" << endl;
	cout << "-------------------------------------------------------------" << endl;

}

double userOption()
{
	double userResponse; //User Responds to the displayMenu

	cout << "User: ";
	cin >> userResponse;


	bool validResponse = false;

	while (validResponse == false)
	{
		if (cin.fail())
		{

			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Input" << endl;
			cin.clear();
			cin.ignore(1000, '\n');

			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;

			displayMenu();
			cout << "User: ";
			cin >> userResponse;
		}

		else if (userResponse == 1)
		{
			cout << endl;
			validResponse = true;
			return 1;
		}

		else if (userResponse == 2)
		{
			cout << endl;
			validResponse = true;
			return 2;
		}

		else if (userResponse == 0)
		{
			cout << "Shutting Off" << endl;
			validResponse = true;
			return 0;
		}

		else  // This checks for whole numbers no decimals.
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Option" << endl;
			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;
			displayMenu();
			cout << "User: ";
			cin >> userResponse;
		}
	}
	return 0;


}



void displayAccountSummary(double totalBudget, double userMoneySpent, double remainingBudget)
{

	if (remainingBudget < 0)
	{
		cout << "========================================" << endl;
		cout << "           BUDGET WARNING!" << endl;
		cout << "========================================" << endl << endl;

		cout << "You have exceeded your budget limit!" << endl;
		cout << "Please review your expenses." << endl;
		cout << "----------------------------------------" << endl << endl;
	}


	cout << fixed << setprecision(2);
	cout << "+ ACCOUNT SUMMARY +" << endl; //I want to add a date
	cout << "------------------------" << endl;
	cout << "Total Budget: $" << totalBudget << endl;
	cout << "Spent this month: $" << userMoneySpent << endl;
	cout << "Total Budget remaining: $" << remainingBudget << endl;
	cout << "------------------------" << endl;
	cout << "1. View Transactions" << endl;
	cout << "2. Budget Breakdown" << endl;
	cout << "3. Manage Budgets & Categories" << endl;
	cout << "4. Add Expense" << endl;
	cout << "0. Back to Main Menu" << endl;
	cout << "------------------------" << endl;

}

double accountSummaryOption(double totalBudget, double userMoneySpent, double remainingBudget)
{
	double userResponse; //User Responds to the accountSummary

	cout << "User: ";
	cin >> userResponse;

	bool validResponse = false;

	while (validResponse == false)
	{

		if (cin.fail())  //Verifies for only number response.
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Input" << endl;
			cin.clear();
			cin.ignore(1000, '\n');

			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;

			displayAccountSummary(totalBudget, userMoneySpent, remainingBudget);
			cout << "User: ";
			cin >> userResponse;
		}

		else if (userResponse == 1)
		{
			cout << endl;
			validResponse = true;
			return 1;
		}

		else if (userResponse == 2)
		{
			cout << endl;
			validResponse = true;
			return 2;
		}

		else if (userResponse == 3)
		{
			cout << endl;
			validResponse = true;
			return 3;
		}

		else if (userResponse == 4)
		{
			cout <<  endl;
			validResponse = true;
			return 4;
		}

		else if (userResponse == 0)
		{
			cout << endl;
			validResponse = true;
			return 0;
		}

		else
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Option" << endl;
			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;

			displayAccountSummary(totalBudget, userMoneySpent, remainingBudget);
			cout << "User: ";
			cin >> userResponse;
		}

	}

	return 0;
}


double calculateTotalBudget(vector<Budget>& myBudget)
{
	double total = 0;

	for (int j = 0; j < myBudget.size(); j++)
	{
		total += myBudget[j].spendingLimit;
	}

	return total;
}

double calculateTotalSpent(vector<Expense>& myExpense)
{
	double total = 0;

	for (int j = 0; j < myExpense.size();j++)
	{
		total += myExpense[j].amount;
	}

	return total;
}

void displayManageBudgetsCategories(vector<Budget>& myBudget, double totalBudget)
{
	// myBudget.push_back({ 1, "Mom", 100 });

	cout << "+ MANAGE BUDGETS & CATEGORIES +" << endl;
	cout << "----------------------------------------" << endl;
	cout << left << setw(6) << "ID#";
	cout << setw(19) << "Category" << "$ ";
	cout << right << setw(13) << "Monthly Limit" << endl;
	cout << "----------------------------------------" << endl;

	for (int j = 0;j < myBudget.size(); j++)
	{
		cout << left << setw(6) << myBudget[j].categoryID
			<< setw(19) << myBudget[j].name
			<< "$ " << right << setw(13) << fixed << setprecision(2) << myBudget[j].spendingLimit << endl;


	}


	cout << "========================================" << endl;
	cout << left << setw(13) << "Total Budget:"
		<< right << setw(13) << "$" << setw(14) << totalBudget << endl;
	cout << "========================================" << endl;
	cout << "1. Edit a Category Limit" << endl;
	cout << "2. Add a New Category" << endl;
	cout << "3. Rename a Category" << endl;
	cout << "4. Delete a Category" << endl;
	cout << "0. Back to Account Summary" << endl;
	cout << "----------------------------------------" << endl;

}

int findID(vector<Budget>& myBudget, double totalBudget)
{
	double chosenID;

	displayCategories(myBudget, totalBudget);
	cout << "Which Category Would You Like To choose?" << endl;
	cout << "Enter the ID of the Category: ";
	cin >> chosenID;

	while (cin.fail() || chosenID != static_cast<int>(chosenID)) // it repeats if cin.fail or the answer isn't whole number
	{
		cout << endl;
		cout << "================" << endl;
		cout << "Invalid Input" << endl;
		cout << "Please enter a whole number" << endl;
		cout << "================" << endl << endl;

		cin.clear();
		cin.ignore(1000, '\n');

		displayCategories(myBudget, totalBudget);
		cout << "Enter the ID of the Category ";
		cin >> chosenID;
	}
	
	for (int j = 0; j < myBudget.size(); j++)
	{
		if (chosenID == myBudget[j].categoryID)
		{
			cout << endl << "Successfully found the item: " << myBudget[j].name << endl;
			return j;
		}
	}

	cout << "No category has that ID." << endl;
	return -1;
}

int findID2(vector<Budget>& myBudget, string message1)
{
	double chosenID;

	cout << message1 << endl;
	cout << "Enter the ID of the Category: ";
	cin >> chosenID;

	while (cin.fail() || chosenID != static_cast<int>(chosenID)) // it repeats if cin.fail or the answer isn't whole number
	{
		cout << endl;
		cout << "================" << endl;
		cout << "Invalid Input" << endl;
		cout << "Please enter a whole number" << endl;
		cout << "================" << endl << endl;

		cin.clear();
		cin.ignore(1000, '\n');

		displayCategories2(myBudget);
		cout << "Enter the ID of the Category: ";
		cin >> chosenID;
	}

	for (int j = 0; j < myBudget.size(); j++)
	{
		if (chosenID == myBudget[j].categoryID)
		{
			cout << endl << "Successfully found the item: " << myBudget[j].name << endl;
			return j;
		}
	}

	cout << endl;
	cout << "No category has that ID." << endl << endl;

	return -1;
}

int findTransactionID(vector<Expense>& myExpense, vector<Budget>& myBudget, string message)
{
	double chosenID;

	displayTransactions2(myExpense, myBudget);

	cout << message << endl;
	cout << "-----------------------------------------" << endl;
	cout << "User: ";
	cin >> chosenID;

	while (cin.fail() || chosenID != static_cast<int>(chosenID) || chosenID <= 0) // it repeats if cin.fail or the answer isn't whole number
	{
		cout << endl;
		cout << "=============" << endl;
		cout << "Invalid Input" << endl;
		cout << "Try Again" << endl;
		cout << "=============" << endl << endl;

		cin.clear();
		cin.ignore(1000, '\n');

		displayTransactions2(myExpense, myBudget);
		cout << "Enter the ID of the transaction to edit" << endl;
		cout << "---------------------------------------" << endl;
		cout << "User: ";
		cin >> chosenID;
	}

	for (int j = 0; j < myExpense.size(); j++)
	{
		if (chosenID == myExpense[j].expenseID)
		{
			cout << endl << "Successfully found ID: " << myExpense[j].expenseID << endl << endl;

			string categoryName = "Deleted Category";

			for (int k = 0;k < myBudget.size(); k++)
			{
				if (myBudget[k].categoryID == myExpense[j].categoryID)
				{
					categoryName = myBudget[k].name;
					break;
				}
			}

			cout << "Category: " << categoryName << endl;
			cout << "Description: " << myExpense[j].name << endl;
			cout << "Amount: $" << myExpense[j].amount << endl;
			return j;
		}
	}

	cout << "No category has that ID." << endl;
	return -1;
}

double manageBudgetscategoriesOption(vector<Budget>& myBudget, double totalBudget)
{
	double userResponse; //User Responds to the ManageBudgetsCategories

	cout << "User: ";
	cin >> userResponse;

	bool validResponse = false;

	while (validResponse == false)
	{

		if (cin.fail())
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Input" << endl;
			cin.clear();
			cin.ignore(1000, '\n');

			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;
			displayManageBudgetsCategories(myBudget, totalBudget);
			cout << "User: ";
			cin >> userResponse;
		}

		else if (userResponse == 1)
		{
			cout << endl;
			validResponse = true;
			return 1;
		}

		else if (userResponse == 2)
		{
			cout << endl;
			validResponse = true;
			return 2;
		}

		else if (userResponse == 3)
		{
			cout << endl;
			validResponse = true;
			return 3;
		}

		else if (userResponse == 4)
		{
			cout << endl;
			validResponse = true;
			return 4;
		}

		else if (userResponse == 0)
		{
			cout << endl;
			validResponse = true;
			return 0;
		}

		else
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Option" << endl;
			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;

			displayManageBudgetsCategories(myBudget, totalBudget);
			cout << "User: ";
			cin >> userResponse;
		}

	}

	return 0;
}


void displayCategories(vector<Budget>& myBudget, double totalBudget)
{
	cout << "+ CATEGORIES +" << endl;
	cout << "----------------------------------------" << endl;
	cout << left << setw(6) << "ID#";
	cout << setw(19) << "Category" << "$ ";
	cout << right << setw(13) << "Monthly Limit" << endl;
	cout << "----------------------------------------" << endl;

	for (int j = 0;j < myBudget.size(); j++)
	{
		cout << left << setw(6) << myBudget[j].categoryID
			<< setw(19) << myBudget[j].name
			<< "$ " << right << setw(13) << fixed << setprecision(2) << myBudget[j].spendingLimit << endl;


	}


	cout << "========================================" << endl;
	cout << left << setw(13) << "Total Budget:"
		<< right << setw(13) << "$" << setw(14) << totalBudget << endl;
	cout << "========================================" << endl;
}

void displayCategories2(vector<Budget>& myBudget)
{
	cout << "+ CATEGORIES +" << endl;
	cout << "----------------------------------------" << endl;
	cout << left << setw(6) << "ID#";
	cout << setw(19) << "Category" << "$ ";
	cout << right << setw(13) << "Monthly Limit" << endl;
	cout << "----------------------------------------" << endl;

	for (int j = 0;j < myBudget.size(); j++)
	{
		cout << left << setw(6) << myBudget[j].categoryID
			<< setw(19) << myBudget[j].name
			<< "$ " << right << setw(13) << fixed << setprecision(2) << myBudget[j].spendingLimit << endl;


	}


	cout << "========================================" << endl;
}

void displayTransactions(vector<Expense>& myExpense, double userMoneySpent,vector<Budget>& myBudget)
{
	cout << "+ VIEW TRANSACTIONS +" << endl;
	cout << "----------------------------------------------------------" << endl;
	cout << left << setw(6) << "ID#";
	cout << setw(19) << "Category";
	cout << setw(21) << "Description";
	 cout << "$" << right << setw(11) << "Amount" << endl;
	cout << "----------------------------------------------------------" << endl;

	for (int j = 0;j < myExpense.size(); j++)
	{
		string categoryName = "Deleted Category";

		for (int k = 0;k < myBudget.size(); k++)
		{
			if (myBudget[k].categoryID == myExpense[j].categoryID)
			{ 
					categoryName = myBudget[k].name;
					break;
			}
		}
		
		cout << left << setw(6) << myExpense[j].expenseID
			<< setw(19) << categoryName << setw(21) << myExpense[j].name
			<< "$ " << right << setw(10) << fixed << setprecision(2) << myExpense[j].amount << endl;


	}


	cout << "==========================================================" << endl;
	cout << left << setw(30) << "Total Spent:"
		<< right << setw(17) << "$" << setw(11) << userMoneySpent << endl;
	cout << "==========================================================" << endl;
	
	cout << "1. Edit a Transaction" << endl;
	cout << "2. Delete a Transaction" << endl;
	cout << "0. Back to Account Summary" << endl;
	cout << "----------------------------------------------------------" << endl;
}

void displayTransactions2(vector<Expense>& myExpense, vector<Budget>& myBudget)
{
	cout << "+ TRANSACTIONS +" << endl;
	cout << "----------------------------------------------------------" << endl;
	cout << left << setw(6) << "ID#";
	cout << setw(19) << "Category";
	cout << setw(21) << "Description";
	cout << "$" << right << setw(11) << "Amount" << endl;
	cout << "----------------------------------------------------------" << endl;

	for (int j = 0;j < myExpense.size(); j++)
	{
		string categoryName = "Deleted Category";

		for (int k = 0;k < myBudget.size(); k++)
		{
			if (myBudget[k].categoryID == myExpense[j].categoryID)
			{
				categoryName = myBudget[k].name;
				break;
			}
		}

		cout << left << setw(6) << myExpense[j].expenseID
			<< setw(19) << categoryName << setw(21) << myExpense[j].name
			<< "$ " << right << setw(10) << fixed << setprecision(2) << myExpense[j].amount << endl;


	}


	cout << "==========================================================" << endl;
}

double transactionsOptions(vector<Expense>& myExpense, double userMoneySpent, vector<Budget>& myBudget)
{
	double userResponse;

	cout << "User: ";
	cin >> userResponse;

	bool validResponse = false;

	while (validResponse == false)
	{

		if (cin.fail())
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Input" << endl;
			cin.clear();
			cin.ignore(1000, '\n');

			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;
			displayTransactions(myExpense, userMoneySpent, myBudget);
			cout << "User: ";
			cin >> userResponse;
		}

		else if (userResponse == 1)
		{
			cout << endl;
			validResponse = true;
			return 1;
		}

		else if (userResponse == 2)
		{
			cout << endl;
			validResponse = true;
			return 2;
		}

		else if (userResponse == 0)
		{
			cout << endl;
			validResponse = true;
			return 0;
		}

		else  // This checks for whole numbers no decimals.
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Option" << endl;
			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;
			displayTransactions(myExpense, userMoneySpent, myBudget);
			cout << "User: ";
			cin >> userResponse;
		}

	}

	return 0;
}

void displayTransactionEdit()
{
	cout << "What Do You Want To Change?" << endl;
	cout << "1. Category" << endl;
	cout << "2. Description" << endl;
	cout << "3. Amount" << endl;
	cout << "0. Cancel" << endl;
}

double transactionEditReponse()
{
	double userResponse;

	cout << "-------------------------------------" << endl;
	cout << "User: ";
	cin >> userResponse;

	bool validResponse = false;

	while (validResponse == false)
	{

		if (cin.fail())
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Input" << endl;
			cin.clear();
			cin.ignore(1000, '\n');

			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;
			displayTransactionEdit();
			cout << "User: ";
			cin >> userResponse;
		}

		else if (userResponse == 1)
		{
			cout << endl;
			validResponse = true;
			return 1;
		}

		else if (userResponse == 2)
		{
			cout << endl;
			validResponse = true;
			return 2;
		}

		else if (userResponse == 3)
		{
			cout << endl;
			validResponse = true;
			return 3;
		}

		else if (userResponse == 0)
		{
			cout << endl;
			validResponse = true;
			return 0;
		}

		else  // This checks for whole numbers no decimals.
		{
			cout << endl;
			cout << "================" << endl;
			cout << "Invalid Option" << endl;
			cout << "Please Try again" << endl;
			cout << "================" << endl << endl;
			displayTransactionEdit();
			cout << "User: ";
			cin >> userResponse;
		}

	}

	return 0;
}

void displayTransactionCategories(vector<Expense>& myExpense, vector<Budget>& myBudget, int position)
{
	string categoryName = "Deleted Category";

			for (int k = 0;k < myBudget.size(); k++)
			{
				if (myBudget[k].categoryID == myExpense[position].categoryID)
				{
					categoryName = myBudget[k].name;
					break;
				}
			}


	cout << "=======================================" << endl;
	cout << "Current Category: " << categoryName << endl;
	cout << "=======================================" << endl << endl;

	cout << "Available Categories:" << endl;
	cout << "---------------------" << endl;
	cout << left << setw(5) << "ID#" << left << setw(3) << "|" << "Category" << endl;
	cout << "-----|---------------" << endl;
	
	
	for (int j = 0;j < myBudget.size(); j++)
	{
		cout << left << setw(5) << myBudget[j].categoryID
			<< setw(2) << "|" << myBudget[j].name << endl;


	}

	cout << "________________________________" << endl;
	cout << "Enter the ID of the new category" << endl;
}

bool categoryExists(vector<Budget>& myBudget, int id)
{
	for (int j = 0;j < myBudget.size();j++)
	{
		if (myBudget[j].categoryID == id)
		{
			return true;
		}
	}

	return false;
}


double transactionCategoriesResponse(vector<Expense>& myExpense, vector<Budget>& myBudget, int position)
{
	double userResponse;

	cout << "-------------------------------------" << endl;
	cout << "User: ";
	cin >> userResponse;

	while (cin.fail() || userResponse <= 0 || userResponse != static_cast<int>(userResponse)
			|| !categoryExists(myBudget, static_cast<int>(userResponse)))
	{
		cout << endl;
		cout << "================" << endl;
		cout << "Invalid Input" << endl;
		cin.clear();
		cin.ignore(1000, '\n');

		cout << "Please Try again" << endl;
		cout << "================" << endl << endl;
		displayTransactionCategories(myExpense, myBudget, position);
		cout << "User: ";
		cin >> userResponse;
	}
	
	return userResponse;
}



char confirmCategoryChoice(vector<Expense>& myExpense, vector<Budget>& myBudget, int choice6, int position)
{
	string categoryName = "Deleted Category";
	string newCategoryName;

	for (int k = 0;k < myBudget.size(); k++)
	{
		if (myBudget[k].categoryID == myExpense[position].categoryID)
		{
			categoryName = myBudget[k].name;
			break;
		}
	}

	for (int j = 0; j < myBudget.size(); j++)
	{
		if (choice6 == myBudget[j].categoryID)
		{
			newCategoryName = myBudget[j].name;
		}
	}

	cout << endl;
	cout << "----- CONFIRM CATEGORY CHANGE -----" << endl << endl;
	cout << "Transaction Description: " << myExpense[position].name << endl;
	cout << "Current Category: " << categoryName << endl;
	cout << "New Category: " << newCategoryName << endl;

	char answer;

	while (true)
	{
		cout << endl;
		cout << "Save this change?" << " (y/n): ";
		cin >> answer;
		cin.ignore(1000, '\n');

		if (answer == 'y' || answer == 'Y' ||
			answer == 'n' || answer == 'N')
		{
			return answer;
		}

		cout << endl;
		cout << "=====================" << endl;
		cout << "Invalid Answer" << endl;
		cout << "Please enter y or n." << endl;
		cout << "=====================" << endl << endl;
	}


}

string transactionDescriptionResponse(vector<Expense>& myExpense, vector<Budget>& myBudget, int position)
{
	string userResponse;

	cout << "-------------------------------------" << endl;
	cout << "User: ";
	cin.ignore(1000, '\n');
	getline(cin, userResponse);

	while (cin.fail() || userResponse.empty() )
	{
		cout << endl;
		cout << "================" << endl;
		cout << "Invalid Input" << endl;
		//cin.clear();
		//cin.ignore(1000, '\n');

		cout << "Please Try again" << endl;
		cout << "================" << endl << endl;
		cout << "Enter the new description" << endl;
		cout << "-------------------------------------" << endl;
		cout << "User: ";
		cin >> userResponse;
	}

	return userResponse;
}

char confirmDescriptionChoice(vector<Expense>& myExpense, vector<Budget>& myBudget, int position, string userDescription)
{
	string categoryName = "Deleted Category";

	for (int k = 0;k < myBudget.size(); k++)
	{
		if (myBudget[k].categoryID == myExpense[position].categoryID)
		{
			categoryName = myBudget[k].name;
			break;
		}
	}

	cout << endl;
	cout << "----- CONFIRM DESCRIPTION CHANGE -----" << endl << endl;
	cout << "Category: " << categoryName << endl;
	cout << "Current Description: " << myExpense[position].name << endl;
	cout << "New Description: " << userDescription << endl;

	char answer;

	while (true)
	{
		cout << endl;
		cout << "Save this change?" << " (y/n): ";
		cin >> answer;
		cin.ignore(1000, '\n');

		if (answer == 'y' || answer == 'Y' ||
			answer == 'n' || answer == 'N')
		{
			return answer;
		}

		cout << endl;
		cout << "=====================" << endl;
		cout << "Invalid Answer" << endl;
		cout << "Please enter y or n." << endl;
		cout << "=====================" << endl << endl;
	}


}

double transactionAmountResponse(vector<Expense>& myExpense, vector<Budget>& myBudget, int position)
{
	double userResponse;

	cout << "-------------------------------------" << endl;
	cout << "User: $";
	cin >> userResponse;

	while (cin.fail() || userResponse <= 0)
	{
		cout << endl;
		cout << "================" << endl;
		cout << "Invalid Input" << endl;
		cin.clear();
		cin.ignore(1000, '\n');

		cout << "Please Try again" << endl;
		cout << "================" << endl << endl;
		// displayTransactionCategories(myExpense, myBudget, position);
		cout << "Enter the new amount" << endl;
		cout << "-------------------------------------" << endl;
		cout << "User: $";
		cin >> userResponse;
	}

	return userResponse;
}

char confirmAmountChoice(vector<Expense>& myExpense, vector<Budget>& myBudget, int position, double userAmount)
{
	string categoryName = "Deleted Category";

	for (int k = 0;k < myBudget.size(); k++)
	{
		if (myBudget[k].categoryID == myExpense[position].categoryID)
		{
			categoryName = myBudget[k].name;
			break;
		}
	}

	cout << endl;
	cout << "----- CONFIRM DESCRIPTION CHANGE -----" << endl << endl;
	cout << "Category: " << categoryName << endl;
	cout << "Description: " << myExpense[position].name << endl;
	cout << "New Amount: $" << userAmount << endl;

	char answer;

	while (true)
	{
		cout << endl;
		cout << "Save this change?" << " (y/n): ";
		cin >> answer;
		cin.ignore(1000, '\n');

		if (answer == 'y' || answer == 'Y' ||
			answer == 'n' || answer == 'N')
		{
			return answer;
		}

		cout << endl;
		cout << "=====================" << endl;
		cout << "Invalid Answer" << endl;
		cout << "Please enter y or n." << endl;
		cout << "=====================" << endl << endl;
	}


}

char confirmtransactionDeletion(vector<Expense>& myExpense, vector<Budget>& myBudget, int position)
{
	string categoryName = "Deleted Category";

	for (int k = 0;k < myBudget.size(); k++)
	{
		if (myBudget[k].categoryID == myExpense[position].categoryID)
		{
			categoryName = myBudget[k].name;
			break;
		}
	}

	cout << endl;
	cout << "----- CONFIRM DELETION -----" << endl << endl;
	cout << "Category: " << categoryName << endl;
	cout << "Description: " << myExpense[position].name << endl;
	cout << "Amount: $" << myExpense[position].amount << endl;

	char answer;

	while (true)
	{
		cout << endl;
		cout << "Save this change?" << " (y/n): ";
		cin >> answer;
		cin.ignore(1000, '\n');

		if (answer == 'y' || answer == 'Y' ||
			answer == 'n' || answer == 'N')
		{
			return answer;
		}

		cout << endl;
		cout << "=====================" << endl;
		cout << "Invalid Answer" << endl;
		cout << "Please enter y or n." << endl;
		cout << "=====================" << endl << endl;
	}

}


char warningLimitBudget()
{
	char warningResponse;
	bool validAnswer = false;

	while (validAnswer == false) // set a loop
	{
		cout << "========================================" << endl;
		cout << " !! WARNING: EDITING A CATEGORY LIMIT !!" << endl;
		cout << "========================================" << endl;
		cout << "Changing a limit will also change your" << endl;
		cout << "Total Budget and your Budget Remaining." << endl << endl;
		cout << "Do you want to continue? (y/n): ";
		cin >> warningResponse;
		cin.ignore(1000, '\n');

		if (warningResponse == 'y' || warningResponse == 'Y' ||
			warningResponse == 'n' || warningResponse == 'N')
		{
			validAnswer = true; //leaves the loop
			return warningResponse;
		}

		else
		{
			cout << endl;
			cout << "=====================" << endl;
			cout << "Invalid Answer" << endl;
			cout << "Please enter y or n." << endl;
			cout << "=====================" << endl << endl;
		}

	}
}

char confirmChoice(string question)
{
	char answer;

	while (true)
	{
		cout << question << " (y/n): ";
		cin >> answer;
		cin.ignore(1000, '\n');

		if (answer == 'y' || answer == 'Y' ||
			answer == 'n' || answer == 'N')
		{
			return answer;
		}

		cout << endl;
		cout << "=====================" << endl;
		cout << "Invalid Answer" << endl;
		cout << "Please enter y or n." << endl;
		cout << "=====================" << endl << endl;
	}
}

double displayBudgetBreakdown(vector<Budget> myBudget, vector<Expense> myExpense, double totalBudget, double userMoneySpent, double remainingBudget)
{
	double userResponse;

	cout << "+ BUDGET BREAKDOWN +" << endl;
	cout << "------------------------------------------------------------------------" << endl;
	cout << left << setw(6) << "ID#" << setw(18) << "Category" << setw(12) << "Limit"
		<< setw(12) << "Spent" << setw(10) << "Left" << "Budget Used" << endl;
	cout << "------------------------------------------------------------------------" << endl;
	

	for (int j = 0;j < myBudget.size(); j++)
	{
		double spent = 0;

		for (int k = 0; k < myExpense.size(); k++)
		{
			if (myExpense[k].categoryID == myBudget[j].categoryID)
			{
				spent += myExpense[k].amount;
			}
		}

		double spentLeft = myBudget[j].spendingLimit - spent;
		double budgetUsed = 0;
		
		if (myBudget[j].spendingLimit > 0)
		{
			budgetUsed = spent / myBudget[j].spendingLimit * 100;
		}

		cout << left << setw(6) << myBudget[j].categoryID
			<< setw(18) << myBudget[j].name
			<< "$" << setw(11) << myBudget[j].spendingLimit
			<< "$" << setw(11) << spent
			<< "$" << setw(11) << spentLeft
			<< budgetUsed << "%" << endl;

	}

	double totalBudgetUsed = 0;

	if (totalBudget > 0)
	{
		totalBudgetUsed = userMoneySpent / totalBudget * 100;
	}

	cout << "------------------------------------------------------------------------" << endl;
	cout << left << setw(24) << "Total" << "$" << setw(11) << totalBudget << "$" << setw(11) << userMoneySpent
		<< "$" << setw(11) << remainingBudget << totalBudgetUsed << "%" << endl;
	cout << "========================================================================" << endl;
	cout << "0. Back to Account Summary" << endl;
	cout << "------------------------------------------------------------------------" << endl;
	cout << "User: ";
	cin >> userResponse;

	while (cin.fail() || userResponse != 0 || userResponse != static_cast<int>(userResponse))
	{
		cout << endl;
		cout << "================" << endl;
		cout << "Invalid Input" << endl;
		cin.clear();
		cin.ignore(1000, '\n');

		cout << "Please Try again" << endl;
		cout << "================" << endl << endl;
		cout << "User: ";
		cin >> userResponse;
	}

	return userResponse;
}

void saveData(vector<Budget>& myBudget)
{
	ofstream outFile("budget_data.txt");
	
	for (int j = 0; j < myBudget.size(); j++)
	{
		outFile << myBudget[j].categoryID << endl;
		outFile << myBudget[j].name << endl;
		outFile << myBudget[j].spendingLimit << endl;
	}

	outFile.close();
}

void saveData(vector<Expense>& myExpense)
{
	ofstream outFile("expense_data.txt");

	for (int j = 0; j < myExpense.size(); j++)
	{
		outFile << myExpense[j].expenseID << endl;
		outFile << myExpense[j].categoryID << endl;
		outFile << myExpense[j].name << endl;
		outFile << myExpense[j].amount << endl;
	}

	outFile.close();
}

void loadData(vector<Budget>& myBudget)
{
	ifstream inFile("budget_data.txt");

	if (!inFile)
	{
		return;   // no file yet, so this is the first run
	}

	Budget item;

	while (inFile >> item.categoryID)
	{
		inFile.ignore(1000, '\n');     // clear the Enter after the ID
		getline(inFile, item.name);    // read the full name
		inFile >> item.spendingLimit;
		myBudget.push_back(item);
	}

	inFile.close();
}

void loadData(vector<Expense>& myExpense)
{
	ifstream inFile("expense_data.txt");

	if (!inFile)
	{
		return;
	}

	Expense item;

	while (inFile >> item.expenseID)
	{
		inFile >> item.categoryID;
		inFile.ignore(1000, '\n');     // clear the Enter after the category ID
		getline(inFile, item.name);    // read the full description
		inFile >> item.amount;
		myExpense.push_back(item);
	}

	inFile.close();
}
// Calorie intake calculator for training.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

//START
//Display "Calorie Intake Calculator for Training"
//Input name
//Input gender (M/F)
//Input weight (kg)
//Input Height (cm)
//Input age
//Input activity level (1-5)
//Input goal (lose, maintain, gain)
//IF gender is M or m THEN
	//Calculate BMR = 10 * weight + 6.25 * height - 5 * age + 5
//ELSE BMR = 10 * weight + 6.25 * height - 5 * age - 161
//ENDIF
//SET activityFactor based on activity level:
	//1: activityFactor = 1.2
	//2: activityFactor = 1.375
	//3: activityFactor = 1.55
	//4: activityFactor = 1.725
	//5: activityFactor = 1.9
//IF goal is lose THEN
//TDEE = BMR * activityFactor
//IF goal is "lose" THEN
	//CalorieIntake = TDEE - 500
//ELSE IF goal is "maintain" THEN
	//CalorieIntake = TDEE 
//ELSE IF goal is "gain" THEN
	//CalorieIntake = TDEE + 500
//ENDIF
//Display BMR, TDEE, CalorieIntake
//Ask "Save results? (Y/N)"
//IF yes THEN save all information to data.txt
//END IF
//Display "Thank you for using the Calorie Intake Calculator!"
//END


#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

// Structure to hold user data
struct User {
	string name;
		char gender;
		double weight;  // in kg
		double height;  // in cm
		int age;
		int activity;
		string goal;
};

// Calculate BMR based on gender
double calculateBMR(const User& user) {
	if (user.gender == 'M' || user.gender == 'm')
		return 10 * user.weight + 6.25 * user.height - 5 * user.age + 5;
	else
		return 10 * user.weight + 6.25 * user.height - 5 * user.age - 161;
}
// Get activity multiplier 
double getactivityFactor(int level) {
	switch (level) {
	case 1: return 1.2;
	case 2: return 1.375;
	case 3: return 1.55;
	case 4: return 1.725;
	case 5: return 1.9;
	default: return 1.0;
	}
}
//Adjust calorie based on fitness goal
double adjustCaloriesForGoal(double TDEE, const string& goal) {
	if (goal == "lose")
		return TDEE - 500;
	else if (goal == "maintain")
		return TDEE;
	else if (goal == "gain")
		return TDEE + 500;
	else
		return TDEE; //maintain
}
// Save profile to file 
void saveprofile(const User& user, double BMR, double TDEE, double CalorieIntake) {
	ofstream outFile("data.txt", ios::app);
	if (outFile.is_open()) {
		outFile << "Name: " << user.name << endl;
		outFile << "Gender: " << user.gender << endl;
		outFile << "Weight (kg): " << user.weight << endl;
		outFile << "Height (cm): " << user.height << endl;
		outFile << "Age: " << user.age << endl;
		outFile << "Activity Level: " << user.activity << endl;
		outFile << "Goal: " << user.goal << endl;
		outFile << fixed << setprecision(2);
		outFile << "BMR: " << BMR << " kcal/day" << endl;
		outFile << "TDEE: " << TDEE << " kcal/day" << endl;
		outFile << "Recommended Calorie Intake: " << CalorieIntake << " kcal/day" << endl;
		outFile << "----------------------------------------" << endl;
		outFile.close();
		cout << "\nProfile saved to data.txt\n";
	}
	else
	{
		cout << "Error opening file for writing.\n";
	}
}
//Main Program
int main()
{
	User user;

	cout << "== Calorie Intake Calculator for Training ==\n";
	cout << "Enter your name: ";
	getline(cin, user.name);

	cout << "Enter gender (M/F): ";
	cin >> user.gender;
		cout << "Enter weight (kg): ";
	cin >> user.weight;
	cout << "Enter height (cm): ";
	cin >> user.height;
	cout << "Enter age: ";
	cin >> user.age;
	cout << "Enter activity level (1-5): ";
	cin >> user.activity;
	cout << "Enter goal (lose, maintain, gain): ";
	cin >> user.goal;

	double bmr = calculateBMR(user);
	double tdee = bmr * getactivityFactor(user.activity);
	double calorieIntake = adjustCaloriesForGoal(tdee, user.goal);

	cout << fixed << setprecision(2);
	cout << "\n--- Results for " << user.name << " ---\n";
	cout << "BMR: " << bmr << " kcal/day\n";
	cout << "TDEE: " << tdee << " kcal/day\n";
	cout << "Recommended Calorie Intake: " << calorieIntake << " kcal/day\n";

	char save;
	cout << "\nWould you like to save these results? (Y/N): ";
	cin >> save;

	if (save == 'Y' || save == 'y') {
		saveprofile(user, bmr, tdee, calorieIntake);
	}
	else
		cout << "Results not saved.\n";
	cout << "\nThank you for using the Calorie Intake Calculator!\n";

	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

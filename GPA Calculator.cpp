#include <iostream>
#include <string>
#include <cmath>

//DECLARE
std::string s[13] = {
	"Mathematics", "Physics", "German",
	"Programming Methods", "Electronics Circuits",
	"Engineering Mechanics", "Control Theory",
	"Sensors and Actuators", "Micro-controller & PLC",
	"Mechatronics Engineering", "Automotive Engineering",
	"Robotics Engineering", "Bachelor Thesis" };
std::string m[3] = { "MECHATRONICS","AUTOMOTIVE","ROBOTICS" };
float mid[9] = { 0.4, 0.4, 0.4, 0.0, 0.0, 0.2, 0.2, 0.0, 0.0 };
float fin[9] = { 0.4, 0.4, 0.4, 0.8, 0.8, 0.6, 0.6, 0.6, 0.6 };
float assi[9] = { 0.2, 0.2, 0.2, 0.0, 0.0, 0.2, 0.2, 0.2, 0.2 };
float pro[9] = { 0.0, 0.0, 0.0, 0.2, 0.2, 0.0, 0.0, 0.2, 0.2 };
float ms[11];
float V[10] = { 59,58,57,56,	55,54,53,52,51,50 };
float G[10] = { 34,35,35,36,	37,37,38,	38,39,40 };
float vn = 0, gm = 0;
std::string rank, name, intake, id;
bool pass;
int choice;

//READSCORE
float readscore(std::string& subject, const std::string& component) {
	float x;
	while (true) {
		std::cout << subject << " " << component << " ";
		std::cin >> x;
		if (x >= 0 and x <= 100) return x;
		std::cout << "-- Error, input again\n";
	}
}

//GAP
void gap(std::string& subject, const int& d) {
	std::cout << " " << subject;
	for (int i = 0; i < 26 - subject.length(); i++)
		std::cout << ".";
	std::cout << ms[d] / 10 << "\n";
}

int main() {

	//INPUT INFORMATION
	std::cout << "ENTER YOUR NAME: ";
	std::getline(std::cin, name);
	std::cout << "ENTER YOUR STUDENT ID: ";
	std::cin >> id;
	std::cout << "ENTER INTAKE: ";
	std::cin >> intake;
	std::cout << "\n";

	//INPUT SCORE SEM I-IV
	for (int i = 0; i != 9; i++) {
		pass = false;
		while (pass != true) {
			ms[i] = 0;
			if (mid[i] != 0)
				ms[i] += readscore(s[i], "[MIDTERM]") * mid[i];
			if (fin[i] != 0)
				ms[i] += readscore(s[i], "[FINAL]") * fin[i];
			if (assi[i] != 0)
				ms[i] += readscore(s[i], "[ASSIGNMENT]") * assi[i];
			if (pro[i] != 0)
				ms[i] += readscore(s[i], "[PROJECT]") * pro[i];
			if (ms[i] < 50)
				std::cout << "--Retake " << s[i] << " exam and input again!\n";
			else {
				pass = true;
				ms[i] = std::round(ms[i]);
				vn = vn + ms[i];
			}
			std::cout << "\n";
		}
	}

	//CHOOSE MAJOR
	if (vn / 9 > 80) {
		std::cout
			<< "ENTER THE MAJOR OF YOUR CHOICE : \n"
			<< "1: Mechatronics   2: Automotive   3: Robotics\n";
		std::cin >> choice;
		while (choice < 1 or choice > 3) {
			std::cout << "-- Error, input again!\n";
			std::cin >> choice;
		}
	}
	else {
		choice = 1;
		std::cout << "\nYOU ARE ASSIGNED TO MECHATRONICS MAJOR\n";
	}

	//INPUT SCORE SEM V-VIII
	pass = false;
	while (pass != true) {
		ms[9] = std::round(readscore(s[choice + 8], "[PROJECT]"));
		if (ms[9] < 50)
			std::cout << "--Retake " << s[choice + 8] << " exam and input again!\n";
		else pass = true;
	}

	pass = false;
	while (pass != true) {
		ms[10] = std::round(readscore(s[12], "[PROJECT]"));
		if (ms[10] < 50)
			std::cout << "--Retake " << s[12] << " exam and input again!\n";
		else pass = true;
	}

	//CALCULATE GPA (100-POINT SCALE)
	vn = std::round((vn + ms[9] * 2 + ms[10] * 3) / 14);

	//RANKING
	if (vn < 60) rank = "FAIR";
	else if (vn < 70) rank = "FAIRLY GOOD";
	else if (vn < 80) rank = "GOOD";
	else if (vn < 90) rank = "VERY GOOD";
	else rank = "EXCELLENT";

	//CONVERT TO GERMAN GRADE
	for (int i = 0; i < 10; i++)
		if (vn - V[i] == 0) {
			gm = G[i] / 10;
			break;
		}
		else if (std::fmod(vn - V[i], 10) == 0) {
			gm = (G[i] - 0.6 * (vn - V[i])) / 10;
			break;
		}

	//PRINT
	std::cout
		<< "\n==========================================================\n\n"
		<< "                        TRANSCRIPT\n\n"
		<< " NAME: " << name << "	\n"
		<< " STUDENT ID: " << id << "\n"
		<< " INTAKE: " << intake << "\n\n"
		<< " PROGRAM: MECHATRONICS" << "\n"
		<< " MAJOR: " << m[choice - 1] << " (Honour degree)\n"
		<< " VIETNAM GPA: " << vn / 10 << "\n"
		<< " GERMANY GPA: " << gm << "\n"
		<< " RANKING: " << rank << "\n\n"
		<< " SUBJECT                  SCORE\n";

	for (int i = 0; i < 11; i++)
		if (i < 9) gap(s[i], i);
		else if (i == 9) gap(s[choice + 8], i);
		else gap(s[12], i);
}

// dsaProject2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <string>
#include <vector>
#include <algorithm>

#include "CSVparser.hpp"

using namespace std;

class Course {
	//class fields
	public:
		string id;
		string name;
		vector<string> prereqs;

	//constructor for regular entry
	Course(string cId, string n, vector<string> pr) {
		id = cId;
		name = n;
		prereqs = pr;
	}
	//print method
	void printCourse() {
		string prString = "Prerequisites: ";

		cout << "Course Info" << endl;
		cout << "Course Number: " << id << endl;
		cout << "Course Name: " << name << endl;

		if (prereqs.size() == 0) {//if no prereqs
			prString = "This course has no prerequisites.";
		}
		else {//else has prereqs
			for (int i = 0; i < prereqs.size(); i++) {
				if (i == 0) {//if first prereq
					prString.append(prereqs.at(i));
				}
				else {
					prString.append(", ");
					prString.append(prereqs.at(i));
				}
			}
		}
		cout << prString;
	}
};

//function to load courses and check file for errors
vector<Course> loadCourses() {
	//vectors for data storage
	vector<Course> courses;
	vector<vector<string>> prereqList;
	vector<string> courseList;
	vector<string> courseNames;

	string filepath;

	cout << "Enter file path.";
	cin >> filepath;

	csv::Parser file = csv::Parser(filepath);

	try {
		// loop to read rows of a CSV file
		for (unsigned int i = 0; i < file.rowCount(); i++) {
			if (file[i].size() < 2) {
				cout << "File Error";
				return courses;
			}
			courseList.push_back(file[i][0]);
			courseNames.push_back(file[i][1]);
			vector<string> temp;
			for (unsigned int j = 2; j < file[i].size(); i++) {//loop to iterate through line prereqs
				temp.push_back(file[i][j]);
			}
			prereqList.push_back(temp);
		}
	}
	catch (csv::Error& e) {
		std::cerr << e.what() << std::endl;
	}

	for (int i = 0; i < prereqList.size(); i++) {// for vector inside prereqs
		for (int j = 0; j < prereqList[i].size(); j++) {//for element in that vector
			if (!(find(courseList.begin(), courseList.end(), prereqList[i][j]) != courseList.end())) {//if element not found in courselist
				cout << "File Error";
				return courses;
			}
		}
	}

	for (int i = 0; i < courseList.size(); i++) {//for each line create course obj and push back
		Course course = Course(courseList[i], courseNames[i], prereqList[i]);
		courses.push_back(course);
	}
	return courses;
}

void findAndPrint(vector<Course> cv, string toSearch) {
	for (int i = 0; i < cv.size(); i++) {
		if (toSearch == cv.at(i).id) {
			cv.at(i).printCourse();
			return;
		}
	}
}

void orderCourses(vector<Course> cv) {
	sort(cv.begin(), cv.end(), cv);
}

int main() {
	//initialize variables
	int option = 0;
	vector<Course> courses;
	string toSearch;

	while (option != 9) {//while option is not exit
		cout << "Choose an option:" << endl;
		cout << "1: Load Data" << endl;
		cout << "2: Print Course List" << endl;
		cout << "3: Print specified course" << endl;
		cout << "9: Exit" << endl;
		
		cin >> option; //get user input

		switch (option) {//switch to hangle user input
		case 1: 
			courses = loadCourses();
			break;

		case 2: 
			orderCourses(courses);
			for (int i = 0; i < courses.size(); i++) {
				courses.at(i).printCourse();
			}
			break;

		case 3:
			cout << "Enter course number to search for." << endl;
			cin >> toSearch;
			findAndPrint(courses, toSearch);
			break;

		case 9: 
			break;
		}
	}
	return 0;
}
#include <Python.h>
#include <iostream>
#include <Windows.h>
#include <cmath>
#include <string>
#include <fstream>
#include <iomanip>
#undef max

using namespace std;

/*
Description:
	To call this function, simply pass the function name in Python that you wish to call.
Example:
	callProcedure("printsomething");
Output:
	Python will print on the screen: Hello from python!
Return:
	None
*/
void CallProcedure(string pName)
{
	char* procname = new char[pName.length() + 1];
	std::strcpy(procname, pName.c_str());

	Py_Initialize();
	PyObject* my_module = PyImport_ImportModule("pyCode");
	PyErr_Print();
	PyObject* my_function = PyObject_GetAttrString(my_module, procname);
	PyObject* my_result = PyObject_CallObject(my_function, NULL);
	Py_Finalize();

	delete[] procname;
}

/*
Description:
	To call this function, pass the name of the Python functino you wish to call and the string parameter you want to send
Example:
	int x = callIntFunc("PrintMe","Test");
Output:
	Python will print on the screen:
		You sent me: Test
Return:
	100 is returned to the C++
*/
int callIntFunc(string proc, string param)
{
	char* procname = new char[proc.length() + 1];
	std::strcpy(procname, proc.c_str());

	char* paramval = new char[param.length() + 1];
	std::strcpy(paramval, param.c_str());


	PyObject* pName, * pModule, * pDict, * pFunc, * pValue = nullptr, * presult = nullptr;
	// Initialize the Python Interpreter
	Py_Initialize();
	// Build the name object
	pName = PyUnicode_FromString((char*)"pyCode");
	// Load the module object
	pModule = PyImport_Import(pName);
	// pDict is a borrowed reference 
	pDict = PyModule_GetDict(pModule);
	// pFunc is also a borrowed reference 
	pFunc = PyDict_GetItemString(pDict, procname);
	if (PyCallable_Check(pFunc))
	{
		pValue = Py_BuildValue("(z)", paramval);
		PyErr_Print();
		presult = PyObject_CallObject(pFunc, pValue);
		PyErr_Print();
	}
	else
	{
		PyErr_Print();
	}
	//printf("Result is %d\n", _PyLong_AsInt(presult));
	Py_DECREF(pValue);
	// Clean up
	Py_DECREF(pModule);
	Py_DECREF(pName);
	// Finish the Python Interpreter
	Py_Finalize();

	// clean 
	delete[] procname;
	delete[] paramval;


	return _PyLong_AsInt(presult);
}

/*
Description:
	To call this function, pass the name of the Python functino you wish to call and the string parameter you want to send
Example:
	int x = callIntFunc("doublevalue",5);
Return:
	25 is returned to the C++
*/
int callIntFunc(string proc, int param)
{
	char* procname = new char[proc.length() + 1];
	std::strcpy(procname, proc.c_str());

	PyObject* pName, * pModule, * pDict, * pFunc, * pValue = nullptr, * presult = nullptr;
	// Initialize the Python Interpreter
	Py_Initialize();
	// Build the name object
	pName = PyUnicode_FromString((char*)"pyCode");
	// Load the module object
	pModule = PyImport_Import(pName);
	// pDict is a borrowed reference 
	pDict = PyModule_GetDict(pModule);
	// pFunc is also a borrowed reference 
	pFunc = PyDict_GetItemString(pDict, procname);
	if (PyCallable_Check(pFunc))
	{
		pValue = Py_BuildValue("(i)", param);
		PyErr_Print();
		presult = PyObject_CallObject(pFunc, pValue);
		PyErr_Print();
	}
	else
	{
		PyErr_Print();
	}
	//printf("Result is %d\n", _PyLong_AsInt(presult));
	Py_DECREF(pValue);
	// Clean up
	Py_DECREF(pModule);
	Py_DECREF(pName);
	// Finish the Python Interpreter
	Py_Finalize();

	// clean 
	delete[] procname;

	return _PyLong_AsInt(presult);
}

//function called to get input and then run the proper python function if user chooses 2 in menu
void choice2Helper() {
	//vars
	string userInput;

	//get user input
	cout << "Enter item to find: ";
	cin >> userInput;

	//assign numOccur with python return
	int numOccur = callIntFunc("numOfEl", userInput);

	//print number of occurances of specified item
	cout << userInput << " was purchased " << numOccur << " time(s).";
}

int displayHistogram() {
	//create necessary file with python
	CallProcedure("writeFreqFile");
	//vars
	ifstream freqData;
	string tempStr;
	int tempInt = 0;

	//open file created by python and check for error
	freqData.open("frequency.dat");
	if (!freqData.is_open()) {
		cout << "Error: Failed to open file" << endl;
		return -1;
	}

	//while loop to iterate through the file and print histogram
	while (freqData >> tempStr) {
		freqData >> tempInt;

		cout << left << setw(15);
		cout << tempStr << " ";
		cout << right;
		//for loop to print astrix for histogram
		for (int i = 0; i < tempInt; i++) {
			cout << "*";
		}
		cout << endl;
	}
	
}

int myMenu()
{
	//vars
	int displayMenu = -1;


	//while loop to display menu
	while (displayMenu == -1) {
		//display menu
		cout << "\nPlease select an option by entering the associate number:" << endl;
		cout << "1: List items purchased with quantity purchased" << endl;
		cout << "2: Calculate the number of different items that were purchased" << endl;
		cout << "3: Display a text-based histogram of items purchased" << endl;
		cout << "4: Exit program" << endl;

		//gets user choice
		cin >> displayMenu;
		//check to ensure user entered int to avoid program breaking
		//finally found the answer to my problem from the first project
		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			displayMenu = -1;
		}

		//switch statement to act on user input
		//exits function via return statement at end of each case
		switch (displayMenu) {
		case 1:
			//case 1 List items purchased with qty
			CallProcedure("printQtyList");
			return 1;
		case 2:
			//case 2 display num of specified item
			choice2Helper();
			return 2;
		case 3:
			//case 3 display histogram
			displayHistogram();
			return 3;
		case 4:
			//case 4 exit
			return 4;
		default:
			//default for if entry is not acceptable
			cout << "Selection out of bounds, please retry." << endl;
			displayMenu = -1;
			break;
		}
	}
	return 0;
}


void main()
{
	CallProcedure("printsomething");
	cout << callIntFunc("PrintMe", "House") << endl;
	cout << callIntFunc("SquareValue", 2);
	myMenu();
}

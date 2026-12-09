#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void waterreadings() {
	string date;
    int limit; 
	cout<<"\n***************************************"<<endl;
	cout<<"      ***** Adding readings *****        "<<endl;
	cout<<"***************************************\n"<<endl;
	// validate readings limit (1-10)
	// * validate readings limit (1-10) *
	do { 
		cout<<"Enter Readings Limit from (1 - 10): ";
	    cin>>limit;
	    if (limit < 1 || limit > 10)
	    cout<<"\n* Limit is out of range please enter limit in range *\n"<<endl;
	} while (limit <= 0 || limit > 10);
	// Get date from user and check format 
	do {
	cout<<"\nEnter Date * DD//MM//YYYY * : ";
    cin>>date;
    if (date.length() != 10 || (date[2] != '/' && date[2] != '-') || (date[5] != '/' && date[5] != '-'))
    cout<<"\n* Invalid Date Format Please Try Again *"<<endl;
} while (date.length() != 10 || (date[2] != '/' && date[2] != '-') || (date[5] != '/' && date[5] != '-'));
	cout<<"\nEnter Water Readings * in liters * :\n"<<endl;
	// Store readings in array
    double reading[10], lastreading, read;
    ifstream fil("D:\\Aquagard Project\\Only Readings.txt");
    if (fil.is_open() && fil >> read) {
    	lastreading = read;
    	while (fil >> read) {
    		lastreading = read;
		}
		for (int i = 0; i < limit; i++) {
			do {
				cout<<"Reading "<<i + 1<<": ";
		        cin>>reading[i];
		        if (reading[i] < lastreading)
		        cout<<"\n* Invalid! Please Enter greater or equal reading because your previous reading is "<<lastreading<<" *\n"<<endl;
		        else
		        lastreading = reading[i];
			} while (reading[i] < lastreading);
		}
	}
	else {
		int temp = 0;
		for (int i = 0; i < limit; i++) {
			do {
				cout<<"Reading "<<i + 1<<": ";
		        cin>>reading[i];
		        if (reading[i] < temp)
		        cout<<"\n* Invalid! Please Enter greater reading than previous because water reading increases not dreaseses *\n"<<endl;
		        else
		        temp = reading[i];
			} while (reading[i] < temp);
		}
	}
    // create and open file
	ofstream file("D:\\Aquagard Project\\Readings.txt", ios::app);
	// check file is open or not
	if (!file) {
		cout<<"File does not open"<<endl;
		return;
	}
	// save readings in file
	file<<"Date: "<<date<<endl;
	file<<"Number of  Readings: "<<limit<<endl;
	for (int i = 0; i < limit; i++)
	file<<"Reading "<<i + 1<<": "<<reading[i]<<endl;
	file<<"* ---------------- *"<<endl;
	file.close();
	cout<<"\n* Readings Saved Successfully *\n"<<endl;
	ofstream file2("D:\\Aquagard Project\\Only Readings.txt", ios::app);
	for (int i = 0; i < limit; i++)
	file2<<reading[i]<<endl;
	file2.close();
}
void viewreadings() {
	cout<<"\n**************************************************"<<endl;
	cout<<"      ***** Viewing Readings And Dates *****        "<<endl;
	cout<<"**************************************************\n"<<endl;
	string reading;
	// file open
	ifstream file("D:\\Aquagard Project\\Readings.txt");
	// check file falied to open or data reading falied from file
	if (!file || !getline(file, reading)) {
		cout<<"\nNo Water Readings Available"<<endl;
		cout<<"First Add Water Readings"<<endl;
	}
	// Reading data from file 
	else {
		cout<<"* Water Readings And Dates *\n"<<endl;
		cout<<reading<<endl;
		// using getline function for reading charaters with space
		while (getline(file, reading)) {
			cout<<reading<<endl;
		}
	}
	cout<<endl;
	file.close();
}
void waterconsumption() {
	cout<<"\n**************************************************"<<endl;
	cout<<"     ***** Calculating Water Consumption *****      "<<endl;
	cout<<"**************************************************\n"<<endl;
	double reading, sum = 0, firstreading, lastreading, consumption, average;
	int count = 1;
	ifstream file("D:\\Aquagard Project\\Only Readings.txt");
	if (!file || !(file>>reading)) {
		cout<<"\n* No Readings Available For Water Consumption *"<<endl
		    <<"* Please Enter Water Readings First *"<<endl;
	}
	else {
		firstreading = reading;
		while (file >> reading) {
			lastreading = reading;
			count++;
		}
		consumption = lastreading - firstreading;
		cout<<"==== Total Readings: "<<count<<" ===="<<endl;
		cout<<"==== Total Water Consumption: "<<consumption<<" Liters ===="<<endl;
		if (count > 1) {
			average = (double)consumption / (count - 1);
			cout<<"==== Average Consumption: "<<average<<" Liters/Interval ===="<<"\n"<<endl;
		}
		else
		cout<<"* Not enough readings to calculate average *"<<endl;
	}
}
int main() {
	int c;
	do {
		cout<<"**********************************************************************\n"<<endl
	    <<"                         **** AQUAGUARD ****                          \n"<<endl
	    <<"                **** WATER USAGE & LEAK ANALYZER ****                 \n"<<endl
	    <<"**********************************************************************\n"<<endl;
	    cout<<"1): * Add New Water Readings * "<<endl
	        <<"2): * View All Readings And Dates * "<<endl
	        <<"3): * Analyze Water Consumption * "<<endl
	        <<"4): * Detect Unusual Usage * "<<endl
	        <<"5): * View Summary Report * "<<endl
	        <<"6): * Exit * \n"<<endl;
	        cout<<"Enter choice: ";
	        cin>>c;
	        if (c == 1)
	        waterreadings();
	        else if (c == 2)
	        viewreadings();
	        else if (c == 3)
	        waterconsumption();
	    } while (c != 4);
	    return 0;
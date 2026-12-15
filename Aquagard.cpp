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
	ofstream file("D:\\Aquagard Project\\Readings and Dates.txt", ios::app);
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
	ifstream file("D:\\Aquagard Project\\Readings and Dates.txt");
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
		if (count == 1) {
		cout<<"* Sorry! at least two readings are required for water consmption but there is only one reading *\n"<<endl;
		return;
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
int cont;
void detectUnusualUsage() {
	int waterlimit, read, read1, read2, consumption, count = 0;
	cont = 0;
	cout<<"\n**************************************************"<<endl;
	cout<<"    ***** Detecting Unusual Water Usage *****        "<<endl;
	cout<<"**************************************************\n"<<endl;
	do {
	cout<<"Enter Your Daily Water Usage limit: ";
	cin>>waterlimit;
	if (waterlimit <= 0)
	cout<<"* Invalid! Water Limit *"<<endl;
} while (waterlimit <= 0);
	ifstream file("D:\\Aquagard Project\\Only Readings.txt");
	if (!file || !(file >> read)) {
	cout<<"\n* There is no Readings Available for Detecting Unusual Water Usage *"<<endl;
	cout<<"* Enter Readings First Then Dectect Unususal water Usage *\n"<<endl;
}
	else {
		read1 = read;
		while (file >> read) {
			count++;
			read2 = read;
			consumption = read2 - read1;
			read1 = read2;
			if (consumption > waterlimit) {
				cout<<"\n***********************************************************\n"<<endl
				    <<"     ****** ! AQUAGARD - WATER USAGE ALERT ! ****** Warning\n"<<endl
				    <<"***********************************************************"<<endl
				    <<"                ! Unusual Usage Detected !                 \n"<<endl
				    <<"         Your water consumption has exceeded your          "<<endl
				    <<"                 daily water usage limit                   \n"<<endl
				    <<"        Actual consumption             Daily limit         "<<endl
				    <<"               "<<consumption<<" L                        "<<waterlimit<<" L      \n"<<endl;
				    int exceede = consumption - waterlimit;
				cout<<"          You exceeded your limit by "<<exceede<<" liters     \n"<<endl;
			    cout<<"       RECOMMENDATION : Check your water usage for         "<<endl
			        <<"       possible leakage or unnecessary consumption         \n"<<endl
			        <<"       ============================================          "<<endl
			        <<"            Aquagard - Save Water - Save life                "<<endl
			        <<"       ============================================          "<<endl;
			        cont++;
			}
			else {
				cout<<"\n***********************************************************\n"<<endl
				    <<"       ****** AQUAGARD - WATER USAGE Report ****** NORMAL  \n"<<endl
				    <<"***********************************************************"<<endl
				    <<"                 * Normal Water Usage *                   \n"<<endl
				    <<"          Your water consumption is within your            "<<endl
				    <<"                 daily water usage limit                   \n"<<endl
				    <<"            * Actual consumption : "<<consumption<<" L        "<<endl
				    <<"            * Daily Usage Limit : "<<waterlimit<<" L          \n"<<endl
				    <<"          =====================================            "<<endl
				    <<"                  * Keep Saving Water *                    "<<endl
				    <<"          =====================================            "<<endl;
			}
		}
		if (count == 0)
		cout<<"\n* Sorry! At Least Two Readings are required for consumption but there is only one reading we have *\n"<<endl;
	}
}
void summaryreport() {
	int count = 0, read, temp1, temp2;
	ifstream file("D:\\Aquagard Project\\Only Readings.txt");
	if (!file || !(file >> read)) {
		cout<<"\n* No Water Records Available"<<endl;
		cout<<"          First Add Water Readings "<<endl;
		cout<<"                 Then View Your Summary Report *\n"<<endl;
		return;
	}
	else {
		count++;
		temp1 = read;
		while (file >> read) {
			temp2 = read;
			count++;
		}
		if (count == 1) {
		cout<<"\n*****************************************************\n"<<endl;
		cout<<"*               ***** AQUADARD *****                *"<<endl;
		cout<<"*      ***** WATER USAGE SUMMARY REPORT *****       *"<<endl;
		cout<<"*  ***** COMPLETE WATER CONSUMPTION OVERVIEW *****  *\n"<<endl;
		cout<<"*****************************************************\n"<<endl;
		cout<<"* Total Comsumption             Average Consumption *"<<endl;
		cout<<"*        None                           None        *"<<endl;
		cout<<"\n*           Is Unususal Water Usage Detect          *"<<endl;
		if (cont >= 1)
		cout<<"*                       * Yes *                     *"<<endl;
		else
		cout<<"*                       * No *                      *"<<endl;
		cout<<"* Details                                    Values *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"* Total Readings"<<"                               "<<count<<"    *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"* First Reading"<<"                                "<<temp1<<"   *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"* Last Reading"<<"                                 "<<temp1<<"   *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"*              Save Water - Save life               *"<<endl;
		cout<<"*****************************************************\n"<<endl;
		}
		else {
			int consumption; 
			double average;
			consumption = temp2 - temp1;
			average = (double) consumption / (count - 1);
		cout<<"\n*****************************************************\n"<<endl;
		cout<<"*               ***** AQUADARD *****                *"<<endl;
		cout<<"*      ***** WATER USAGE SUMMARY REPORT *****       *"<<endl;
		cout<<"*  ***** COMPLETE WATER CONSUMPTION OVERVIEW *****  *\n"<<endl;
		cout<<"*****************************************************\n"<<endl;
		cout<<"* Total Comsumption             Average Consumption *"<<endl;
		cout<<"*       "<<consumption<<" L                           "<<average<<" L         *"<<endl;
		cout<<"\n*           Is Unususal Water Usage Detect          *"<<endl;
		if (cont >= 1)
		cout<<"*                       * Yes *                     *"<<endl;
		else
		cout<<"*                       * No *                      *"<<endl;
		cout<<"* Details                                    Values *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"* Total Readings"<<"                               "<<count<<"    *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"* First Reading"<<"                                "<<temp1<<"   *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"* Last Reading"<<"                                 "<<temp2<<"   *"<<endl;
		cout<<"*---------------------------------------------------*"<<endl;
		cout<<"*              Save Water - Save life               *"<<endl;
		cout<<"*****************************************************\n"<<endl;
	}
}
}
void deleterecords() {
	cout<<"\n****************************************"<<endl;
	cout<<"       ***** Deleting Records *****       "<<endl;
	cout<<"****************************************\n"<<endl;
	int choice;
	string read;
	do {
		cout<<"* Are you sure you want to delete all records? *\n"<<endl;
		cout<<"1): * Yes, Delete records *"<<endl;
		cout<<"2): * No, Go Back *\n"<<endl;
	cout<<"Enter choice: ";
	cin>>choice;
if (choice == 1) {
	ifstream file("D:\\Aquagard Project\\Only Readings.txt");
	if (!file || !getline(file,read)) 
	cout<<"\n* ===== No records are available for deleting ===== *\n"<<endl;
	else {
		file.close();
		ofstream file("D:\\Aquagard Project\\Only Readings.txt", ios::trunc);
		file.close();
		ofstream fil("D:\\Aquagard Project\\Readings and Dates.txt", ios::trunc);
		fil.close();
		cout<<"\n* ===== Records Deleted Successfully ===== *\n"<<endl;
	}
}
else if (choice == 2)
cout<<"\n* ===== Deletion Process Cancelled! ===== *\n"<<endl;
else
cout<<"\n* ===== Invalid! Choice Please Try Again ===== *\n"<<endl;
} while (choice < 1 || choice > 2);
}
int choice2;
void exit() {
	cout<<"\n*******************************"<<endl;
	cout<<"      ***** Exiting *****        "<<endl;
	cout<<"*******************************\n"<<endl;
	cout<<"* Are you sure you want to exit *\n"<<endl;
	cout<<"1): * Yes, Exit *"<<endl;
	cout<<"2): * No, Go Back *\n"<<endl;
	do {
		cout<<"Enter Choice: ";
		cin>>choice2;
	} while (choice2 < 1 || choice2 > 2);
	if (choice2 == 1)
	cout<<"\n* Exiting....... *"<<endl;
	else
	cout<<"\n* ===== Exit Decision Cancelled ===== *\n"<<endl;
}
int main() {
	int choice;
	do {
	cout<<"**********************************************************************\n"<<endl
	    <<"                         **** AQUAGUARD ****                          \n"<<endl
	    <<"                **** WATER USAGE & LEAK ANALYZER ****                 \n"<<endl
	    <<"**********************************************************************\n"<<endl;
	    cout<<"1): * Add New Water Readings * "<<endl
	        <<"2): * View All Readings And Dates * "<<endl
	        <<"3): * Analyze Water Consumption * "<<endl
	        <<"4): * Detect Unusual water Usage * "<<endl
	        <<"5): * View Summary Report * "<<endl
	        <<"6): * Delete All Records *"<<endl
	        <<"7): * Exit * \n"<<endl;
	        cout<<"Enter choice: ";
	        cin>>choice;
	        if (choice == 1)
	        waterreadings();
	        else if (choice == 2)
	        viewreadings();
	        else if (choice == 3)
	        waterconsumption();
	        else if (choice == 4)
	        detectUnusualUsage();
	        else if (choice == 5)
	        summaryreport();
	        else if (choice == 6)
	        deleterecords();
	        else if (choice == 7)
	        exit();
	        else
	        cout<<"\n* ===== Invalid! Choice Please Try Again ===== *\n"<<endl;
	    } while (choice != 7 || choice2 != 1);
	    cin.ignore();
	    cin.get();
	    return 0;
	}
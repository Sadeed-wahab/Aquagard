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
}
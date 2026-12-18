#include<iostream>
#include "clsDate.h"

using namespace std;

int main() {

	clsDate Date1;
	Date1.Print();
	clsDate Date2("31/1/2026");
	Date2.Print();
	clsDate Date3(20, 12, 2026);
	Date3.Print();
	clsDate Date4(250, 2026);
	Date4.Print();

	Date1.IncreaseDateByOneMonth();

	Date1.Print();

	Date3.PrintYearCalender();
	cout << Date2.IsValidDate() << endl;

	system("pause>0");
	return 0;
}
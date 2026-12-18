#pragma once
#pragma warning(disable:4996)

#include<iostream>
#include<string>
#include "clsString.h"

using namespace std;

class clsDate
{

private:
	short _Day = 0;
	short _Month = 0;
	short _Year = 0;

public:

	clsDate() {

		time_t t = time(0);
		tm* now = localtime(&t);
		_Year = now->tm_year + 1900;
		_Month = now->tm_mon + 1;
		_Day = now->tm_mday;

	}

	clsDate(string StringDate) {

		vector<string>vDate = clsString::Split(StringDate, "/");
		bool IsValid = false;

		if (vDate.size() != 3) {
			cout << "There is wrong";
			return;
		}

		try {

			_Day = stoi(vDate[0]);
			_Month = stoi(vDate[1]);
			_Year = stoi(vDate[2]);

			if (IsValidDate()) {
				IsValid = true;
			}

		}
		catch (...) {

			IsValid = false;

		}

	}

	clsDate(short Day, short Month, short Year) {

		_Day = Day;
		_Month = Month;
		_Year = Year;

	}

	clsDate(short NumberOfDays, short Year) {

		*this = GetDateFromDaysOrderinYear(NumberOfDays, Year);

	}

	void SetDay(short Day) {
		_Day = Day;
	}

	short GetDay() {
		return _Day;
	}

	__declspec(property(get = GetDay, put = SetDay))short Day;

	void SetMonth(short Month) {
		_Month = Month;
	}

	short GetMonth() {
		return _Month;
	}

	__declspec(property(get = GetMonth, put = SetMonth))short Month;

	void SetYear(short Year) {
		_Year = Year;
	}

	short GetYear() {
		return _Year;
	}

	__declspec(property(get = GetYear, put = SetYear))short Year;

	bool IsLeapYear(short year)
	{
		return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
	}

	static bool IsLeapYear(short year)
	{
		return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
	}

	short NumberOfDaysInAMonth(short Month, short Year) {

		if (Month < 1 || Month>12) {
			return 0;
		}

		short MonthsDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (Month == 2 && IsLeapYear(Year)) ? 29 : MonthsDays[Month - 1];

	}

	static 	short NumberOfDaysInAMonth(short Month, short Year) {

		return NumberOfDaysInAMonth(Month, Year);

	}

	short TotalDaysFromTheBeginningOfTheYear(short Year, short Month, short Day) {

		short TotalDays = 0;

		for (short i = 1; i <= Month - 1; i++) {

			TotalDays += NumberOfDaysInAMonth(Month, Year);

		}

		TotalDays += Day;

		return TotalDays;
	}

	static 	short TotalDaysFromTheBeginningOfTheYear(short Year, short Month, short Day) {

		return TotalDaysFromTheBeginningOfTheYear(Year, Month, Day);

	}

	clsDate GetDateFromDaysOrderinYear(short Days, short Year) {

		clsDate Date;
		short RemainingDays = Days;
		short MonthDays = 0;

		Date._Year = Year;
		Date._Month = 1;

		while (true) {

			MonthDays = NumberOfDaysInAMonth(Date._Month, Year);

			if (RemainingDays > MonthDays) {

				RemainingDays -= MonthDays;
				Date._Month++;

			}
			else {

				Date._Day = RemainingDays;
				break;

			}

		}

		return Date;
	}

	static clsDate GetSystemDate() {

		time_t t = time(0);
		tm* now = localtime(&t);
		short Day, Month, Year = 0;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;

		return clsDate(Day, Month, Year);
	}

	static bool IsValidDate(clsDate Date) {

		return (Date._Month >= 1 && Date._Month <= 12) &&
			(Date._Day >= 1 && Date._Day <= NumberOfDaysInAMonth(Date._Month, Date._Year));

	}

	bool IsValidDate() {
		return IsValidDate(*this);
	}

	static void Print(clsDate Date) {

		cout << DateToString(Date) << endl;

	}

	void Print() {

		Print(*this);

	}

	string DateToString() {

		return to_string(_Day) + "/" + to_string(_Month) + "/" + to_string(_Year);

	}

	static string DateToString(clsDate Date) {

		return to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year);

	}

	static short NumberOfDaysInAYear(short Year)
	{
		return IsLeapYear(Year) ? 365 : 364;
	}

	short NumberOfDaysInAYear() {

		return NumberOfDaysInAYear(_Year);
	}

	static short NumberOfHoursInAYear(short Year)
	{
		return NumberOfDaysInAYear(Year) * 24;
	}

	short NumberOfHoursInAYear()
	{
		return NumberOfHoursInAYear(_Year);
	}

	static int NumberOfMinutesInAYear(short Year)
	{
		return NumberOfHoursInAYear(Year) * 60;
	}

	int NumberOfMinutesInAYear()
	{
		return NumberOfMinutesInAYear(_Year);
	}

	static int NumberOfSecondsInAYear(short Year)
	{
		return NumberOfMinutesInAYear(Year) * 60;
	}

	int NumberOfSecondsInAYear()
	{
		return NumberOfSecondsInAYear();
	}

	static short GetDayNameIndex(short Year, short Month, short Day) {

		short a = (14 - Month) / 12;
		short y = Year - a;
		short m = Month + 12 * a - 2;

		return	 (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}

	static string GetMonthName(short MonthIndex) {

		string MonthsNames[12] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
		return MonthsNames[MonthIndex - 1];
	}

	static void PrintMonthClaender(short Year, short Month) {

		short Current = GetDayNameIndex(Year, Month, 1);
		short MaxDay = NumberOfDaysInAMonth(Year, Month);

		printf("\n\n---------------%s-----------------\n\n"
			, GetMonthName(Month).c_str());

		printf("Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		short i;
		for (i = 0; i < Current; i++)
			printf("     ");

		for (short Day = 1; Day <= MaxDay; Day++) {

			printf("%3d  ", Day);

			if (++i == 7) {
				cout << "\n";
				i = 0;
			}

		}
		cout << "\n-----------------------------------";

	}

	void PrintMonthClaender() {
		PrintMonthClaender(_Year, _Month);
	}

	static void PrintYearCalender(short Year) {

		printf("\n\n---------------------------------\n\n");
		printf("\tClaender - %d", Year);
		printf("\n\n---------------------------------\n");

		for (short Month = 1; Month <= 12; Month++) {

			PrintMonthClaender(Year, Month);

		}

	}

	void PrintYearCalender() {
		PrintYearCalender(_Year);
	}

	static bool IsLastDayInMonth(clsDate Date) {

		return (Date._Day == NumberOfDaysInAMonth(Date._Month, Date._Year));

	}

	bool IsLastDayInMonth() {
		return IsLastDayInMonth(*this);
	}

	static string DateToString(clsDate Date) {
		return to_string(Date._Day) + "/" + to_string(Date._Month)+"/"+to_string(Date._Year);
	}

	string DateToString() {
		return DateToString(*this);
	}

	static bool IsLastMonthInYear(short Month) {

		return (Month == 12);

	}

	static clsDate IncreaseDateByOneDay(clsDate& Date) {

		if (IsLastDayInMonth(Date)) {

			if (IsLastMonthInYear(Date._Month)) {

				Date._Month = 1;
				Date._Day = 1;
				Date._Year++;

			}
			else {
				Date._Month++;
				Date._Day = 1;
			}

		}
		else {

			Date._Day++;

		}
		return Date;
	}

	clsDate IncreaseDateByOneDay() {
		return IncreaseDateByOneDay(*this);
	}

	static clsDate IncreaseDateByOneWeek(clsDate& Date)
	{
		for (int i = 1; i <= 7; i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}

	void IncreaseDateByOneWeek() {

		IncreaseDateByOneWeek(*this);
	}

	clsDate IncreaseDateByXWeeks(short Weeks, clsDate& Date)
	{
		for (short i = 1; i <= Weeks; i++)
		{
			Date = IncreaseDateByOneWeek(Date);
		}
		return Date;
	}

	void IncreaseDateByXWeeks(short Weeks)
	{
		IncreaseDateByXWeeks(Weeks, *this);
	}

	clsDate IncreaseDateByOneMonth(clsDate& Date)
	{
		if (Date.Month == 12)
		{
			Date.Month = 1;
			Date.Year++;
		}
		else
		{
			Date.Month++;
		}

		short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(Date.Month, Date.Year);

		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}

	void IncreaseDateByOneMonth()
	{
		IncreaseDateByOneMonth(*this);
	}

	clsDate IncreaseDateByXDays(short Days, clsDate& Date)
	{
		for (short i = 1; i <= Days; i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}

	void IncreaseDateByXDays(short Days)
	{
		IncreaseDateByXDays(Days, *this);
	}

	clsDate IncreaseDateByXMonths(short Months, clsDate& Date)
	{
		for (short i = 1; i <= Months; i++)
		{
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}

	void IncreaseDateByXMonths(short Months)
	{
		IncreaseDateByXMonths(Months, *this);
	}

	static clsDate IncreaseDateByOneYear(clsDate& Date)
	{
		Date.Year++;
		return Date;
	}

	void IncreaseDateByOneYear()
	{
		IncreaseDateByOneYear(*this);
	}

	clsDate IncreaseDateByXYears(short Years, clsDate& Date)
	{
		Date.Year += Years;
		return Date;
	}

	void IncreaseDateByXYears(short Years)
	{
		IncreaseDateByXYears(Years);
	}

	clsDate IncreaseDateByOneDecade(clsDate& Date)
	{
		Date.Year += 10;
		return Date;
	}

	void IncreaseDateByOneDecade()
	{
		IncreaseDateByOneDecade(*this);
	}

	clsDate IncreaseDateByXDecades(short Decade, clsDate& Date)
	{
		Date.Year += Decade * 10;
		return Date;
	}

	void IncreaseDateByXDecades(short Decade)
	{
		IncreaseDateByXDecades(Decade, *this);
	}

	clsDate IncreaseDateByOneCentury(clsDate& Date)
	{
		Date.Year += 100;
		return Date;
	}

	void IncreaseDateByOneCentury()
	{
		IncreaseDateByOneCentury(*this);
	}

	clsDate IncreaseDateByOneMillennium(clsDate& Date)
	{
		Date.Year += 1000;
		return Date;
	}

	clsDate IncreaseDateByOneMillennium()
	{
		IncreaseDateByOneMillennium(*this);
	}

	static clsDate DecreaseDateByOneDay(clsDate Date)
	{
		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{
				Date.Month = 12;
				Date.Day = 31;
				Date.Year--;
			}
			else
			{
				Date.Month--;
				Date.Day = NumberOfDaysInAMonth(Date.Month,
					Date.Year);
			}
		}
		else
		{
			Date.Day--;
		}
		return Date;
	}

	void DecreaseDateByOneDay()
	{
		DecreaseDateByOneDay(*this);
	}

	static clsDate DecreaseDateByOneWeek(clsDate& Date)
	{
		for (int i = 1; i <= 7; i++)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}

	void DecreaseDateByOneWeek()
	{
		DecreaseDateByOneWeek(*this);
	}

	static bool IsFirstDateLessThanSecondDate(clsDate Date1, clsDate Date2) {

		return (Date1._Year < Date2._Year) ? true : ((Date1._Year == Date2._Year) ? (Date1._Month < Date2._Month ? true : (Date1._Month == Date2._Month ? Date1._Day < Date2._Day : false)) : false);
	}

	bool IsFirstDateLessThanSecondDate(clsDate Date2) {
		return IsFirstDateLessThanSecondDate(*this, Date2);
	}

	static int GetDifferenceInDays(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
	{
		int Date2Sum = 0;

		for (short i = Date1._Year; i < Date2._Year; i++) {
			Date2Sum += TotalDaysFromTheBeginningOfTheYear(i, 12, 31);
		}

		Date2Sum += TotalDaysFromTheBeginningOfTheYear(Date2._Year, Date2._Month, Date2._Day);

		int Diff = Date2Sum - TotalDaysFromTheBeginningOfTheYear(Date1._Year, Date1._Month, Date1._Day);

		return IncludeEndDay ? ++Diff : Diff;
	}

	int GetDifferenceInDays(clsDate Date2, bool IncludeEndDay = false)
	{

		return GetDifferenceInDays(*this, Date2);

	}

};
#pragma once

#include<iostream>
#include<string>
#include<vector>
using namespace std;


class clsString
{

private:
	string _value;

public:

	clsString() {
		_value = "";
	}

	clsString(const string& value) {
		_value = value;
	}

	void SetValue(const string& value) {
		_value = value;
	}

	string GetValue() {
		return _value;
	}

	__declspec(property(get = GetValue, put = SetValue)) string Value;

	static int Length(string S1) {
		return S1.length();
	}

	int Length() {
		return _value.length();
	}

	static int CountWords(string S1) {

		string Delim = "";
		string Sword = "";
		int Counter = 0;
		short pos = 0;

		while ((pos = S1.find(Delim)) != std::string::npos) {

			Sword = S1.substr(0, pos);

			if (Sword != "") {
				++Counter;
			}

			S1.erase(0, pos + Delim.length());
		}

		if (S1 != "") {
			++Counter;
		}

		return Counter;
	}

	int CountWords() {

		return CountWords(_value);

	}

	static string PrintFirstLetterOfEachWord(string& Statement) {

		cout << "\nFirst Letter Of Each Word : \n";

		bool IsFirstLetter = true;

		for (int i = 0;i < Statement.length();i++) {

			if (Statement[i] != ' ' && IsFirstLetter) {
				cout << Statement[i] << endl;
			}
			IsFirstLetter = (Statement[i] == ' ');
		}
		return Statement;
	}

	void PrintFirstLetterOfEachWord() {

		PrintFirstLetterOfEachWord();

	}

	static string UpperFirstLetterOfEachWord(string Statement) {

		cout << "\nUpper First Letter Of Each Word : \n";

		bool IsFirstLetter = true;

		for (int i = 0; i < Statement.length();i++) {

			if (Statement[i] != ' ' && IsFirstLetter) {
				Statement[i] = toupper(Statement[i]);
			}

			IsFirstLetter = (Statement[i] == ' ');

		}
		return Statement;
	}

	void UpperFirstLetterOfEachWord() {
		_value = UpperFirstLetterOfEachWord(_value);
	}

	static string LowerFirstLetterOfEachWord(string Statement) {

		cout << "\nUpper First Letter Of Each Word : \n";

		bool IsFirstLetter = true;

		for (int i = 0; i < Statement.length();i++) {

			if (Statement[i] != ' ' && IsFirstLetter) {
				Statement[i] = tolower(Statement[i]);
			}

			IsFirstLetter = (Statement[i] == ' ');

		}
		return Statement;
	}

	void LowerFirstLetterOfEachWord() {
		_value = LowerFirstLetterOfEachWord(_value);
	}

	static string UpperAllString(string S1) {

		for (int i = 0; i < S1.length(); i++) {

			S1[i] = toupper(S1[i]);

		}
		return S1;
	}

	void UpperAllString() {
		_value = UpperAllString(_value);
	}

	static string LowerAllString(string S1) {

		for (int i = 0; i < S1.length(); i++) {

			S1[i] = tolower(S1[i]);

		}
		return S1;
	}

	void LowerAllString() {
		_value = LowerAllString(_value);
	}

	static string InvertLettersCase(string s1) {

		for (int i = 0; i < s1.length(); i++) {
			s1[i] = InvertLetterCase(s1[i]);
		}
		return s1;
	}

	void InvertLettersCase() {
		_value = InvertLettersCase(_value);
	}

	enum enWhatToCount { SmallLetters = 1, CapitalLetters = 2, AllLetters = 3 };

	static int CountLetters(string Statement, enWhatToCount WhatToCount) {

		int count = 0;

		if (WhatToCount == enWhatToCount::AllLetters) {
			return Statement.length();
		}

		for (int i = 0; i < Statement.length();i++) {

			if (WhatToCount == enWhatToCount::CapitalLetters && isupper(Statement[i])) {
				count++;
			}

			if (WhatToCount == enWhatToCount::SmallLetters && islower(Statement[i])) {
				count++;
			}

		}
		return count;
	}

	int CountLetters(enWhatToCount WhatToCount) {

		return CountLetters(_value, WhatToCount);

	}

	static short CountCapitalLetters(string s1) {

		short CountCapitalLetters = 0;

		for (int i = 0; i < s1.length(); i++) {

			if (isupper(s1[i])) {
				CountCapitalLetters++;
			}

		}
		return CountCapitalLetters;
	}

	short CountCapitalLetters() {
		return CountCapitalLetters(_value);
	}

	static short CountSmallLetters(string s1) {

		short CountLowerLetters = 0;

		for (int i = 0; i < s1.length(); i++) {

			if (islower(s1[i])) {
				CountLowerLetters++;
			}

		}
		return CountLowerLetters;
	}

	short CountSmallLetters() {
		return CountSmallLetters(_value);
	}

	static short CountSpecificLetter(string S1, char Letter, bool MatchCase = true) {

		short Count = 0;

		for (int i = 0; i < S1.length(); i++) {

			if (MatchCase) {

				if (S1[i] == Letter)
					Count++;

			}
			else {

				if (tolower(S1[i]) == tolower(Letter)) {
					Count++;
				}

			}

		}
		return Count;
	}

	short CountSpecificLetter(char Letter, bool MatchCase = true) {
		return CountSpecificLetter(_value, Letter, MatchCase);
	}

	static char InvertLetterCase(char C) {
		return isupper(C) ? toupper(C) : tolower(C);
	}

	static char isVowel(char C) {

		char Letter = tolower(C);

		return ((Letter == 'a') || (Letter == 'o') || (Letter == 'u')
			|| (Letter == 'e') || (Letter = 'i'));

	}

	static short CountVowels(string S1) {

		short CountVowels = 0;

		for (int i = 0; i < S1.length(); i++) {

			if (isVowel(S1[i])) {
				CountVowels++;
			}

		}
		return CountVowels++;
	}

	short CountVowels() {
		return CountVowels(_value);
	}

	static void PrintVowles(string S1) {

		cout << "\nVowels in string are : ";

		for (short i = 0; i < S1.length(); i++) {

			if (isVowel(S1[i]))
				cout << S1[i] << "   ";

		}

	}

	void PrintVowles() {

		PrintVowles(_value);

	}

	static vector<string>Split(string S1, string delim) {

		vector<string>Words;
		string Sword = "";
		int pos = 0;

		while ((pos = S1.find(delim)) != std::string::npos) {

			Sword = S1.substr(0, pos);
			if (Sword != " ") {
				Words.push_back(Sword);
			}

			S1.erase(0, pos + delim.length());

		}

		if (S1 != " ") {
			Words.push_back(S1);
		}

		return Words;
	}

	vector<string>Split(string delim) {
		return Split(_value, delim);
	}

	static string TrimLeft(string S1) {

		for (int i = 0;i < S1.length();i++) {

			if (S1[i] != ' ') {
				return S1.substr(i, S1.length() - i);
			}

		}
		return "";
	}

	void TrimLeft() {
		_value = TrimLeft(_value);
	}

	static string TrimRight(string S1) {

		for (int i = S1.length() - 1; i >= 0;i--) {

			if (S1[i] != ' ') {
				return S1.substr(0, i);
			}

		}
		return "";
	}

	void TrimRight() {
		_value = TrimRight(_value);
	}

	static	string TrimAll(string S1) {
		return TrimRight(TrimLeft(S1));
	}

	void TrimAll() {
		_value = TrimAll(_value);
	}

	static string JoinString(vector<string>vString, string delim) {

		string S1 = "";

		for (const string& s : vString) {

			S1 += s + delim;

		}

		return S1.substr(0, S1.length() - delim.length());
	}

	static string JoinString(string arr[], short length, string Delim) {

		string S1 = "";

		for (short i = 0; i < length; i++) {
			S1 += arr[i] + Delim;
		}
		return S1.substr(0, S1.length() - Delim.length());
	}

	static string ReverseWords_Faster(const string& S1) {

		string Reversed = "";
		Reversed.reserve(S1.length());


		int End = S1.length() - 1;

		while (End >= 0) {

			while (End >= 0 && S1[End] == ' ') {
				--End;
			}

			if (End < 0) { break; }

			int Start = End;

			while (Start >= 0 && S1[Start] != ' ') {
				--Start;
			}

			if (!Reversed.empty()) {
				Reversed += ' ';
			}

			Reversed.append(S1, Start + 1, End - Start);

			End = Start - 1;

		}

		return Reversed;
	}

	void ReverseWords_Faster() {
		_value = ReverseWords_Faster(_value);
	}

	static string ReverseWords_Slower(const string& S1) {

		vector<string>vString;
		string S2 = "";

		vString = Split(S1, " ");

		vector<string>::iterator iter = vString.end();

		while (iter != vString.begin()) {

			iter--;

			S2 += *iter;

			if (iter != vString.begin()) {
				S2 += ' ';
			}

		}

		return S2;
	}

	void ReverseWords_Slower() {
		_value = ReverseWords_Slower(_value);
	}

	static string ReplaceWord(string S1, string StringToReplace, string ReplaceTo) {

		short pos = S1.find(StringToReplace);

		while (pos != std::string::npos) {

			S1.replace(pos, StringToReplace.length(), ReplaceTo);
			pos = S1.find(StringToReplace);

		}
		return S1;
	}

	void ReplaceWord(string StringToReplace, string ReplaceTo) {
		_value = ReplaceWord(_value, StringToReplace, ReplaceTo);
	}

	static string ToLower(string S1) {

		for (char& c : S1) {
			c = tolower(c);
		}
		return S1;
	}

	void ToLower() {
		_value = ToLower(_value);
	}

	static string ReplaceWordInStringUsingSplit(string& S1, string& StringReplaceTo, string& ReplaceTo, bool MatchCase = true) {

		vector<string>vString = Split(S1, " ");

		for (string& s : vString) {

			if (MatchCase) {

				if (s == StringReplaceTo)
					s = ReplaceTo;

			}
			else {

				if (ToLower(s) == ToLower(StringReplaceTo))
					s = ReplaceTo;

			}

		}
		return JoinString(vString, " ");
	}

	void ReplaceWordInStringUsingSplit(string& StringReplaceTo, string& ReplaceTo, bool MatchCase = true) {
		_value = ReplaceWordInStringUsingSplit(_value, StringReplaceTo, ReplaceTo, MatchCase);
	}

	static string RemoveAllPunctuations(string S1) {

		string S2 = "";

		for (short i = 0; i < S1.length(); i++) {

			if (!ispunct(S1[i]))
				S2 += S1[i];

		}
		return S2;
	}

	void RemoveAllPunctuations() {
		_value = RemoveAllPunctuations(_value);
	}

};


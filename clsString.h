#pragma once
#include<iostream>
#include<string>
#include<vector>
using namespace std;

class clsString
{
	string _Value;
public:
	static vector<string>SplitString(string s, string Delim) {
		vector<string>vString;
		short pos = 0;
		string sword;

		while ((pos = s.find(Delim)) != std::string::npos) {
			sword = s.substr(0, pos);
			if (sword != "") {
				vString.push_back(sword);
			}

			s.erase(0, pos + Delim.length());
		}

		if (s != "") {
			vString.push_back(s);
		}

		return vString;
	}
	vector<string>SplitString(string Delim) {
		return SplitString(_Value, Delim);
	}

	static string JoinString(vector<string>vstring, string Delim) {
		string S1 = "";

		for (string& s : vstring) {
			S1 += s + Delim;
		}

		return S1.substr(0, S1.length() - Delim.length());
	}
	static string JoinString(string arrString[], short Length, string Delim) {
		string S1 = "";

		for (short i = 0; i < Length; i++)
		{
			S1 = S1 + arrString[i] + Delim;
		}

		return S1.substr(0, S1.length() - Delim.length());
	}

};


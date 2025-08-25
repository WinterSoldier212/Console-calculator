#pragma once
#include "stdafx.h"

class Number
{
protected:
	bool is_negative = false;
	unsigned long long point = 0;
	vector<int> digits;
public:
	Number(string number) {
		for (size_t i = 0; i < number.size(); ++i) {
			if (number[i] == '.')
			digits.insert(digits.begin(), number[i] - '0');
		}
	}

	Number(vector<int> digits) {
		this->digits = digits;
	}

	Number(vector<int> digits, unsigned long long point) {
		this->digits = digits;
		this->point = point;
	}

	string to_string() {
		string number = "";
		for (size_t i = 0; i < point; ++i) {
			number += '0' + digits[i];
		}

		if (point != 0) number += '.';

		for (size_t i = point; i < digits.size(); ++i) {
			number += '0' + digits[i];
		}
		return number;
	}

	Number operator +(Number& number) {
		size_t max_lenth = max(this->digits.size(), number.digits.size());
		size_t min_lenth = max(this->digits.size(), number.digits.size());

		vector<int> amount(max_lenth + 1, 0);

		for (size_t i = 0; i < min_lenth; ++i) {
			amount[i] += this->digits[i] + number.digits[i];
		}
		for (size_t i = min_lenth; i < max_lenth; ++i)
		{
			if (i < this->digits.size()) {
				amount[i] += this->digits[i];
			} 
			else if (i < number.digits.size()) {
				amount[i] += number.digits[i];
			}
		}
		for (size_t i = 0; i < amount.size(); ++i) {
			if (amount[i] >= 10) {
				amount[i] %= 10;
				amount[i + 1] += 1;
			}
		}

		return Number(amount);
	}

	Number operator -(Number& number) {
		
	}
};
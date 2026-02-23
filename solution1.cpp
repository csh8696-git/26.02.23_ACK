#include <string>
#include <vector>

using namespace std;

vector<int> solution(string today, vector<string> terms, vector<string> privacies) {
	vector<int> answer;
	vector<int> day_terms(26, 0);
	int months = 28;
	for (int i = 0; i < terms.size(); i++)
	{
		char term = terms[i][0];
		int month = stoi(terms[i].substr(2));
		day_terms[term - 'A'] = month * months;
	}
	int today_year = stoi(today.substr(2, 2));
	int today_month = stoi(today.substr(5, 2));
	int today_day = stoi(today.substr(8, 2));
	int today_total = (today_year * 12 * months) + (today_month * months) + today_day;
	for (int i = 0; i < privacies.size(); i++)
	{
		int contract_yaer = stoi(privacies[i].substr(2, 2));
		int contract_month = stoi(privacies[i].substr(5, 2));
		int contract_day = stoi(privacies[i].substr(8, 2));
		int expired_day = day_terms[privacies[i].back() - 'A'];
		int expired_total = (contract_yaer * 12 * months) + (contract_month * months) + contract_day + expired_day;
		if (today_total >= expired_total)
		{
			answer.push_back(i + 1);
		}
	}
	return answer;
}


vector<int> solution(string today, vector<string> terms, vector<string> privacies) {
	vector<int> answer;
	vector<int> day_terms(26, 0);
	for (int i = 0; i < terms.size(); i++)
	{
		char term = terms[i][0];
		int month = stoi(terms[i].substr(2));
		day_terms[term - 'A'] = month;
	}
	int today_year = stoi(today.substr(2, 2));
	int today_month = stoi(today.substr(5, 2));
	int today_day = stoi(today.substr(8, 2));
	for (int i = 0; i < privacies.size(); i++)
	{
		int contract_year = stoi(privacies[i].substr(2, 2));
		int expired_month = day_terms[privacies[i][12] - 'A'];
		if (today_year > contract_year + (expired_month / 12))
		{
			answer.push_back(i + 1);
		}
		else if (today_year == contract_year + (expired_month / 12))
		{
			int contract_month = stoi(privacies[i].substr(5, 2));
			if (today_month > contract_month + (expired_month % 12))
			{
				answer.push_back(i + 1);
			}
			else if (today_month == contract_month + (expired_month % 12))
			{
				int contract_day = stoi(privacies[i].substr(8, 2));
				if (today_day >= contract_day)
				{
					answer.push_back(i + 1);
				}
			}
		}
	}
	return answer;
}
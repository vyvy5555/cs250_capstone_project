/*
	White Hat

	Nguyen, Serena (Team Leader)
	Pham, Vy (23355)
	Le, Han (23355)

	Fall 2024
	CS A250 - C++ 2

	Outdoor Adventures
*/

#include "HikeList.h"

#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

void HikeList::addHike(const Hike& hike, double price)
{
	hikeList.insert(make_pair(hike, price));
}

void HikeList::addHike(const string& location, const string& hikeName,
	int duration, char difficulty, double price)
{
	Hike hike(location, hikeName, duration, difficulty);
	hikeList.insert(make_pair(hike, price));
}

double HikeList::getPrice(const std::string& hikeName) const
{
	auto iter = find_if(hikeList.begin(), hikeList.end(), 
		[hikeName](const auto& elem) 
		{ return (elem.first).getHikeName() == hikeName; });

	return iter->second;
}

void HikeList::printAllLocations() const
{
	auto current = hikeList.begin();
	auto iterEnd = hikeList.end();
	while (current != iterEnd)
	{
		auto unique = hikeList.upper_bound(current->first);
		cout << "\t" << (current)->first.getLocation() << endl;
		current = unique;
	}
}

void HikeList::printByLocation(const std::string& location) const
{
	auto eIter = hikeList.end();
	auto bIter = hikeList.begin();

	auto iter = find_if(bIter, eIter,
		[location](const auto& elem)
		{ return (elem.first).getLocation() == location; });

	while (bIter != eIter && iter->first.getLocation() == location)
	{
		cout << "\n" << iter->first << "\t  Price (per person): $ "
			<< fixed << setprecision(2) << iter->second << endl;

		bIter = ++iter;
	}
}

void HikeList::printByDuration() const
{
	multimap<int, string> temp;
	auto bIter = hikeList.begin();
	int size = static_cast<int>(hikeList.size());

	for (int i = 0; i < size; ++i)
	{
		string temp2 = bIter->first.getHikeName() + ", " 
						+ bIter->first.getLocation();
		temp.insert(make_pair(bIter->first.getDuration(), temp2));
		bIter++;
	}

	auto bTempIter = temp.begin();
	cout << "\t(days)" << endl;
	size = static_cast<int>(temp.size());
	
	for (int i = 0; i < size; ++i)
	{
		cout << "\t(" << bTempIter->first
			<< ") " << bTempIter->second << endl;;
		++bTempIter;
	}
}

void HikeList::printByDuration(int days) const
{
	auto eIter = hikeList.end();
	
	for (auto bIter = hikeList.begin(); bIter != eIter; ++bIter)
	{
		if (bIter->first.getDuration() == days)
		{
			cout << bIter->first << endl;
		}
	}
}

void HikeList::printByDifficulty(char difficulty) const
{
	auto eIter = hikeList.end();

	for (auto bIter = hikeList.begin(); bIter != eIter; ++bIter)
	{
		if (bIter->first.getDifficulty() == difficulty)
		{
			cout << "\t(" << difficulty << ") " 
				<< bIter->first.getHikeName()
				<< ", " << bIter->first.getLocation() << endl;
		}
	}
}

void HikeList::printByPrice() const
{
	multimap<double, pair<string, string> > temp;

	auto bIter = hikeList.begin();
	for (int i = 0; i < hikeList.size(); ++i)
	{
		temp.emplace(bIter->second, 
			make_pair(bIter->first.getLocation(), 
				bIter->first.getHikeName()));
		bIter++;
	}

	auto bTempIter = temp.begin();
	for (int i = 0; i < temp.size(); ++i)
	{
		cout << "\t$ " << setw(7) << fixed << setprecision(2) 
			<<  bTempIter->first << " - " << (bTempIter->second).first 
			<< " (" << (bTempIter->second).second << ")" << endl;;
		++bTempIter;
	}
}

void HikeList::printByHikeName(const string& hikeName) const
{
	auto eIter = hikeList.end();
	auto bIter = hikeList.begin();

	auto iter = find_if(bIter, eIter,
		[hikeName](const auto& elem)
		{ return (elem.first).getHikeName() == hikeName; });
	while (bIter != eIter && iter->first.getHikeName() == hikeName)
	{
		cout << iter->first << "\t  $" << fixed << setprecision(2) 
			<< iter->second << endl;
		bIter = ++iter;
	}
}

void HikeList::clearList()
{
	hikeList.clear();
}
/*
	White Hat

	Nguyen, Serena (Team Leader)
	Pham, Vy (23355)
	Le, Han (23355)

	Fall 2024
	CS A250 - C++ 2

	Outdoor Adventures
*/

#include "Hike.h"

using namespace std;

ostream& operator<<(ostream& out, const Hike& aHike)
{
	string difficultyString;
	if (aHike.difficulty == 'e')
	{
		difficultyString = "easy";
	}
	else if (aHike.difficulty == 'm')
	{
		difficultyString = "moderate";
	}
	else if (aHike.difficulty == 's')
	{
		difficultyString = "strenuous";
	}

	out << "\t" << aHike.hikeName << " (" << aHike.location
		<< ")\n\t  Difficulty: " << difficultyString << "\n\t  Duration: "
		<< aHike.duration << " day(s)\n";

	return out;
}

string Hike::getLocation() const
{
	return location;
}

int Hike:: getDuration() const
{
	return duration;
}

char Hike::getDifficulty() const
{
	return difficulty;
}

string Hike::getHikeName() const
{
	return hikeName;
}

bool Hike::operator<(const Hike& otherHike) const
{
	return location < otherHike.location;
}


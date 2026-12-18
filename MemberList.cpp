/*
	White Hat

	Nguyen, Serena (Team Leader)
	Pham, Vy (23355)
	Le, Han (23355)

	Fall 2024
	CS A250 - C++ 2

	Outdoor Adventures
*/

#include "MemberList.h"

#include <iostream>
#include <algorithm>

using namespace std;

void MemberList::addMember(const string& firstName, 
							const string& lastName)
{
	Member newMember(firstName, lastName);
	newMember.setID(MEMBER_ID + static_cast<int>(memberList->size()));
	memberList->insert(newMember); 
}

void MemberList::addMember(const string& firstName,	
							const string& lastName, int points)
{
	Member newMember(firstName, lastName);
	newMember.setID(MEMBER_ID + static_cast<int>(memberList->size()));
	newMember.addPoints(points);
	memberList->insert(newMember);
}

int MemberList::getLastID() const
{
	return memberList->rbegin()->getID();
}

int MemberList::getPoints(int memberID) const
{
	auto record = find_if(memberList->begin(), memberList->end(),
		[memberID] (const Member& member)
		{return member.getID() == memberID;});
	return record->getPoints();
}

void MemberList::printMember(int memberID, const string& lastName) const
{
	auto sameID = find_if(memberList->begin(), memberList->end(),
		[memberID] (const Member& member)
		{ return member.getID() == memberID; });
	
	if (sameID->getLastName() == lastName)
	{
		sameID->printMember();
		cout << "\tMembership: # " << sameID->getID() << endl;
	}
}

void MemberList::clearList()
{
	memberList->clear();
}

MemberList::~MemberList()
{
	delete memberList;
	memberList = nullptr;
}

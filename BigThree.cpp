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
#include "Reservations.h"

#include <iostream>

using namespace std;

MemberList::MemberList(const MemberList& otherMemberList)
{
	memberList = new set<Member>(*otherMemberList.memberList);
}

MemberList& MemberList::operator=(const MemberList& rightSide)
{
	if (&rightSide != this)
	{
		*memberList = *rightSide.memberList;
	}
	else
	{
		cerr << "Attempted assignment to itself.";
	}
	return *this;
}

Reservations::Reservations(const Reservations& otherReservation)
{
	first = nullptr;
	last = nullptr;
	count = 0;

	if (otherReservation.count != 0)
	{
		Node* current = otherReservation.first;
		while (current != nullptr)
		{
			addReservation(current->getMemberID(), current->getHikeName());
			current = current->getNext();
		}
	}
}

Reservations& Reservations::operator=(const Reservations& rightSide)
{
	if (&rightSide != this)
	{
		if (rightSide.count == 0)
		{
			clearList();
		}
		else if (count == 0)
		{
			copyCallingObjIsEmpty(rightSide);
		}
		else if (rightSide.count == count)
		{
			copyObjectsSameLength(rightSide);
		}
		else if (count > rightSide.count)
		{
			copyCallingObjLonger(rightSide);
		}
		else if (count < rightSide.count)
		{
			copyCallingObjShorter(rightSide);
		}
	}

	else
	{
		cerr << "Attempted assignment to  itself." << endl;;
	}

	return *this;
}

void Reservations::copyCallingObjIsEmpty(const Reservations& rightSide)
{
	count = rightSide.count;

	Node* currentRightSide = rightSide.first;
	first = new Node(currentRightSide->getMemberID(),
		currentRightSide->getHikeName(), last, nullptr);
	first->setReservationNo(currentRightSide->getReservation());
	last = first;
	currentRightSide = currentRightSide->getNext();

	while (currentRightSide != nullptr)
	{
		last->setNext(new Node(currentRightSide->getMemberID(),
			currentRightSide->getHikeName(), last, nullptr));
		last = last->getNext();
		last->setReservationNo(currentRightSide->getReservation());
		currentRightSide = currentRightSide->getNext();
	}
}

void Reservations::copyObjectsSameLength(const Reservations& rightSide) 
{
	Node* currentRightSide = rightSide.first;
	Node* currentCallingObj = first;

	while (currentCallingObj != nullptr)
	{
		currentCallingObj->setMemberID(currentRightSide->getMemberID());
		currentCallingObj->setHikeName(currentRightSide->getHikeName());
		currentCallingObj->setReservationNo(currentRightSide->getReservation());
		currentRightSide = currentRightSide->getNext();
		currentCallingObj = currentCallingObj->getNext();
	}
}

void Reservations::copyCallingObjLonger(const Reservations& rightSide)
{
	count = rightSide.count;

	Node* currentRightSide = rightSide.first;
	Node* currentCallingObj = first;

	while (currentRightSide != nullptr)
	{
		currentCallingObj->setMemberID(currentRightSide->getMemberID());
		currentCallingObj->setHikeName(currentRightSide->getHikeName());
		currentCallingObj->setReservationNo(currentRightSide->getReservation());
		currentRightSide = currentRightSide->getNext();
		currentCallingObj = currentCallingObj->getNext();
	}

	currentCallingObj = currentCallingObj->getPrev();

	while (last != currentCallingObj)
	{
		last = last->getPrev();
		delete last->getNext();
	}

	last->setNext(nullptr);
}

void Reservations::copyCallingObjShorter(const Reservations& rightSide)
{
	count = rightSide.count;

	Node* currentRightSide = rightSide.first;
	Node* currentCallingObj = first;

	while (currentCallingObj != nullptr)
	{
		currentCallingObj->setMemberID(currentRightSide->getMemberID());
		currentCallingObj->setHikeName(currentRightSide->getHikeName());
		currentCallingObj->setReservationNo(currentRightSide->getReservation());
		currentRightSide = currentRightSide->getNext();
		currentCallingObj = currentCallingObj->getNext();
	}

	while (currentRightSide != nullptr)
	{
		last->setNext(new Node(currentRightSide->getMemberID(),
			currentRightSide->getHikeName(), last, nullptr));
		last = last->getNext();
		last->setReservationNo(currentRightSide->getReservation());
		currentRightSide = currentRightSide->getNext();
	}
}

/*
	White Hat

	Nguyen, Serena (Team Leader)
	Pham, Vy (23355)
	Le, Han (23355)

	Fall 2024
	CS A250 - C++ 2

	Outdoor Adventures
*/

#include "Reservations.h"

#include <iostream>
#include <iomanip>

using namespace std;

int Reservations::addReservation(int memberID, 
								const std::string& hikeName)
{
	Node* newNode = new Node(memberID, hikeName, nullptr, nullptr);
	if (count == 0)
	{
		first = newNode;
	}
	else
	{
		last->setNext(newNode);
		newNode->setPrev(last);
	}
	last = newNode;
	newNode->setReservationNo(RESERVATION_NO + count);
	++count;
	return newNode->getReservation();
}

void Reservations::cancelReservation(int reservation)
{
	if (count == 1)
	{
		delete first;
		first = nullptr;
		last = nullptr;
	}
	else
	{
		Node* temp = findReservation(reservation);
		if (temp->getPrev() == nullptr)
		{
			first = temp->getNext();
			temp->getNext()->setPrev(nullptr);
		}
		else if (temp->getNext() == nullptr)
		{
			last = temp->getPrev();
			temp->getPrev()->setNext(nullptr);
		}
		else
		{
			temp->getPrev()->setNext(temp->getNext());
			temp->getNext()->setPrev(temp->getPrev());
		}

		delete temp;
		temp = nullptr;
	}

	--count;
}

void Reservations::printReservation(int reservation, const HikeList& hikeList,
									const MemberList& memberList) const
{
	Node* foundReservation = findReservation(reservation);
	
	hikeList.printByHikeName(foundReservation->getHikeName());

	int points = memberList.getPoints(foundReservation->getMemberID());
	double price = hikeList.getPrice(foundReservation->getHikeName());
	double discount = points / 100.0;
	double discountPrice = price - discount;

	if (discountPrice < 0)
	{
		discountPrice = 0;
	}

	if (discount != 0)
	{
		cout << "\n\tDiscounted price using points: $"
			<< fixed << setprecision(2) << discountPrice << endl;
	}
}

void Reservations::clearList()
{
	Node* current = first;
	while (current != nullptr)
	{
		Node* temp = current->getNext();
		delete current;
		current = temp;
	}
	
	last = nullptr;
	count = 0;
}

Reservations::~Reservations()
{	
	clearList();
}

Node* Reservations::findReservation(int reservation) const
{
	Node* temp = first;
	while (temp != nullptr)
	{
		if (temp->getReservation() == reservation)
		{
			return temp;
		}
		temp = temp->getNext();
	}
	return nullptr;
}

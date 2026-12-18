/*
	White Hat

	Nguyen, Serena (Team Leader)
	Pham, Vy (23355)
	Le, Han (23355)

	Fall 2024
	CS A250 - C++ 2

	Outdoor Adventures
*/

#include "Interface.h"

#include <iostream>
#include <iomanip>

using namespace std;

void displayMenu()
{
	cout << "***************************************************"
		<< "\n                HIKING IN THE US"
		<< "\n***************************************************\n"
		<< "\n        1. Browse by location"
		<< "\n        2. Browse by duration"
		<< "\n        3. Browse by difficulty"
		<< "\n        4. Browse by price"
		<< "\n        5. Make a reservation"
		<< "\n        6. View reservation"
		<< "\n        7. Cancel reservation"
		<< "\n        8. Exit" << endl;
}

void processReservation(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	int selection = 0;
	cout << "\nPlease make a selection: ";
	cin >> selection;
	cout << endl;

	while (selection != 8)
	{
		if (selection == 1)
		{
			chooseByLocation(hikeList, memberList, reservation);
		}
		else if (selection == 2)
		{
			chooseByDuration(hikeList, memberList, reservation);
		}
		else if (selection == 3)
		{
			chooseByDifficulty(hikeList, memberList, reservation);
		}
		else if (selection == 4)
		{
			chooseByPrice(hikeList, memberList, reservation);
		}
		else if (selection == 5)
		{
			makeReservation(hikeList, memberList, reservation);
		}
		else if (selection == 6)
		{
			viewReservation(hikeList, memberList, reservation);
		}
		else if (selection == 7)
		{
			cancelReservation(hikeList, memberList, reservation);
		}
		cout << endl;
		system("Pause");
		cout << endl;
		displayMenu();

		cout << "\nPlease make a selection: ";
		cin >> selection;
		cout << endl;
	}

	if (selection == 8)
	{
		cout << "Thank you for visiting!" << endl;
	}
}

void chooseByLocation(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	hikeList.printAllLocations();
	cout << "\nChoose a location: ";
	string location;
	cin >> location;
	//cout << endl;
	hikeList.printByLocation(location);
	cout << endl;
	askToReserve(hikeList, memberList, reservation);
}

void chooseByDuration(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	hikeList.printByDuration();
	cout << "\nHow many days are you considering? ";
	int days = 0;
	cin >> days;
	cout << endl;
	hikeList.printByDuration(days);
	askToReserve(hikeList, memberList, reservation);
}

void chooseByDifficulty(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	cout << "Choose difficulty level: "
		<< "\n\n\te. easy"
		<< "\n\tm. moderate"
		<< "\n\ts. strenous"
		<< "\n\nYour choise: ";
	char difficulty = '?';
	cin >> difficulty;
	cout << "\n\t(difficulty level)" << endl;
	hikeList.printByDifficulty(difficulty);
	cout << endl;
	askToReserve(hikeList, memberList, reservation);
}

void chooseByPrice(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	hikeList.printByPrice();
	cout << endl;
	askToReserve(hikeList, memberList, reservation);
}

int askIfMember(MemberList& memberList)
{
	cout << "Are you a member? (y/n) ";
	char member = '?';
	cin >> member;
	int id = 0;
	if (member == 'y')
	{
		cout << "\nWhat is your member ID number? ";
		cin >> id;
		
		cout << "\nWhat is your last name? ";
		string lastName;
		cin >> lastName;
		cout << endl;

		memberList.printMember(id, lastName);
	}
	else
	{
		id = addNewMember(memberList);
	}
	return id;
}

int addNewMember(MemberList& memberList)
{
	cout << "\n\tLet's add you to the member list!"
		<< "\n\t\tWhat is your first name? ";
	string firstName;
	cin >> firstName;

	cout << "\t\tWhat is your last name? ";
	string lastName;
	cin >> lastName;

	memberList.addMember(firstName, lastName);

	cout << "\n\tWelcome to the club!" 
		<< "\n\t\tYour member ID number is: " << memberList.getLastID() << endl;

	return memberList.getLastID();
}

void makeReservation(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	int id = askIfMember(memberList);
	cout << "\nWhich hike would you like to reserve (hike name)? ";
	string hikeName;
	cin >> hikeName;
	cout << endl;

	hikeList.printByHikeName(hikeName);

	double discount = memberList.getPoints(id) / 100.0;
	double discountPrice = (hikeList.getPrice(hikeName)- discount);

	if (discountPrice < 0)
	{
		discountPrice = 0;
	}
	if (discount != 0)
	{
		cout << "\n\tDiscounted price using points: $"
			<< fixed << setprecision(2) << discountPrice << endl;
	}
		
	int reservationNo = reservation.addReservation(id, hikeName);
	cout << "\n\tBefore proceeding, "
		<< "please make a note of your reservation number."
		<< "\n\t  Reservation #: " << reservationNo
		<< "\n\n( *** Will continue to scheduling and payment. *** )" 
		<< endl;
}

void viewReservation(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	cout << "Enter reservation #: ";
	int reservationNum = 0;
	cin >> reservationNum;
	cout << endl;
	reservation.printReservation(reservationNum, hikeList, memberList);

}

void cancelReservation(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	cout << "Enter reservation #: " ;
	int reservationNo = 0;
	cin >> reservationNo;
	cout << endl;

	reservation.printReservation(reservationNo, hikeList, memberList);

	cout << "\nAre you sure you want to cancel this resercation? (y/n) ";
	char answer = '?';
	cin >> answer;
	if (answer == 'y')
	{
		reservation.cancelReservation(reservationNo);
		cout << "\nReservation #" << reservationNo 
			<< " has been canceled." << endl;
	}
}

void askToReserve(const HikeList& hikeList, MemberList& memberList,
	Reservations& reservation)
{
	cout << "Would you like to make a reservation? (y/n) ";
	char answer = '?';
	cin >> answer;
	cout << "\n";
	if (answer == 'y')
	{
		makeReservation(hikeList, memberList, reservation);
	}
}


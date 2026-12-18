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
#include "MemberList.h"
#include "Reservations.h"
#include "HikeReader.h"
#include "MemberReader.h"
#include "ReservationReader.h"
#include "Interface.h"

#include <iostream>

using namespace std;
int main()
{
	MemberList memberList;
	getMemberData(memberList);

	HikeList hikeList;
	getHikeData(hikeList);

	Reservations reservation;
	getReservationData(reservation);

	displayMenu();
	processReservation(hikeList, memberList, reservation);

	return 0;
}
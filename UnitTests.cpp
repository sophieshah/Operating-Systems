#include "gtest/gtest.h"
#include "BackEnd.h"

//Write your unit tests here

TEST(QueryTest, ViewAllAvailableFlights) {
	Airport source1("MCO");
	Airport source2("JFK");
	Airport destination1("LAX");

	Flight flight1(100, 10, source1, destination1);
	Flight flight2(50, 1, source1, destination1);
	Flight flight3(10, 5, source2, destination1);

	std::vector<Flight*> flights = {&flight1, &flight2, &flight3};
	std::vector<Booking> results = flightBookingQuery(flights, source1, destination1);

	ASSERT_EQ(results.size(), 2);
	ASSERT_EQ(results[0].getFlights()[1]->getCapacity(), 50);
}

TEST(QueryTest, noFullFlights) {
        Airport source("MCO");
        Airport destination("LAX");

        Flight flight1(100, 10, source, destination);
        Flight flight2(50, 1, source, destination);
        Flight flight3(0, 5, source, destination);

        std::vector<Flight*> flights = {&flight1, &flight2, &flight3};
        std::vector<Booking> results = flightBookingQuery(flights, source, destination);

        ASSERT_EQ(results.size(), 2);
        ASSERT_EQ(results[0].getFlights()[1]->getCapacity(), 50);
}

TEST(QueryTest, lowerCapacityAfterPurchase) {
        Airport source("MCO");
        Airport destination("LAX");

        Flight flight(100, 10, source, destination);

        std::vector<Flight*> flights = {&flight};
        std::vector<Booking> results = flightBookingQuery(flights, source, destination);

	purchaseBooking(results[0]);

        ASSERT_EQ(flight.getCapacity(), 99);
}

TEST(QueryTest, validConnection) {
        Airport source("MCO");
        Airport connection("JFK");
        Airport destination("LAX");

        Flight flight1(100, 1, source, connection);
        Flight flight2(50, 4, connection, destination);

        std::vector<Flight*> flights = {&flight1, &flight2};
        std::vector<Booking> results = flightBookingQuery(flights, source, destination);

        ASSERT_EQ(results.size(), 1);
        ASSERT_EQ(results[0].getFlights().size(), 2);
}

TEST(QueryTest, invalidConnection) {
        Airport source("MCO");
        Airport connection("JFK");
        Airport destination("LAX");

        Flight flight1(100, 8, source, connection);
        Flight flight2(50, 9, connection, destination);

        std::vector<Flight*> flights = {&flight1, &flight2};
        std::vector<Booking> results = flightBookingQuery(flights, source, destination);

        ASSERT_EQ(results.size(), 0);
}

TEST(QueryTest, directFlightAvailable) {
        Airport source("MCO");
        Airport connection("JFK");
        Airport destination("LAX");

        Flight flight1(100, 10, source, destination);
	Flight flight2(10, 8, source, connection);
        Flight flight3(50, 11, connection, destination);

        std::vector<Flight*> flights = {&flight1, &flight2, &flight3};
        std::vector<Booking> results = flightBookingQuery(flights, source, destination);

        ASSERT_EQ(results.size(), 1);
	ASSERT_EQ(results[0].getFlights().size(), 1);
        ASSERT_EQ(results[0].getFlights()[0], &flight1);
}

TEST(QueryTest, orderedbyTime) {
        Airport source("MCO");
        Airport destination("LAX");

        Flight flight1(100, 3, source, destination);
        Flight flight2(50, 1, source, destination);
        Flight flight3(10, 5, source, destination);

        std::vector<Flight*> flights = {&flight1, &flight2, &flight3};
        std::vector<Booking> results = flightBookingQuery(flights, source, destination);

        ASSERT_EQ(results[0].getFlights().size(), 3);
	ASSERT_EQ(results[0].getFlights()[0]->getTakeoffHour(), 1);
	ASSERT_EQ(results[0].getFlights()[1]->getTakeoffHour(), 3);
	ASSERT_EQ(results[0].getFlights()[2]->getTakeoffHour(), 5);
}

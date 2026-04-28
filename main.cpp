#include <iostream>
#include "metro.h"
#include <limits>

using namespace std;

int main() {

    DelhiMetro dm(50);

    // BLUE LINE
    dm.addStation(0,"Dwarka Sec-21");
    dm.addStation(1,"Janakpuri West");
    dm.addStation(2,"Rajouri Garden");
    dm.addStation(3,"Rajiv Chowk");
    dm.addStation(4,"Mandi House");
    dm.addStation(5,"Yamuna Bank");
    dm.addStation(6,"Laxmi Nagar");
    dm.addStation(7,"Anand Vihar");

    dm.addRoute(0,1,5,10,"Blue");
    dm.addRoute(1,2,5,10,"Blue");
    dm.addRoute(2,3,6,12,"Blue");
    dm.addRoute(3,4,3,8,"Blue");
    dm.addRoute(4,5,5,10,"Blue");
    dm.addRoute(5,6,4,10,"Blue");
    dm.addRoute(6,7,4,10,"Blue");

    // YELLOW LINE
    dm.addStation(10,"Kashmere Gate");
    dm.addStation(11,"Chandni Chowk");
    dm.addStation(12,"New Delhi");
    dm.addStation(13,"Central Secretariat");
    dm.addStation(14,"INA");
    dm.addStation(15,"Hauz Khas");

    dm.addRoute(10,11,3,8,"Yellow");
    dm.addRoute(11,12,3,8,"Yellow");
    dm.addRoute(12,3,2,6,"Yellow");
    dm.addRoute(3,13,4,10,"Yellow");
    dm.addRoute(13,14,5,10,"Yellow");
    dm.addRoute(14,15,6,12,"Yellow");

    // VIOLET LINE
    dm.addStation(20,"Lajpat Nagar");
    dm.addStation(21,"Kalkaji Mandir");

    dm.addRoute(4,20,6,12,"Violet");
    dm.addRoute(20,21,5,10,"Violet");

    // MAGENTA LINE
    dm.addStation(30,"Botanical Garden");

    dm.addRoute(21,30,10,20,"Magenta");
    dm.addRoute(15,30,12,25,"Magenta");

    // INTERCHANGES
    dm.addRoute(3,12,1,0,"Interchange");
    dm.addRoute(4,13,1,0,"Interchange");
    dm.addRoute(15,30,1,0,"Interchange");

    int choice;

    do {
        cout << "\n1. Show Stations\n2. Find Route\n3. Exit\nChoice: ";
        cin >> choice;

        if(choice == 1){
            dm.displayStations();
        }
       else if(choice == 2){

        dm.displayStations();   

        string src, dest;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Source: ";
        getline(cin, src);

        cout << "Enter Destination: ";
        getline(cin, dest);
        

        dm.findShortestRoute(src, dest);
    }

    } while(choice != 3);

    return 0;
}
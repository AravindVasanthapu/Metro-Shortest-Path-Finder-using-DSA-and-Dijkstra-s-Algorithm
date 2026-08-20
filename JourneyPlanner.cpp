

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <fstream>
#include <algorithm>
#include <climits>

using namespace std;

struct Booking {
    string name;
    int src;
    int dest;
};

class JourneyPlanner {
    vector<string> cities;
    vector<vector<pair<int,int>>> graph;
    vector<Booking> bookings;
    queue<Booking> waitingList;
    stack<Booking> history;
    const int MAX_SEATS = 5;

public:
    JourneyPlanner() {
        cities = {"Hyderabad","Bangalore","Chennai","Mumbai","Delhi","Pune","Visakhapatnam"};
        graph.resize(cities.size());

        addRoute(0,1,570);
        addRoute(0,2,630);
        addRoute(0,3,710);
        addRoute(3,5,150);
        addRoute(5,1,840);
        addRoute(4,3,1400);
    }

    void addRoute(int u,int v,int d){
        graph[u].push_back({v,d});
        graph[v].push_back({u,d});
    }

    void displayCities(){
        cout << "\nCities:\n";
        for(int i=0;i<cities.size();i++)
            cout << i << ". " << cities[i] << endl;
    }

    void displayRoutes(){
        cout << "\nRoutes:\n";
        for(int i=0;i<graph.size();i++){
            for(auto &e: graph[i]){
                if(i < e.first)
                    cout << cities[i] << " -> " << cities[e.first]
                         << " : " << e.second << " km\n";
            }
        }
    }

    void shortestPath(int src,int dest){
        int n = cities.size();
        vector<int> dist(n, INT_MAX), parent(n,-1);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

        dist[src] = 0;
        pq.push({0,src});

        while(!pq.empty()){
            auto cur = pq.top(); pq.pop();
            int u = cur.second;

            for(auto &e: graph[u]){
                int v = e.first, w = e.second;
                if(dist[u] + w < dist[v]){
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if(dist[dest] == INT_MAX){
            cout << "No route found.\n";
            return;
        }

        vector<int> path;
        for(int v=dest; v!=-1; v=parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "\nShortest Path:\n";
        for(int i=0;i<path.size();i++){
            cout << cities[path[i]];
            if(i+1<path.size()) cout << " -> ";
        }
        cout << "\nTotal Distance = " << dist[dest] << " km\n";
    }

    void bookJourney(){
        Booking b;
        displayCities();

        cout << "\nEnter Name: ";
        cin >> b.name;
        cout << "Enter Source City Number: ";
        cin >> b.src;
        cout << "Enter Destination City Number: ";
        cin >> b.dest;

        if(bookings.size() < MAX_SEATS){
            bookings.push_back(b);
            history.push(b);
            cout << "Seat Booked Successfully!\n";
        } else {
            waitingList.push(b);
            cout << "Seats Full. Added to Waiting List.\n";
        }
    }

    void cancelBooking(){
        if(bookings.empty()){
            cout << "No bookings found.\n";
            return;
        }

        string name;
        cout << "Enter Name to Cancel: ";
        cin >> name;

        for(int i=0;i<bookings.size();i++){
            if(bookings[i].name == name){
                bookings.erase(bookings.begin()+i);
                cout << "Booking Cancelled.\n";

                if(!waitingList.empty()){
                    Booking next = waitingList.front();
                    waitingList.pop();
                    bookings.push_back(next);
                    history.push(next);
                    cout << next.name << " moved from waiting list.\n";
                }
                return;
            }
        }
        cout << "Booking not found.\n";
    }

    void viewHistory(){
        stack<Booking> temp = history;
        if(temp.empty()){
            cout << "No booking history.\n";
            return;
        }

        cout << "\nBooking History:\n";
        while(!temp.empty()){
            Booking b = temp.top(); temp.pop();
            cout << b.name << " : "
                 << cities[b.src] << " -> "
                 << cities[b.dest] << endl;
        }
    }

    void viewWaitingList(){
        queue<Booking> temp = waitingList;
        if(temp.empty()){
            cout << "Waiting list empty.\n";
            return;
        }

        cout << "\nWaiting List:\n";
        while(!temp.empty()){
            Booking b = temp.front(); temp.pop();
            cout << b.name << " : "
                 << cities[b.src] << " -> "
                 << cities[b.dest] << endl;
        }
    }

    void searchCity(){
        string key;
        cout << "Enter city name: ";
        cin >> key;

        for(int i=0;i<cities.size();i++){
            if(cities[i] == key){
                cout << "City Found at index " << i << endl;
                return;
            }
        }
        cout << "City not found.\n";
    }

    void sortCities(){
        vector<string> temp = cities;
        sort(temp.begin(), temp.end());

        cout << "\nCities in Sorted Order:\n";
        for(auto &c: temp) cout << c << endl;
    }

    void saveData(){
        ofstream fout("bookings.txt");
        for(auto &b: bookings){
            fout << b.name << " "
                 << cities[b.src] << " "
                 << cities[b.dest] << endl;
        }
        fout.close();
        cout << "Bookings saved to bookings.txt\n";
    }
};

int main(){
    JourneyPlanner jp;
    int choice;

    while(true){
        cout << "\n==================================\n";
        cout << "      JOURNEY PLANNER\n";
        cout << "==================================\n";
        cout << "1. Display Cities\n";
        cout << "2. Display Routes\n";
        cout << "3. Find Shortest Path\n";
        cout << "4. Book Journey\n";
        cout << "5. Cancel Booking\n";
        cout << "6. View Booking History\n";
        cout << "7. Waiting List\n";
        cout << "8. Search City\n";
        cout << "9. Sort Cities\n";
        cout << "10. Save Data\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if(choice == 0) break;

        switch(choice){
            case 1: jp.displayCities(); break;
            case 2: jp.displayRoutes(); break;
            case 3:{
                int s,d;
                jp.displayCities();
                cout << "Enter Source: "; cin >> s;
                cout << "Enter Destination: "; cin >> d;
                jp.shortestPath(s,d);
                break;
            }
            case 4: jp.bookJourney(); break;
            case 5: jp.cancelBooking(); break;
            case 6: jp.viewHistory(); break;
            case 7: jp.viewWaitingList(); break;
            case 8: jp.searchCity(); break;
            case 9: jp.sortCities(); break;
            case 10: jp.saveData(); break;
            default: cout << "Invalid Choice\n";
        }
    }

    cout << "Thank You!\n";
    return 0;
}

// Smart Traffic Management System with Dashboard (Terminal GUI)
// Full Project Code - main.cpp
// Author: ChatGPT
// Note: This project uses OOP, Priority Queue, File Logging, and Live Dashboard

#include <iostream>
#include <iomanip>
#include <queue>
#include <vector>
#include <fstream>
#include <ctime>
#include <thread>
#include <chrono>
#include <cstdlib>
using namespace std;

//--------------------------------------------
// Lane Structure
//--------------------------------------------
struct Lane {
    int id;
    int vehicleCount;
};

//--------------------------------------------
// Priority Queue Comparator
//--------------------------------------------
struct Compare {
    bool operator()(Lane const& a, Lane const& b) {
        return a.vehicleCount < b.vehicleCount; // max-heap
    }
};

//--------------------------------------------
// Traffic Controller Class
//--------------------------------------------
class TrafficController {
private:
    priority_queue<Lane, vector<Lane>, Compare> pq;
    bool emergencyMode = false;

public:
    void generateTraffic() {
        while (!pq.empty()) pq.pop();

        for (int i = 1; i <= 4; i++) {
            int count = rand() % 50;
            pq.push({i, count});
        }
    }

    int calculateGreenTime(int vehicles) {
        return max(10, vehicles * 2);
    }

    Lane getMaxTrafficLane() {
        return pq.top();
    }

    vector<Lane> getAllLanes() {
        vector<Lane> lanes;
        priority_queue<Lane, vector<Lane>, Compare> temp = pq;
        while (!temp.empty()) {
            lanes.push_back(temp.top());
            temp.pop();
        }
        return lanes;
    }

    void triggerEmergency(bool status) {
        emergencyMode = status;
    }

    bool isEmergency() { return emergencyMode; }
};

//--------------------------------------------
// Dashboard UI
//--------------------------------------------
void showDashboard(TrafficController &controller) {
    system("clear"); // Windows: use "CLS"

    cout << "=============================================\n";
    cout << "       SMART TRAFFIC MANAGEMENT DASHBOARD     \n";
    cout << "=============================================\n\n";

    vector<Lane> lanes = controller.getAllLanes();
    cout << left << setw(10) << "Lane" << setw(20) << "Vehicle Count" << endl;
    cout << "---------------------------------------------\n";

    for (Lane l : lanes) {
        cout << "Lane " << l.id << setw(12) << "" << l.vehicleCount << endl;
    }

    Lane maxLane = controller.getMaxTrafficLane();
    int greenTime = controller.calculateGreenTime(maxLane.vehicleCount);

    cout << "\n---------------------------------------------\n";
    cout << "Current Green Signal  : Lane " << maxLane.id << " (" << greenTime << " sec)\n";

    cout << "Emergency Mode        : " << (controller.isEmergency() ? "ON" : "OFF") << "\n";
    cout << "---------------------------------------------\n";
}

//--------------------------------------------
// Logging
//--------------------------------------------
void logData(Lane lane, int time, bool emergency) {
    ofstream file("traffic_log.txt", ios::app);
    time_t now = time(0);

    file << "Timestamp: " << ctime(&now);
    file << "Lane: " << lane.id << " | Vehicles: " << lane.vehicleCount << " | Green Time: " << time;
    file << " | Emergency: " << (emergency ? "YES" : "NO") << "\n";
    file << "--------------------------------------------------\n";

    file.close();
}

//--------------------------------------------
// Main Program
//--------------------------------------------
int main() {
    srand(time(0));

    TrafficController controller;

    while (true) {
        controller.generateTraffic();

        controller.triggerEmergency(rand() % 20 == 0);

        Lane maxLane = controller.getMaxTrafficLane();
        int greenTime = controller.calculateGreenTime(maxLane.vehicleCount);

        showDashboard(controller);
        logData(maxLane, greenTime, controller.isEmergency());

        this_thread::sleep_for(chrono::seconds(2));
    }

    return 0;
}

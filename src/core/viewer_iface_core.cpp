#include "util.h"
#include "viewer_iface.h"
#include <iostream>
#include "level.h"
#include <fstream>
#include <string>
using namespace std;
void renderDashboard(int playerFloor, int playerRoom,
                     int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY],
                     int inventoryCount, int emergencyTripsLeft)
{
    cout << "\n====================================\n";
    cout << "          THE LAST TRAIN\n";
    cout << "====================================\n";
    cout << "Player Location : Floor " << playerFloor
         << ", Room " << playerRoom << '\n';
    cout << "Energy          : " << energy
         << "/" << MAX_ENERGY << '\n';
    cout << "Time            : " << time
         << "/" << MAX_TIME << '\n';
    cout << "Score           : " << score << '\n';
    cout << "Emergency Trips : " << emergencyTripsLeft << '\n';
    cout << "\n---------- INVENTORY ----------\n";
    if (inventoryCount < 0 ||
        inventoryCount > MAX_INVENTORY_CAPACITY)
    {
        cout << "Invalid inventory count.\n";
    }
    else if (inventoryCount == 0)
    {
        cout << "Inventory is empty.\n";
    }
    else
    {
        for (int i = 0; i < inventoryCount; i++)
        {
            cout << i + 1 << ". "
                 << getEntityName(inventory[i])
                 << " (" << inventory[i] << ")\n";
        }
    }
    cout << "====================================\n";
}
void renderRoomDetails(
    int floor, int room,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCount)
{
    cout << "\n---------- ROOM DETAILS ----------\n";
    if (floor < 0 || floor >= NUM_FLOORS ||
        room < 0 || room >= ROOMS_PER_FLOOR)
    {
        cout << "Invalid room location.\n";
        return;
    }
    cout << "Floor: " << floor + 1
         << " | Room: " << room + 1 << '\n';
    if (entityCount <= 0)
    {
        cout << "No entities in this room.\n";
        return;
    }
    if (entityCount > MAX_ENTITIES_PER_ROOM)
    {
        cout << "Invalid entity count.\n";
        return;
    }
    cout << "Entities in this room:\n";
    for (int i = 0; i < entityCount; i++)
    {
        char entity = roomEntities[floor][room][i];

        if (entity != ENT_NONE)
        {
            cout << "- " << getEntityName(entity)
                 << " (" << entity << ")\n";
        }
    }
}
void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    cout << "\n========== BUILDING MAP ==========\n";

    if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
        playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR)
    {
        cout << "Invalid player location.\n";
        return;
    }

    ifstream file("data/building.txt");
    if (!file)
    {
        cout << "Map file data/building.txt not found.\n";
        return;
    }

    string line;
    bool mapStarted = false;
    int blankLines = 0;

    while (getline(file, line))
    {
        if (!mapStarted)
        {
            if (line.find('+') == string::npos)
                continue;
            mapStarted = true;
        }

        if (line.find_first_not_of(" \t\r") == string::npos)
        {
            blankLines++;
            if (blankLines == 2)
                break;
            cout << '\n';
            continue;
        }

        if (line.length() > 14 && line[10] == 'F' && line[13] == 'R' &&
            line[11] - '0' == playerFloor)
        {
            int col = 10 + 12 * (playerRoom - 1);
            if (line.length() >= static_cast<size_t>(col + 5))
                line.replace(col, 5, "<YOU>");
        }

        cout << line << '\n';
    }

    cout << "\n<YOU> = your current room\n";
    cout << "==================================\n";
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    const char *objectiveNames[NUM_OBJECTIVES] =
        {
            "Collect Master Key",
            "Find Clue 4",
            "Find Clue 2",
            "Find Clue 7",
            "Unlock Cabinet",
            "Collect Train Key",
            "Collect Fuse",
            "Install Fuse",
            "Collect Lift Pass",
            "Activate Lift 2",
            "Rescue Passenger",
            "Collect Cat Carrier",
            "Secure Cat",
            "Prepare Train",
            "Win Mission",
            "Mission Failed"};
    cout << "\n========== OBJECTIVES ==========\n";
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        if (objectives[i])
        {
            cout << "[X] " << objectiveNames[i] << '\n';
        }
        else
        {
            cout << "[ ] " << objectiveNames[i] << '\n';
        }
    }
    cout << "================================\n";
}
// Terminal UI and dashboard rendering using primitive parameters
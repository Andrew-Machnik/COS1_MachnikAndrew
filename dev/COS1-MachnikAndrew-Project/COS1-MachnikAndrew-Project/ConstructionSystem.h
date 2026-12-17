#pragma once
#include <string>
#include <vector>

class World;
class ResourceSystem;
enum class Building;

// Construction System Class
class ConstructionSystem
{
private:
    // Housing statistics
    int houses;
    int housingCapacity;
    bool constructionActive;

    // Resource building statistics
    int farms;
    int lumberMills;
    int quarries;
    int warehouses;

    // Pending player construction request
    Building requestedBuilding;

    bool StartProject(World& world, ResourceSystem& resources,
        int ownerID, Building building,
        std::vector<std::string>& turnEvents);

public:
    ConstructionSystem();

    void Reset();

    // Building management
    void UpdateBuildingStatistics(
        const World& world, int ownerID,
        std::vector<std::string>& turnEvents);

    // Synchronize captured buildings
    void SynchronizeBuildings(
        const World& world,
        int ownerID);

    void ManageConstruction(
        World& world, ResourceSystem& resources,
        int ownerID, int population, int militaryUnits,
        std::vector<std::string>& turnEvents);

    void RequestConstruction(Building building);

    // Housing access
    int GetHouses() const;
    int GetHousingCapacity() const;
    bool IsConstructionActive() const;
    void RemoveHouse();

    // Resource building access
    int GetFarms() const;
    int GetLumberMills() const;
    int GetQuarries() const;
    int GetWarehouses() const;
};
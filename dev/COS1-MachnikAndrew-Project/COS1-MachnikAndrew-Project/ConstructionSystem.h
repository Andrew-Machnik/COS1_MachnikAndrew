#pragma once
#include <string>
#include <vector>

class World;
class ResourceSystem;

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
        int ownerID, int population,
        std::vector<std::string>& turnEvents);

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
#pragma once
#include <string>
#include <vector>

class World;

// Resource System Class
class ResourceSystem
{
private:
    // Resource statistics
    int food;
    int wood;
    int stone;

    // Resource storage capacity
    int foodCapacity;
    int woodCapacity;
    int stoneCapacity;

    // Previous turn statistics
    int previousFood;
    int previousWood;
    int previousStone;

public:
    ResourceSystem();

    void Reset();
    void RecordTurnStatistics();

    // Resource management
    void GatherResources(const World& world,
        int population, int farms,
        int lumberMills, int quarries);

    void ConsumeResources(
        int population, int militaryUnits);

    void UpdateCapacity(int warehouses);

    void LimitResources(
        std::vector<std::string>& turnEvents);

    // Resource access
    int GetFood() const;
    int GetWood() const;
    int GetStone() const;

    // Storage capacity access
    int GetFoodCapacity() const;
    int GetWoodCapacity() const;
    int GetStoneCapacity() const;

    // Previous turn access
    int GetPreviousFood() const;
    int GetPreviousWood() const;
    int GetPreviousStone() const;

    // Resource modification
    void ModifyFood(int amount);
    void ModifyWood(int amount);
    void ModifyStone(int amount);

    void SpendWood(int amount);
    void SpendStone(int amount);
};
#pragma once
#include <string>
#include <vector>

class ResourceSystem;

// Population System Class
class PopulationSystem
{
private:
    // Population statistics
    int population;
    int previousPopulation;

public:
    PopulationSystem();

    void Reset();
    void RecordTurnStatistics();

    // Population management
    void UpdatePopulation(
        ResourceSystem& resources,
        int housingCapacity,
        std::vector<std::string>& turnEvents);

    // Population access
    int GetPopulation() const;
    int GetPreviousPopulation() const;

    // Population modification
    void ModifyPopulation(int amount);
};
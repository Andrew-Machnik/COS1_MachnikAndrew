#include "PopulationSystem.h"
#include "ResourceSystem.h"

// Initialize population system
PopulationSystem::PopulationSystem()
{
    Reset();
}

// Reset population statistics
void PopulationSystem::Reset()
{
    population = 10;
    previousPopulation = population;
}

// Record previous population
void PopulationSystem::RecordTurnStatistics()
{
    previousPopulation = population;
}

// Population growth/decline
void PopulationSystem::UpdatePopulation(
    ResourceSystem& resources,
    int housingCapacity,
    std::vector<std::string>& turnEvents)
{
    if (resources.GetFood() < 0)
    {
        int decline = population / 10 + 1;
        population -= decline;

        resources.ModifyFood(-resources.GetFood());

        turnEvents.push_back(
            "Food shortage! Population decreased by "
            + std::to_string(decline) + ".");
    }
    else if (resources.GetFood() >= population * 3 &&
        population < housingCapacity)
    {
        int growth = population / 20 + 1;

        if (population + growth > housingCapacity)
        {
            growth = housingCapacity - population;
        }

        population += growth;

        turnEvents.push_back(
            "Food surplus! Population increased by "
            + std::to_string(growth) + ".");
    }
    else if (population >= housingCapacity)
    {
        turnEvents.push_back(
            "Housing capacity reached. Population growth halted.");
    }
    else
    {
        turnEvents.push_back("Population remains stable.");
    }
}

// Population access
int PopulationSystem::GetPopulation() const
{
    return population;
}

int PopulationSystem::GetPreviousPopulation() const
{
    return previousPopulation;
}

// Modify population
void PopulationSystem::ModifyPopulation(int amount)
{
    population += amount;

    if (population < 0)
        population = 0;
}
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
    // Population decline from starvation
    if (resources.GetFood() < 0)
    {
        // Calculate food shortage
        int foodShortage = -resources.GetFood();

        // Apply starvation casualties
        if (population > 0)
        {
            ModifyPopulation(-1);

            turnEvents.push_back(
                "Starvation! Population decreased by 1.");
        }

        // Record food shortage
        turnEvents.push_back(
            "Food shortage: " +
            std::to_string(foodShortage) +
            " food required.");

        // Reset depleted food reserves
        resources.ModifyFood(foodShortage);
    }
    else if (population > 0 &&
        resources.GetFood() >= population * 3 &&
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